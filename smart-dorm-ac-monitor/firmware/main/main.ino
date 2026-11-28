#include "config.h"
#include "interfaces.h"

#include "sensors.h"
#include "display.h"
#include "ir_send.h"
#include "wifi_manager.h"
#include "mqtt_client.h"

// ------- shared state (used by TEST_ALL only) -------
EnvReading g_env = {0.0f, 0.0f, false};
bool g_acOn   = false;
int  g_acTemp = 24;
int  g_acMode = 0;   // cool
int  g_acFan  = 0;   // auto
bool g_wifiOk = false;
bool g_mqttOk = false;

unsigned long g_lastEnvMs  = 0;
unsigned long g_lastMqttMs = 0;
const unsigned long ENV_INTERVAL_MS  = 5000;
const unsigned long MQTT_INTERVAL_MS = 2000;

// =====================================================================
// TEST_SENSORS — Person Jay's board slot
// =====================================================================
#ifdef TEST_SENSORS
void setup() {
  Serial.begin(115200);
  Serial.println("\n[TEST_SENSORS]");
  displayBegin();
  bool ok = sensorsBegin();
  Serial.printf("sensorsBegin: %s\n", ok ? "OK" : "FAIL");
}

void loop() {
  EnvReading r = sensorsRead();
  Serial.printf("T=%.1fC  H=%.1f%%  valid=%d\n",
                r.temperature_c, r.humidity_pct, r.valid ? 1 : 0);
  displayUpdate(r, "SENSOR TEST", false, false);
  delay(2000);
}
#endif

// =====================================================================
// TEST_IR — Person Kass's board slot
// =====================================================================
#ifdef TEST_IR
void setup() {
  Serial.begin(115200);
  Serial.println("\n[TEST_IR]");
  bool ok = irBegin();
  Serial.printf("irBegin: %s\n", ok ? "OK" : "FAIL");
  // TODO Person B: replace this with the IR capture / send test
}

void loop() {
  // TODO Person B
  delay(1000);
}
#endif

// =====================================================================
// TEST_MQTT — Person Miguel's board slot (dashboard testing)
// =====================================================================
#ifdef TEST_MQTT
void setup() {
  Serial.begin(115200);
  Serial.println("\n[TEST_MQTT]");
  displayBegin();
  wifiBegin(WIFI_SSID, WIFI_PASS);
  Serial.println("Wi-Fi connecting...");
}

void loop() {
  if (!g_wifiOk && wifiIsConnected()) {
    g_wifiOk = true;
    Serial.println("Wi-Fi OK");
    g_mqttOk = mqttBegin();
    Serial.printf("MQTT: %s\n", g_mqttOk ? "OK" : "FAIL");
  }
  if (g_mqttOk) {
    mqttLoop();
    unsigned long now = millis();
    if (now - g_lastMqttMs >= MQTT_INTERVAL_MS) {
      g_lastMqttMs = now;
      EnvReading fake = {25.5f, 55.0f, true};   // fake sensor for dashboard-only test
      mqttPublishEnv(fake);
      mqttPublishAcState(g_acOn, g_acTemp, g_acMode, g_acFan);
    }
  }
  delay(200);
}
#endif

// =====================================================================
// TEST_ALL — final end-to-end (Phase P3)
// =====================================================================
#ifdef TEST_ALL
void setup() {
  Serial.begin(115200);
  Serial.println("\n[TEST_ALL]");
  displayBegin();
  sensorsBegin();
  irBegin();
  wifiBegin(WIFI_SSID, WIFI_PASS);
}

void loop() {
  unsigned long now = millis();

  // Wi-Fi → MQTT bring-up
  if (!g_wifiOk && wifiIsConnected()) {
    g_wifiOk = true;
    g_mqttOk = mqttBegin();
    Serial.printf("Wi-Fi OK  MQTT: %d\n", g_mqttOk);
  }

  // Read sensors
  if (now - g_lastEnvMs >= ENV_INTERVAL_MS) {
    g_lastEnvMs = now;
    g_env = sensorsRead();
  }

  // Display
  displayUpdate(g_env, g_acOn ? "ON" : "OFF", g_wifiOk, g_mqttOk);

  // MQTT publish
  if (g_mqttOk) {
    mqttLoop();
    if (now - g_lastMqttMs >= MQTT_INTERVAL_MS) {
      g_lastMqttMs = now;
      mqttPublishEnv(g_env);
      mqttPublishAcState(g_acOn, g_acTemp, g_acMode, g_acFan);
    }
  }

  delay(50);
}
#endif

// =====================================================================
// Guard: exactly one TEST_* flag must be defined in config.h
// =====================================================================
#if !defined(TEST_SENSORS) && !defined(TEST_IR) && !defined(TEST_MQTT) && !defined(TEST_ALL)
  #error "Define exactly one TEST_* flag in config.h"
#endif