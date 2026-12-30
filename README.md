# USB Power Meter

An ESP32 USB power meter I built on a breadboard. It sits in line with a USB charger, measures voltage, current and power with an INA219 sensor, and shows live readings on an SSD1306 OLED. An MCP9701 temperature sensor turns a 5 V cooling fan on by itself when the setup warms up.

![OLED showing live voltage, current and power](images/IMG_1064.jpeg)

## Photos

| Fan running | Charging an iPad |
| --- | --- |
| ![Cooling fan running](images/IMG_1065.jpeg) | ![Power meter in line with an iPad charger](images/IMG_1059.jpeg) |

## How it works

- **ESP32** (NodeMCU ESP-32S) runs the code.
- **INA219** sits in the 5 V line between the USB-A male and female adapters and reads voltage, current and power.
- **SSD1306 OLED** shows the readings over I2C (SDA P21, SCL P22).
- **MCP9701** temperature sensor on P34.
- **5 V fan** switched by a 2N2222A NPN transistor (base through 1 kΩ to P25), with a 1N4007 flyback diode. The fan turns on at 2 °C above the starting temperature and off at 1 °C above it.

## Readings

| Device | Voltage | Current | Power |
| --- | --- | --- | --- |
| 330 Ω test load (3.3 V) | ~3.3 V | ~10 mA | ~33 mW |
| TI-84 Plus CE | ~5 V | 180 mA | 892 mW |
| Phone | ~5 V | 503 mA | 2513 mW |

I checked the INA219 against a digital multimeter on the 330 Ω load (DMM read 3.15 V).

## Code

Each build step has its own sketch in `tests/`:

1. `01_blink` - LED test
2. `02_temp` - MCP9701 temperature sensor
3. `03_oled` - OLED display
4. `04_ina219` - INA219 readings
5. `05_fan.ino` - fan control through the transistor
6. `06_power_meter.ino` - **final sketch** (meter + automatic fan)

## Next

Design a custom PCB for the meter.
