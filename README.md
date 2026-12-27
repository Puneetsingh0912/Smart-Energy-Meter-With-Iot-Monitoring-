# Smart Energy Meter with IoT Monitoring

An ESP32-based energy meter that measures mains voltage, current, power and energy (kWh), shows them on a 16x2 LCD and sends them to a Blynk dashboard. It also reports GPS location and warns if a magnet is used to tamper with the meter.

![Blynk dashboard layout](docs/images/blynk-dashboard.png)

*Blynk dashboard layout. The device was offline when this was captured, so the numbers are placeholders.*

> **Danger: mains voltage.** The ACS712 and ZMPT101B connect to 230 V AC, which can kill. Work only with the supply disconnected, keep the mains side insulated and enclosed, and have someone experienced check the wiring.

## Features

- RMS voltage and current, real power, and power factor (on the Serial Monitor)
- Energy total in kWh, saved to flash so it survives a restart (up to the last 5 minutes can be lost)
- Live values on a 16x2 I2C LCD
- Blynk dashboard over Wi-Fi; the meter keeps measuring when the internet is down
- Magnet tamper alert (A3144 Hall sensor)
- GPS location and time (NEO-6M)

## Hardware

| Part | Purpose | ESP32 pin |
|---|---|---|
| ESP32 Dev Module | Measurement, calculation, Wi-Fi | - |
| ACS712-30A | Current | GPIO32 |
| ZMPT101B | Voltage | GPIO35 |
| A3144 Hall sensor | Tamper detection | GPIO27 |
| NEO-6M GPS | Location and time | GPIO16 (RX), GPIO17 (TX) |
| 16x2 LCD with I2C module | Display | GPIO21 (SDA), GPIO22 (SCL) |
| LM2596 buck converter | 5 V supply | - |

Read [docs/wiring.md](docs/wiring.md) before connecting anything: the 5 V sensors can exceed the ESP32's 3.3 V limit.

## Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the **esp32 by Espressif Systems** board package.
2. In Library Manager, install **Blynk**, **LCD_I2C** (by Blackhack) and **TinyGPSPlus**.
3. In the `SmartEnergyMeter` folder, copy `secrets.example.h` to `secrets.h` and fill in your Wi-Fi and Blynk details.
4. In Blynk, create the datastreams below.
5. Open `SmartEnergyMeter/SmartEnergyMeter.ino`, select **ESP32 Dev Module** and upload.
6. Calibrate the sensors: [docs/calibration.md](docs/calibration.md). Readings are not accurate until you do.

| Blynk pin | Value | Type |
|---|---|---|
| V0 | Voltage (V) | Double |
| V1 | Power (W) | Double |
| V2 | Energy (kWh) | Double |
| V3 | Tamper (0 or 1) | Integer |
| V4 | Latitude | Double |
| V5 | Longitude | Double |
| V6 | Date and time | String |

## How it works

```
ACS712 + ZMPT101B --> ESP32 --> 16x2 LCD
A3144 + NEO-6M ----->   |
                        +--> Wi-Fi --> Blynk dashboard
```

Once a second the ESP32 samples voltage and current together for 200 ms (10 mains cycles), removes each sensor's DC offset, and calculates:

- Vrms and Irms: square root of the mean of the squared signal
- Real power: average of voltage x current, so motors and other inductive loads are handled correctly
- Energy: power x time, added up in kWh

## Repository layout

```
SmartEnergyMeter/        Arduino sketch
  SmartEnergyMeter.ino   Main program
  EnergyMath.h           RMS, power and energy calculations
  config.h               Pins, calibration, timing
  secrets.example.h      Template for Wi-Fi and Blynk details
docs/                    Wiring, calibration, project report, images
tests/                   PC tests for the calculations
CHANGELOG.md             What was fixed
```

The [project report](docs/project-report.pdf) describes an earlier design in which an Arduino Uno read the sensors and passed data to the ESP32. This code runs on the ESP32 alone.

## Limitations

- A prototype for learning, not certified for billing.
- The ACS712-30A is noisy at low current, so loads under about 0.25 A (roughly 60 W) read as zero.

## Team

Puneet Singh, Risheet Nath Jha, Manas Mishra
