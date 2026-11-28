#include <WiFi.h>
#include "wifi_manager.h"
#include "config.h"

bool wifi_init() {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname("smart-dorm-ac");
    return true;
}

bool wifi_connect() {
    if (WiFi.status() == WL_CONNECTED) return true;

    Serial.print("WiFi connecting to ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASS);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("WiFi OK, IP: ");
        Serial.println(WiFi.localIP());
        return true;
    }
    Serial.println("WiFi FAILED (timeout)");
    return false;
}

bool wifi_is_connected() {
    return WiFi.status() == WL_CONNECTED;
}