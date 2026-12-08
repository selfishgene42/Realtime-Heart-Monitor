# Realtime Heart Monitor

ESP32 firmware that reads an AD8232 heart sensor (ECG) and streams the readings over MQTT, so they can be followed live from another device.

> **Hobby project, not a medical device.** Don't use it to diagnose or monitor anyone's health.

```
ECG pads ──► AD8232 ──► ESP32 ──WiFi──► MQTT broker ──► any MQTT client
                          │
                          └──USB──► serial monitor
```

A web dashboard to plot the stream was planned, but it isn't in this repo yet ([known issues](docs/known-issues.md#missing-web-dashboard)).

## Project layout

```
.
├── platformio.ini            board, framework and libraries
├── include/
│   ├── monitor_config.h      settings: pins, timing, MQTT broker and topic
│   ├── secrets.example.h     template for your WiFi details
│   ├── secrets.h             your WiFi details (you create it; gitignored)
│   ├── ecg_sensor.h
│   └── mqtt_stream.h
├── src/
│   ├── main.cpp              setup() and loop()
│   ├── ecg_sensor.cpp        reads the AD8232
│   └── mqtt_stream.cpp       WiFi and MQTT
└── docs/
    ├── hardware.md           parts, wiring, safety
    ├── how-it-works.md       data flow, code tour, output formats
    └── known-issues.md       limitations and what to fix next
```

## Quick start

You need [PlatformIO](https://platformio.org/install) (the VS Code extension or the `pio` command line) and an ESP32 wired to an AD8232 as shown in [docs/hardware.md](docs/hardware.md).

1. **Add your WiFi details.** Copy the template, then edit `include/secrets.h`:

   ```sh
   cp include/secrets.example.h include/secrets.h
   ```

   `secrets.h` is gitignored, so your password stays out of git.

2. **Build and upload** with the board plugged in over USB:

   ```sh
   pio run --target upload
   ```

   `platformio.ini` sets `upload_port = /dev/cu.SLAB_USBtoUART`, the name an older Silicon Labs USB driver gives the port on macOS. If the upload can't find the board, delete that line and PlatformIO will find the port itself.

3. **Watch the readings** over USB serial:

   ```sh
   pio device monitor
   ```

   You'll see one number per line from 0 to 4095, or `!` while an electrode is off.

To watch the readings arrive over MQTT instead, from any computer with the Mosquitto clients installed (`brew install mosquitto` on macOS):

```sh
mosquitto_sub -h test.mosquitto.org -t rafdytester/1
```

## Documentation

- [Hardware](docs/hardware.md): parts, wiring and safety
- [How it works](docs/how-it-works.md): data flow, the main loop, code tour and output formats
- [Known issues](docs/known-issues.md): limitations and what to fix next
