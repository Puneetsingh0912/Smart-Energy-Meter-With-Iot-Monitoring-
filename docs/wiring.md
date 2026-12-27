# Wiring

**Disconnect the mains before touching any of this.** All grounds on the low-voltage side are joined together.

| Module | Module pin | Connects to |
|---|---|---|
| ACS712-30A | VCC / GND | 5 V / GND |
| | OUT | GPIO32, through the divider below |
| | IP+ / IP- | In series with the live wire of the load |
| ZMPT101B | VCC / GND | 5 V / GND |
| | OUT | GPIO35, through the divider below |
| | L / N | Across live and neutral |
| A3144 | VCC / GND | 5 V / GND |
| | OUT | GPIO27 (see note) |
| NEO-6M | TX | GPIO16 |
| | RX | GPIO17 |
| LCD (I2C) | SDA / SCL | GPIO21 / GPIO22 |

## Voltage dividers

ESP32 pins accept at most 3.3 V. The ACS712 and ZMPT101B run on 5 V and rest at about 2.5 V, so their peaks can go higher than that. That gives wrong readings and can damage the ESP32. Fit this on each sensor output:

```
Sensor OUT ---[10k]---+--- ESP32 pin
                      |
                    [20k]
                      |
                     GND
```

After fitting the ACS712 divider, set `CURRENT_DIVIDER = 1.5` in `config.h`. The default, `1.0`, is for a direct connection, which clips above roughly 6 A RMS. The voltage divider needs no setting because calibration covers it.

**A3144 note:** a bare A3144 can go straight to GPIO27. Many ready-made modules pull the output up to 5 V, so use the same divider on those.
