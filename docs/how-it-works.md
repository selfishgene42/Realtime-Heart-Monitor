# How it works

## Data flow

```
ECG pads ──► AD8232 ──► ESP32 ──WiFi──► test.mosquitto.org:1883 ──► any MQTT client
                          │              topic rafdytester/1
                          └──USB serial──► your computer
```

The AD8232 turns the heart's electrical activity into a voltage. The ESP32 measures that voltage over and over, prints each reading over USB serial and publishes it to an MQTT topic, where any MQTT client can subscribe to it.

## Startup

`setup()` in `src/main.cpp`:

1. Opens serial at 9600 baud.
2. Sets the two lead-off pins as inputs (`ecgBegin()`).
3. Connects to WiFi (`wifiConnect()`), printing a dot every half second until it's connected and then the board's IP address. It keeps waiting forever if the network never appears.
4. Tells the MQTT client which broker to use (`mqttBegin()`). The connection itself is made on the first loop.

## The main loop

`loop()` repeats forever:

1. `mqttLoop()` connects to the broker if needed, then handles incoming messages.
2. `ecgLeadsOff()` checks LO+ and LO-. If an electrode is off, the board prints `!` and skips to step 4.
3. Otherwise `ecgRead()` takes one reading, which is printed to serial and published with `mqttPublish()`.
4. Waits 10 ms (`LOOP_DELAY_MS`).

That caps readings at about 100 a second. In practice there are fewer and they aren't evenly spaced; [known issues](known-issues.md#firmware) explains why.

## Code tour

| File | What it does |
|------|--------------|
| `src/main.cpp` | `setup()` and `loop()`: puts the pieces together |
| `src/ecg_sensor.cpp` | Sets up the lead-off pins, checks them and reads the ECG signal |
| `src/mqtt_stream.cpp` | Connects to WiFi, keeps the MQTT connection up, publishes readings and prints incoming messages |
| `include/ecg_sensor.h`, `include/mqtt_stream.h` | The functions each of those files offers, with a comment on each |
| `include/monitor_config.h` | Every setting: pins, serial speed, loop delay, MQTT broker, port, client ID and topic |
| `include/secrets.h` | Your WiFi name and password. Gitignored; create it from `secrets.example.h`. |

## Outputs

### Serial (USB, 9600 baud)

After the startup messages, one line per loop:

- **A number from 0 to 4095:** the raw 12-bit reading. Between heartbeats it sits around the middle of the range; each beat shows up as a sharp spike.
- **`!`:** an electrode is off.

The board also subscribes to the topic it publishes to, so readings coming back from the broker get printed too, mixed in with the live ones ([known issues](known-issues.md#firmware)).

### MQTT

- **Broker:** `test.mosquitto.org`, port 1883 (public: no login, no encryption)
- **Topic:** `rafdytester/1`
- **Payload:** one reading per message as plain text, e.g. `2048`
- **Client ID:** `rafdyamestira`

Nothing is published while an electrode is off. To watch the stream from a computer:

```sh
mosquitto_sub -h test.mosquitto.org -t rafdytester/1
```

## Changing settings

Everything lives in `include/monitor_config.h`. If you change `SERIAL_BAUD`, set `monitor_speed` in `platformio.ini` to the same value, or the serial monitor will show garbage.
