// PC test for the meter maths:
//   g++ -std=c++17 -Wall -o tests/test_energy_math tests/test_energy_math.cpp && ./tests/test_energy_math
#include "../SmartEnergyMeter/EnergyMath.h"
#include <cstdio>

static int failures = 0;
static void near(const char *name, double got, double want, double tol) {
  bool ok = fabs(got - want) <= tol;
  if (!ok) failures++;
  printf("%s %-28s got %.4f, want %.4f\n", ok ? "PASS" : "FAIL", name, got, want);
}

// 200 ms of a 50 Hz signal, with different DC offsets on the two channels.
static Reading simulate(double volts, double amps, double phase, double dcV = 1650, double dcI = 2500) {
  const double kV = 575, kI = 1 / 0.066;
  PowerAccumulator a;
  const int n = 1600;
  for (int k = 0; k < n; k++) {
    double w = 2 * M_PI * 50 * 0.2 * k / n;
    a.add(lround(dcV + volts * sqrt(2) / kV * 1000 * sin(w)),
          lround(dcI + amps * sqrt(2) / kI * 1000 * sin(w - phase)));
  }
  return a.compute(kV, kI, 20, 0.25);
}

int main() {
  Reading r = simulate(230, 5, 0);
  near("vrms", r.vrms, 230, 0.5);
  near("irms", r.irms, 5, 0.02);
  near("resistive power", r.power, 1150, 5);
  near("resistive power factor", r.powerFactor, 1, 0.01);

  r = simulate(230, 5, M_PI / 3);
  near("inductive power (PF 0.5)", r.power, 575, 5);

  r = simulate(230, 5, M_PI);
  near("reversed current sensor", r.power, 1150, 5);

  r = simulate(180, 2, 0);
  near("low mains voltage", r.vrms, 180, 0.5);

  r = simulate(230, 0, 0);
  near("no load current", r.irms, 0, 0);
  near("no load power", r.power, 0, 0);

  near("1000 W for 1 hour = 1 unit", energyKwh(1000, 3600000), 1, 1e-9);

  PowerAccumulator clip;
  clip.add(3200, 1650);
  near("voltage clipping flagged", clip.voltageClipped(), 1, 0);
  near("current not flagged", clip.currentClipped(), 0, 0);

  PowerAccumulator empty;
  near("no samples", empty.compute(1, 1, 0, 0).vrms, 0, 0);

  printf(failures ? "%d test(s) failed\n" : "All tests passed\n", failures);
  return failures ? 1 : 0;
}
