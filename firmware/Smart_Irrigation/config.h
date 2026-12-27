#pragma once

#include <stdint.h>


// ---------------------------------------------------------------------------
// Hardware configuration for the Smart Irrigation controller (Arduino Uno).
// Pin assignments are unchanged from the original Smart_Irrigation.ino.
// ---------------------------------------------------------------------------

// I2C 16x2 LCD (address 0x27). Declared in the original sketch but never
// initialised or written to in the final revision.
static const uint8_t LCD_I2C_ADDRESS = 0x27;
static const uint8_t LCD_COLUMNS = 16;
static const uint8_t LCD_ROWS = 2;

// DHT11 temperature / humidity sensor
static const uint8_t DHT_PIN = 2;

// Soil moisture sensor (analog)
static const uint8_t SOIL_MOISTURE_PIN = A0;

// Pump 1 driven through a motor driver channel: direction inputs + enable
static const uint8_t PUMP1_IN1 = 13;
static const uint8_t PUMP1_IN2 = 12;
static const uint8_t PUMP1_ENA = 9;

// Pump 2 driver channel (configured as outputs; pump 2 is never commanded
// by the current loop)
static const uint8_t PUMP2_IN3 = 4;
static const uint8_t PUMP2_IN4 = 3;
static const uint8_t PUMP2_ENB = 11;

// Two-colour status LED (driven with analogWrite)
static const uint8_t LED_RED_PIN = A2;
static const uint8_t LED_GREEN_PIN = A3;

// Serial monitor
static const unsigned long SERIAL_BAUD = 9600;

// Timing (milliseconds), unchanged from the original sketch
static const unsigned long STARTUP_DELAY_MS = 800;      // after enabling pump 1
static const unsigned long POST_DECISION_DELAY_MS = 500;
static const unsigned long LOOP_DELAY_MS = 2000;
