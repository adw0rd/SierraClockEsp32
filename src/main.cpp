#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <GyverBME280.h>

#include "pins.h"
#include "logo.h"

// Display
#define I2C_DISPLAY_ADDR 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Frame offset (bezel covers edge pixels)
#define FRAME_OFFSET 1
#define FRAME_TOP 10
#define FRAME_BOTTOM 8

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
GyverBME280 bme;

// Menu state
int currentApp = 0;  // 0=Clock, 1=Weather, 2=About, 3=Logo
const int APP_COUNT = 4;
unsigned long lastButtonPress = 0;
const unsigned long debounceDelay = 200;

// Time editing state
bool editingTime = false;
int editingField = 0;  // 0=hours, 1=minutes

// Manual time setting
int manualHours = 0;
int manualMinutes = 0;
unsigned long timeOffset = 0;

// Forward declarations
void updateTimeOffset();
void showClock();
void showWeather();
void showAbout();
void showLogo();

void setup() {
  Serial.begin(115200);

  // I2C on custom pins for ESP32-C3
  Wire.begin(I2C_SDA, I2C_SCL);

  // Buttons with internal pull-up
  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);

  delay(250);
  display.begin(I2C_DISPLAY_ADDR, true);

  // Show SIERRA logo on startup for 5 seconds
  display.clearDisplay();
  display.drawBitmap(0, 16, sierra_logo, SIERRA_LOGO_WIDTH, SIERRA_LOGO_HEIGHT, SH110X_WHITE);
  display.display();
  delay(5000);
  display.clearDisplay();

  Serial.println("Start");
  if (!bme.begin(0x76)) Serial.println("BME280 Error!");
}

void loop() {
  bool btn1 = digitalRead(BTN1_PIN) == LOW;
  bool btn2 = digitalRead(BTN2_PIN) == LOW;
  bool canPress = (millis() - lastButtonPress > debounceDelay);

  // BTN1 - OK: enter/increment time (on Clock screen)
  if (btn1 && canPress) {
    lastButtonPress = millis();
    if (currentApp == 0) {
      if (!editingTime) {
        editingTime = true;
        editingField = 0;
      } else if (editingField == 0) {
        manualHours = (manualHours + 1) % 24;
        updateTimeOffset();
      } else {
        manualMinutes = (manualMinutes + 1) % 60;
        updateTimeOffset();
      }
    }
  }

  // BTN2 - NEXT: navigate / switch field
  if (btn2 && canPress) {
    lastButtonPress = millis();
    if (currentApp == 0 && editingTime) {
      if (editingField == 0) {
        editingField = 1;
      } else {
        editingTime = false;
      }
    } else {
      currentApp = (currentApp + 1) % APP_COUNT;
      editingTime = false;
    }
  }

  display.clearDisplay();

  switch (currentApp) {
    case 0: showClock(); break;
    case 1: showWeather(); break;
    case 2: showAbout(); break;
    case 3: showLogo(); break;
  }

  display.display();
  delay(100);
}

void updateTimeOffset() {
  timeOffset = (unsigned long)manualHours * 3600000UL + (unsigned long)manualMinutes * 60000UL - millis();
}

void showClock() {
  unsigned long totalMs = millis() + timeOffset;
  int hours = (totalMs / 3600000UL) % 24;
  int minutes = (totalMs / 60000UL) % 60;

  display.setTextColor(SH110X_WHITE);

  if (editingTime) {
    display.setTextSize(1);
    display.setCursor(40, 10);
    display.print("SET TIME");
    display.setTextSize(2);
    display.setCursor(10, 30);
    if (editingField == 0) display.print("["); else display.print(" ");
    if (manualHours < 10) display.print("0");
    display.print(manualHours);
    if (editingField == 0) display.print("]"); else display.print(" ");
    display.print(":");
    if (editingField == 1) display.print("["); else display.print(" ");
    if (manualMinutes < 10) display.print("0");
    display.print(manualMinutes);
    if (editingField == 1) display.print("]");
  } else {
    display.setTextSize(4);
    display.setCursor(4, FRAME_TOP + 7);
    if (hours < 10) display.print("0");
    display.print(hours);
    display.print(":");
    if (minutes < 10) display.print("0");
    display.print(minutes);
  }
}

void showWeather() {
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(2 + FRAME_OFFSET, FRAME_TOP + 5);
  display.print("T: ");
  display.print(bme.readTemperature(), 1);
  display.println(" C");

  display.setCursor(2 + FRAME_OFFSET, FRAME_TOP + 25);
  display.print("H: ");
  display.print(bme.readHumidity(), 1);
  display.println(" %");
}

void showAbout() {
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(30, 15);
  display.print("adw0rd");
  display.setCursor(20, 40);
  display.print("(c) 2025");
}

void showLogo() {
  display.drawBitmap(0, 16, sierra_logo, SIERRA_LOGO_WIDTH, SIERRA_LOGO_HEIGHT, SH110X_WHITE);
}
