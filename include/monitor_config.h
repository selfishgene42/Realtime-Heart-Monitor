// Heart monitor settings: pins, timing and MQTT.
// WiFi name and password go in secrets.h (copy secrets.example.h to make it).
#pragma once

#include <stdint.h>

// ---- Serial -----------------------------------------------------------------

// USB serial speed. Must match monitor_speed in platformio.ini, whose default
// is 9600.
constexpr unsigned long SERIAL_BAUD = 9600;

// ---- AD8232 heart sensor ----------------------------------------------------

// All three are ADC1 pins: ADC2 stops working once WiFi is on.
constexpr uint8_t ECG_OUTPUT_PIN = 33;    // analog ECG signal
constexpr uint8_t ECG_LO_PLUS_PIN = 32;   // HIGH when an electrode is off
constexpr uint8_t ECG_LO_MINUS_PIN = 35;  // HIGH when an electrode is off

// ---- Timing -----------------------------------------------------------------

// Pause at the end of every loop. It caps readings at about 100 a second; the
// real rate is lower and uneven (see docs/known-issues.md).
constexpr unsigned long LOOP_DELAY_MS = 10;

// ---- MQTT -------------------------------------------------------------------

// Public test broker: no login and no encryption.
constexpr const char* MQTT_BROKER = "test.mosquitto.org";
constexpr uint16_t MQTT_PORT = 1883;

// Must be unique on the broker: another client using the same ID knocks this
// one off.
constexpr const char* MQTT_CLIENT_ID = "rafdyamestira";

// Every reading is published here. The board also subscribes to it, so its
// own readings come back (see docs/known-issues.md).
constexpr const char* MQTT_TOPIC = "rafdytester/1";
