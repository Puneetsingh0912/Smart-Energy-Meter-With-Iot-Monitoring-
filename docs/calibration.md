# Calibration

You need a multimeter that is safe for mains voltage, and a steady load such as a kettle or heater. Open the Serial Monitor at 115200 baud. Each line ends with the raw signal at the ESP32 pins:

```
V=230.1V I=5.02A P=1155W PF=1.00 E=0.0123kWh tamper=0 | pin: V=400.2mV I=220.9mV samples=...
```

## Voltage

1. Turn the small screw on the ZMPT101B until `pin: V` is about 400 mV. Too high and the signal clips; the Serial Monitor then prints a warning.
2. Measure the mains voltage with the multimeter.
3. In `config.h`, set `VOLTAGE_CALIBRATION` to the multimeter volts divided by pin volts. Example: 232 V / 0.400 V = 580.
4. Upload again and compare.

## Current

1. Check `ACS712_SENSITIVITY` matches your module: 0.066 (30A), 0.100 (20A) or 0.185 (5A).
2. Set `CURRENT_DIVIDER` to 1.5 if you fitted the 10k/20k divider, otherwise 1.0.
3. With the load on, compare with a clamp meter. If it is off, multiply `ACS712_SENSITIVITY` by (reading on the LCD / clamp meter reading).
4. With no load, the current should show 0. If it does not, raise `MIN_AMPS` slightly.

## Power factor

A heater or kettle should show a power factor near 1.00. If it is clearly lower, the ZMPT101B is shifting the phase of the voltage signal and real power will read low.
