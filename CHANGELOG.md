# Changelog

## Fixes to the original sketch

**It did not compile**
- `include <string.h>` was missing its `#`, and `TinyGPSPlus g#ps;` had a stray `#`.

**Wrong readings**
- Voltage was not real: the measured value was replaced by a fixed 262 V or 288 V. The measured value is now used.
- Current used an ADC range of 1023 and 5 V, but the ESP32 is 12-bit and 3.3 V.
- `sum` was not reset between current and voltage, so the voltage offset was wrong.
- Current was cut to a whole number, so 0.9 A became 0 A.
- Power was V x I, which is too high for motors and similar loads. Real power is now calculated.

**Did not work**
- Blynk was never started (the line was commented out), so nothing reached the dashboard.
- Energy (kWh) and magnet tamper detection were described but not implemented.
- GPS sent 0,0 before the first fix, and location was read before new data was processed.
- Power was printed to LCD row 6 of a 2-row display, and old digits were not cleared.
- Data was sent to Blynk on every loop. It is now sent every 10 seconds.

**Security**
- The Wi-Fi password and Blynk token were in the code. They now live in `secrets.h`, which Git ignores.

**README**
- Corrected pin numbers, and removed features the code does not have (relay, overload alerts, ThingSpeak).
