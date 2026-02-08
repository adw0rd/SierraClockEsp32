# CLAUDE.md

This file provides guidance to Claude Code when working with this repository.

## Project Overview

ESP32-C3 based clock/weather display for Ford Sierra vehicles. Port of SierraClock (Arduino Nano) to ESP32-C3 using PlatformIO.

## Hardware

- ESP32-C3 DevKitC-02
- BME280/BMP280 temperature/humidity/pressure sensor (I2C address: 0x76)
- SH1106G OLED display 128x64 (I2C address: 0x3C)
- I2C: SDA = GPIO 8, SCL = GPIO 9
- Buttons: BTN1 = GPIO 3, BTN2 = GPIO 4

## Build System

PlatformIO with Arduino framework.

```bash
pio run              # Build
pio run -t upload    # Upload
pio device monitor   # Serial monitor (115200 baud)
```

## Project Structure

```
src/main.cpp       - Main application (clock, weather, about, logo apps)
include/pins.h     - ESP32-C3 pin assignments
include/logo.h     - SIERRA logo bitmap
platformio.ini     - PlatformIO configuration
```

## Libraries

- GyverBME280 (BME280/BMP280 sensor)
- Adafruit GFX Library (graphics)
- Adafruit SH110X (OLED driver)

## Architecture

- 4-app menu: Clock, Weather, About, Logo
- BTN1 (OK): enter time editing / increment value
- BTN2 (NEXT): navigate apps / switch time field
- Time kept via millis() + offset, manual setting only
- 100ms main loop refresh, 200ms button debounce

## Future: TPMS Integration

See TPMS_INTEGRATION.md for plans to add CC1101 433 MHz receiver for tire pressure monitoring.
