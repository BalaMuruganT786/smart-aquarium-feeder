/*
 * Smart Aquarium Monitoring and Automatic Feeding System
 * Course: Embedded C Programming — Vellore Institute of Technology (VIT)
 * Faculty Advisor: Prof. Srinivasa Rao Inabathini
 * Project Lead & Hardware-Software Integrator: Bala Murugan T (23BML0099)
 * Team Member: Gautham (23BEC0156)
 *
 * Description:
 *   Non-blocking Embedded C (Arduino) controller that monitors aquarium
 *   temperature via a DHT11 sensor every 2 seconds, dispenses fish food via
 *   an SG90 servo motor on a configurable interval (20 s testing cadence),
 *   displays real-time telemetry (Temp, HH:MM:SS uptime, Food Left) on an
 *   I2C SSD1306 OLED (0x3C), and enforces low-food / empty-hopper safety alerts.
 *
 * Note on Hardware Wiring Defaults:
 *   Pin 9 (Servo) and I2C 0x3C (OLED) match the project report directly.
 *   DHT11 data pin (DHTPIN) and OLED dimensions (128x64) are standard
 *   configurable defaults where specific pin numbers were not fixed in the report.
 */

#include <Wire.h>
#include <Servo.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Configurable Hardware Definitions ---
#define DHTPIN          2        // Digital pin connected to DHT11 data line (adjust to wiring)
#define DHTTYPE         DHT11
#define SERVO_PIN       9        // Servo motor signal pin (report-specified: Pin 9)

#define SCREEN_WIDTH    128      // OLED display width in pixels
#define SCREEN_HEIGHT   64       // OLED display height in pixels
#define OLED_RESET      -1       // Reset pin (-1 if sharing Arduino reset)
#define OLED_I2C_ADDR   0x3C     // I2C OLED address (report-specified: 0x3C)

// --- Timing Intervals (Non-Blocking millis() Scheduler) ---
const unsigned long TEMP_INTERVAL_MS = 2000;   // Temperature sampling every 2 seconds
const unsigned long FEED_INTERVAL_MS = 20000;  // Feeding cycle every 20 seconds (testing)
const unsigned int  SERVO_OPEN_MS    = 800;    // Hopper gate open duration (800 ms)

// --- Food Quantity & Safety Thresholds ---
int foodQuantity = 10;
const int lowFoodThreshold = 2;

// --- State Timers & Sensor Cache ---
unsigned long previousTempTime = 0;
unsigned long previousFeedTime = 0;
float temperature = 0.0f;

// --- Peripheral Objects ---
DHT dht(DHTPIN, DHTTYPE);
Servo feederServo;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void updateDisplay(unsigned long currentMillis);

void setup() {
  Serial.begin(9600);

  // Initialize DHT11 temperature sensor
  dht.begin();

  // Initialize servo motor at closed position (0 degrees)
  feederServo.attach(SERVO_PIN);
  feederServo.write(0);

  // Initialize SSD1306 OLED over I2C; halt safely if display init fails
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println(F("SSD1306 OLED initialization failed. System halted."));
    while (true) {
      // Infinite loop as specified on OLED initialization failure
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();

  // Take an initial temperature reading on startup
  float initialTemp = dht.readTemperature();
  if (!isnan(initialTemp)) {
    temperature = initialTemp;
  }

  Serial.println(F("Aquarium Monitoring System Started"));
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. Periodic Temperature Monitoring (Every 2 seconds)
  if (currentMillis - previousTempTime >= TEMP_INTERVAL_MS) {
    previousTempTime = currentMillis;

    float reading = dht.readTemperature();
    if (!isnan(reading)) {
      temperature = reading;
    }

    Serial.print(F("Temp: "));
    Serial.print(temperature, 2);
    Serial.print(F(" C | Food: "));
    Serial.println(foodQuantity);
  }

  // 2. Automatic Feeding Mechanism (Every 20 seconds in test mode)
  if (currentMillis - previousFeedTime >= FEED_INTERVAL_MS) {
    previousFeedTime = currentMillis;

    if (foodQuantity > 0) {
      feederServo.write(90);      // Open food hopper gate
      delay(SERVO_OPEN_MS);       // Allow food to dispense (800 ms)
      feederServo.write(0);       // Close food hopper gate

      foodQuantity--;

      Serial.print(F("Feeding done. Food left: "));
      Serial.println(foodQuantity);
    }
  }

  // 3. Real-Time OLED Telemetry & Alert Rendering
  updateDisplay(currentMillis);
}

void updateDisplay(unsigned long currentMillis) {
  unsigned long totalSeconds = currentMillis / 1000;
  unsigned long hours   = totalSeconds / 3600;
  unsigned long minutes = (totalSeconds % 3600) / 60;
  unsigned long seconds = totalSeconds % 60;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Line 1: Temperature
  display.setCursor(0, 0);
  display.print(F("Temp: "));
  display.print(temperature, 2);
  display.print(F(" C"));

  // Line 2: Running Time (HH:MM:SS)
  display.setCursor(0, 16);
  display.print(F("Time: "));
  if (hours < 10) display.print('0');
  display.print(hours);
  display.print(':');
  if (minutes < 10) display.print('0');
  display.print(minutes);
  display.print(':');
  if (seconds < 10) display.print('0');
  display.print(seconds);

  // Line 3: Remaining Food Portions
  display.setCursor(0, 32);
  display.print(F("Food Left: "));
  display.print(foodQuantity);

  // Line 4: Alert / Safety Status
  display.setCursor(0, 48);
  if (foodQuantity == 0) {
    display.print(F("NO FOOD! REFILL!"));
  } else if (foodQuantity <= lowFoodThreshold) {
    display.print(F("WARNING: LOW FOOD"));
  } else {
    display.print(F("Status: OK"));
  }

  display.display();
}

