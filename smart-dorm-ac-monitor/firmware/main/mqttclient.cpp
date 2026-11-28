#include <WiFiClient.h>
#include <PubSubClient.h>
#include "mqtt_client.h"
#include "wifi_manager.h"
#include "config.h"

static WiFiClient   wifiClient;
static PubSubClient mqtt(wifiClient);
static unsigned long lastReconnectAttempt = 0;

bool mqtt_init() {
    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    return true;
}

bool mqtt_connect() {
    if (!wifi_is_connected()) return false;
    if (mqtt.connected())      return true;

    Serial.print("MQTT connecting to ");
    Serial.print(MQTT_BROKER);
    Serial.print(":");
    Serial.println(MQTT_PORT);

    if (mqtt.connect("esp32-dorm-monitor")) {
        Serial.println("MQTT OK");
        return true;
    }
    Serial.print("MQTT FAILED, state=");
    Serial.println(mqtt.state());
    return false;
}

bool mqtt_is_connected() {
    return mqtt.connected();
}

void mqtt_loop() {
    if (!mqtt.connected()) {
        if (millis() - lastReconnectAttempt > 5000) {
            lastReconnectAttempt = millis();
            mqtt_connect();
        }
    } else {
        mqtt.loop();
    }
}

bool mqtt_publish(const char* topic, const char* payload) {
    if (!mqtt.connected()) return false;
    return mqtt.publish(topic, payload);
}