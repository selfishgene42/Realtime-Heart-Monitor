#include "ecg_sensor.h"

#include <Arduino.h>

#include "monitor_config.h"

void ecgBegin() {
  pinMode(ECG_LO_PLUS_PIN, INPUT);
  pinMode(ECG_LO_MINUS_PIN, INPUT);
}

bool ecgLeadsOff() {
  return digitalRead(ECG_LO_PLUS_PIN) == HIGH ||
         digitalRead(ECG_LO_MINUS_PIN) == HIGH;
}

int ecgRead() {
  return analogRead(ECG_OUTPUT_PIN);
}
