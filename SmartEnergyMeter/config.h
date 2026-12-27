// Pins, calibration and timing. Wi-Fi and Blynk details go in secrets.h, not here.
#pragma once
#include <stdint.h>

// ---- Pins ----
const int PIN_CURRENT = 32;  // ACS712 OUT  (ADC1, so it works while Wi-Fi is on)
const int PIN_VOLTAGE = 35;  // ZMPT101B OUT (ADC1)
const int PIN_HALL    = 27;  // A3144 OUT, LOW when a magnet is near
const int PIN_GPS_RX  = 16;  // ESP32 RX <- GPS TX
const int PIN_GPS_TX  = 17;  // ESP32 TX -> GPS RX
const int PIN_SDA     = 21;
const int PIN_SCL     = 22;
const uint8_t LCD_ADDRESS = 0x27;  // some modules use 0x3F

// ---- Calibration (see docs/calibration.md) ----
// Mains volts per volt of sensor signal at the ESP32 pin. Starting value for a ZMPT101B
// trimmed to 400 mV RMS at 230 V (230 / 0.4). It is NOT measured: calibrate it on your board.
const float VOLTAGE_CALIBRATION = 575.0f;
// ACS712: 5A = 0.185, 20A = 0.100, 30A = 0.066 (V per A)
const float ACS712_SENSITIVITY = 0.066f;
// 1.0 = ACS712 OUT straight to the ESP32. With the 10k/20k divider in docs/wiring.md use 1.5.
const float CURRENT_DIVIDER = 1.0f;

// Anything below these is sensor noise and is shown as 0.
const float MIN_VOLTS = 20.0f;
const float MIN_AMPS  = 0.25f;

// ---- Timing (ms) ----
const uint32_t SAMPLE_WINDOW_MS    = 200;     // 10 full cycles at 50 Hz
const uint32_t MEASURE_INTERVAL_MS = 1000;
const uint32_t BLYNK_INTERVAL_MS   = 10000;   // keeps message usage low
const uint32_t SAVE_INTERVAL_MS    = 300000;  // energy total saved to flash

// Time zone added to GPS time (UTC). India = +330 minutes.
const int TIMEZONE_MINUTES = 330;
