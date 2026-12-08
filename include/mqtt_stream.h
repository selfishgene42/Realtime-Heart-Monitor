// WiFi and MQTT: gets readings from the board to the broker.
#pragma once

// Connects to WiFi with the details in secrets.h. Waits until it's connected.
void wifiConnect();

// Points the MQTT client at the broker. Call once, after wifiConnect().
void mqttBegin();

// Call on every loop: connects to the broker if needed, then handles incoming
// messages (they're printed to serial).
void mqttLoop();

// Publishes one reading to MQTT_TOPIC as plain text, e.g. "2048".
void mqttPublish(int sample);
