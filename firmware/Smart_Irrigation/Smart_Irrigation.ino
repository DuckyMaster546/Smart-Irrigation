/*
 * Smart Irrigation System - Arduino Uno
 *
 * Reads a soil moisture sensor (A0) and a DHT11 temperature/humidity sensor
 * (D2), classifies the soil as Dry / Moist / Wet, drives pump 1 through a
 * motor-driver channel (IN1 = 13, IN2 = 12, ENA = 9) and shows status on a
 * two-colour LED (red = A2, green = A3). Readings and status are printed to
 * the serial monitor at 9600 baud.
 *
 * Pin assignments and control behaviour are unchanged from the original
 * Smart_Irrigation.ino. Pin definitions live in config.h; the moisture
 * classification and pump/LED decision live in irrigation_logic.{h,cpp}.
 */

#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <DHT.h>

#include "config.h"
#include "irrigation_logic.h"

LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, LCD_COLUMNS, LCD_ROWS);

#define DHTTYPE DHT11

DHT dht(DHT_PIN, DHTTYPE);

// Pump 1 is switched on by driving IN1 HIGH and IN2 LOW.
void pump1On() {
  Serial.println("-----------------------");
  Serial.println("Pumping on 1...");
  digitalWrite(PUMP1_IN1, HIGH);
  digitalWrite(PUMP1_IN2, LOW);
}

// Pump 1 is switched off by driving both IN1 and IN2 LOW.
// Defined for completeness; the current decision logic never calls it.
void pump1Off() {
  Serial.println("-----------------------");
  Serial.println("No water needed!");
  digitalWrite(PUMP1_IN1, LOW);
  digitalWrite(PUMP1_IN2, LOW);
}

// Pump 2 helpers, kept from the original sketch. They are not called by loop().
void pump2On() {
  Serial.println("-----------------------");
  Serial.println("Pumping on 2...");
  digitalWrite(PUMP2_IN3, HIGH);
  digitalWrite(PUMP2_IN4, LOW);
}

void pump2Off() {
  Serial.println("-----------------------");
  Serial.println("No water needed!");
  digitalWrite(PUMP2_IN3, LOW);
  digitalWrite(PUMP2_IN4, LOW);
}

void setColor(int red, int green) {
  analogWrite(LED_RED_PIN, red);
  analogWrite(LED_GREEN_PIN, green);
}

void applyPump1(bool on) {
  if (on) {
    pump1On();
  } else {
    pump1Off();
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  dht.begin();

  pinMode(SOIL_MOISTURE_PIN, INPUT);

  pinMode(PUMP1_IN1, OUTPUT);
  pinMode(PUMP1_IN2, OUTPUT);
  pinMode(PUMP2_IN3, OUTPUT);
  pinMode(PUMP2_IN4, OUTPUT);

  pinMode(PUMP1_ENA, OUTPUT);
  pinMode(PUMP2_ENB, OUTPUT);

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);

  Serial.println("Setup is running");

  // Enable the pump 1 driver channel.
  digitalWrite(PUMP1_ENA, HIGH);
  delay(STARTUP_DELAY_MS);
}

void loop() {
  int soilMoistData = analogRead(SOIL_MOISTURE_PIN);
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);
  (void)hif;  // heat index is computed but not displayed, as in the original
  (void)hic;

  irrigation::Decision decision = irrigation::decide(soilMoistData);
  applyPump1(decision.pump1On);
  setColor(decision.led.red, decision.led.green);
  Serial.println(decision.label);
  Serial.println("-----------------------");

  delay(POST_DECISION_DELAY_MS);

  Serial.println("----------MORE INFO-------------");
  Serial.println("Temperature: " + String(f) + "°F");
  Serial.println("Humidity: " + String(h) + "%");
  Serial.println("-----------------------");

  delay(LOOP_DELAY_MS);
}
