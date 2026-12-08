# Hardware

## Parts

- **ESP32 DOIT DevKit V1.** Another ESP32 board works too: change `board` in `platformio.ini` and check the pin notes below.
- **AD8232 single-lead heart rate monitor board** (SparkFun makes a common one), with its 3-lead electrode cable.
- **Disposable ECG electrode pads.**
- **USB cable** for power, uploading and the serial monitor.

## Wiring

| AD8232 | ESP32 | What it carries |
|--------|-------|-----------------|
| GND | GND | Ground |
| 3.3V | 3V3 | Power. Use 3.3 V, not 5 V. |
| OUTPUT | GPIO 33 | The analog ECG signal |
| LO+ | GPIO 32 | Leads-off detection |
| LO- | GPIO 35 | Leads-off detection |
| SDN | not connected | Shutdown pin, unused |

The pin numbers are set in `include/monitor_config.h`.

**Why these pins.** The ESP32 has two ADCs, and ADC2 stops working once WiFi is on, so the analog signal must go to an ADC1 pin: GPIO 32, 33, 34, 35, 36 or 39. GPIO 34–39 can only be inputs, which is fine for LO-, since the ESP32 only reads it.

**LO+ and LO-** go HIGH when an electrode loses contact. The firmware treats either one the same way, so it doesn't matter if they're swapped.

## Electrodes

The cable's three leads go on the right arm (RA), left arm (LA) and right leg (RL) positions; follow your sensor board's hookup guide for exactly where to stick the pads. Fresh pads on clean skin give the cleanest signal, and moving around adds noise.

## Safety

- This is a hobby project, not a medical device. Don't use it to diagnose or monitor anyone's health.
- While the pads are on someone, power the ESP32 from a battery or from a laptop running on battery, not from anything plugged into the wall.
