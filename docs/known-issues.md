# Known issues

Things that work but aren't right yet, most important first. Each is a good next thing to fix.

## Privacy and security

- **Open broker.** `test.mosquitto.org` on port 1883 has no login and no encryption, so anyone can subscribe to `rafdytester/1` and see the heart readings, or publish fake ones into it. For anything beyond a demo, use your own broker with TLS and a username and password.
- **Fixed client ID.** If another client connects to the broker with the same `MQTT_CLIENT_ID`, the broker disconnects the ESP32. Adding a unique suffix, such as part of the board's MAC address, avoids that.

## Firmware

- **The board hears its own readings.** It subscribes to the topic it publishes to, so every reading comes back from the broker and is printed to serial a second time, mixed in with the live ones. That makes serial plots look wrong. Not subscribing, or subscribing to a separate topic for commands, fixes it.
- **Uneven sample rate, no timestamps.** The loop only pauses 10 ms, so the time between readings depends on how long printing and MQTT take. At 9600 baud, serial carries about 960 bytes a second and each loop prints about 12 (the reading plus its echo), so serial tops out at roughly 80 readings a second and then holds the loop back. Messages carry no timestamp or counter, so a receiver can't tell exactly when each reading was taken, and heart-rate math needs that. A timer-driven sample rate, a faster baud rate and timestamps would fix it.
- **One MQTT message per reading.** Dozens of tiny messages a second is a lot for a public broker. Batches (say 25 readings per message, with a timestamp) would be much lighter.
- **Reconnecting pauses sampling.** If the broker connection drops, the loop tries to reconnect on every pass, and each try can block for several seconds, so no readings are taken meanwhile.
- **Leads-off isn't sent over MQTT.** `!` only goes to serial, so a remote viewer can't tell an electrode coming off from the board going offline.

## Missing web dashboard

The project was meant to include a web page that plots the readings live. Commit `7bf271f` tried to add it as `www/`, but git saved only a reference to commit `a842396` in another repository, not the files, so the dashboard isn't in this repo. Until it's rebuilt, any MQTT client can show the stream (see [How it works](how-it-works.md#mqtt)).

## Build

- **The ESP32 platform isn't pinned.** `platform = espressif32` in `platformio.ini` pulls the newest ESP32 tools, not the 2020 versions this code was written against. The code only uses basic Arduino functions, so it should still build; if it doesn't, pin an older platform version.
- **macOS-specific upload port.** `upload_port` names the port an older Silicon Labs USB driver creates on macOS. Newer macOS versions often call it `/dev/cu.usbserial-…`, and Linux and Windows use other names. Deleting the line lets PlatformIO find the port itself.
