// Pure maths for the energy meter. No Arduino code here, so it can be tested on a PC
// (see tests/test_energy_math.cpp).
#pragma once
#include <math.h>
#include <stdint.h>

struct Reading {
  float vrms;         // V
  float irms;         // A
  float power;        // W, real power
  float powerFactor;  // 0..1
};

// Collects voltage/current sample pairs (in millivolts at the ADC pin) and works out RMS values.
// The DC offset of each sensor is removed separately, using running sums instead of big arrays.
class PowerAccumulator {
 public:
  void reset() { *this = PowerAccumulator(); }

  void add(uint32_t mvV, uint32_t mvI) {
    n_++;
    if (isClipped(mvV)) voltageClipped_ = true;
    if (isClipped(mvI)) currentClipped_ = true;
    sumV_ += mvV;
    sumI_ += mvI;
    sumVV_ += (uint64_t)mvV * mvV;
    sumII_ += (uint64_t)mvI * mvI;
    sumVI_ += (uint64_t)mvV * mvI;
  }

  uint32_t count() const { return n_; }

  // True if a signal reached the ends of the ESP32 ADC range, so its reading is too low.
  bool voltageClipped() const { return voltageClipped_; }
  bool currentClipped() const { return currentClipped_; }

  // RMS of the AC part, in millivolts at the pin. Used for calibration.
  float voltagePinMv() const { return acRms(sumV_, sumVV_); }
  float currentPinMv() const { return acRms(sumI_, sumII_); }

  // voltsPerVolt : mains volts per volt of sensor signal
  // ampsPerVolt  : amps per volt of sensor signal
  Reading compute(float voltsPerVolt, float ampsPerVolt, float minVolts, float minAmps) const {
    Reading r = {0, 0, 0, 0};
    if (n_ == 0) return r;
    r.vrms = voltagePinMv() / 1000.0f * voltsPerVolt;
    r.irms = currentPinMv() / 1000.0f * ampsPerVolt;
    if (r.vrms < minVolts) r.vrms = 0;
    if (r.irms < minAmps) r.irms = 0;
    if (r.vrms == 0 || r.irms == 0) return r;

    double n = n_;
    double cov = (double)sumVI_ / n - ((double)sumV_ / n) * ((double)sumI_ / n);  // mV^2
    // abs(): the sign only depends on which way round the current sensor is wired.
    r.power = (float)(fabs(cov) / 1e6 * voltsPerVolt * ampsPerVolt);
    r.powerFactor = r.power / (r.vrms * r.irms);
    if (r.powerFactor > 1) r.powerFactor = 1;
    return r;
  }

 private:
  static bool isClipped(uint32_t mv) { return mv <= 145 || mv >= 3100; }

  float acRms(uint64_t sum, uint64_t sumSq) const {
    if (n_ == 0) return 0;
    double mean = (double)sum / n_;
    double var = (double)sumSq / n_ - mean * mean;
    return var > 0 ? (float)sqrt(var) : 0;
  }

  uint32_t n_ = 0;
  bool voltageClipped_ = false, currentClipped_ = false;
  uint64_t sumV_ = 0, sumI_ = 0, sumVV_ = 0, sumII_ = 0, sumVI_ = 0;
};

// Energy in kWh used at `watts` for `ms` milliseconds.
inline double energyKwh(float watts, uint32_t ms) { return (double)watts * ms / 3.6e9; }
