// AD8232 heart sensor: checks the electrodes and reads the ECG signal.
#pragma once

// Sets up the lead-off pins as inputs. Call once from setup().
void ecgBegin();

// True when an electrode is off (LO+ or LO- is HIGH). Readings mean nothing
// then.
bool ecgLeadsOff();

// Reads the ECG signal as a raw 12-bit ADC value, 0-4095.
int ecgRead();
