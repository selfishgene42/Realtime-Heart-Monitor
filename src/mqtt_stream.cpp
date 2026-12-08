#include "mqtt_stream.h"

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>

#include "monitor_config.h"
#include "secrets.h"

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);

// Prints every message that arrives on a subscribed topic.
static void onMessage(char* /*topic*/, byte* payload, unsigned int length) {
  String text;
  for (unsigned int i = 0; i < length; i++) {
    text += (char)payload[i];
  }
  Serial.println(text);
}

// Connects to the broker and subscribes to MQTT_TOPIC. That's the topic the
// readings are published to, so they come straight back through onMessage
// (see docs/known-issues.md).
static void mqttConnect() {
  if (mqtt.connect(MQTT_CLIENT_ID)) {
    mqtt.subscribe(MQTT_TOPIC);
  }
}

void wifiConnect() {
  Serial.println("Attempting to connect...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void mqttBegin() {
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(onMessage);
}

void mqttLoop() {
  if (!mqtt.connected()) {
    mqttConnect();
  }
  mqtt.loop();
}

void mqttPublish(int sample) {
  mqtt.publish(MQTT_TOPIC, String(sample).c_str());
}
