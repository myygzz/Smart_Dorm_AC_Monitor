#include "wifi_manager.h"
#include <WiFi.h>

// STUB — replace with real connect + retry logic
bool wifiBegin(const char* ssid, const char* pass) {
  WiFi.begin(ssid, pass);
  return false;  // do not block; real impl polls in wifiIsConnected()
}
bool wifiIsConnected() { return WiFi.status() == WL_CONNECTED; }