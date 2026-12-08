// Realtime Heart Monitor
//
// Reads an AD8232 heart sensor with an ESP32 and streams the readings over
// MQTT. Each loop prints one reading to serial and publishes it, or prints
// "!" when an electrode is off.
//
// Settings: include/monitor_config.h
// WiFi:     include/secrets.h (copy include/secrets.example.h)
// Docs:     docs/

#include <Arduino.h>

#include "ecg_sensor.h"
#include "monitor_config.h"
#include "mqtt_stream.h"

void setup() {
  Serial.begin(SERIAL_BAUD);
  ecgBegin();
  wifiConnect();
  mqttBegin();
}

void loop() {
  mqttLoop();

  if (ecgLeadsOff()) {
    Serial.println('!');  // electrode off: no reading
  } else {
    int sample = ecgRead();
    Serial.println(sample);
    mqttPublish(sample);
  }

  delay(LOOP_DELAY_MS);
}
