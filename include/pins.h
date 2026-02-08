#pragma once

// ESP32-C3 pin assignments

// I2C (display + BME280 sensor)
#define I2C_SDA 8
#define I2C_SCL 9

// Buttons (active LOW, internal pull-up)
#define BTN1_PIN 3  // OK: enter/increment time
#define BTN2_PIN 4  // NEXT: navigate menu / switch field
