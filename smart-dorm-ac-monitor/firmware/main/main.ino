#include "config.h"
#include "interfaces.h"

#ifdef TEST_SENSORS
  #include "sensors.h"
  #include "display.h"
#endif

#ifdef TEST_IR
  #include "ir_send.h"
  #include "ir_codes.h"
#endif

#ifdef TEST_MQTT
  #include "wifi_manager.h"
  #include "mqtt_client.h"
#endif

#ifdef TEST_ALL
  #include "sensors.h"
  #include "display.h"
  #include "ir_send.h"
  #include "ir_codes.h"
  #include "wifi_manager.h"
  #include "mqtt_client.h"
#endif

#if !defined(TEST_SENSORS) && !defined(TEST_IR) && !defined(TEST_MQTT) && !defined(TEST_ALL)
  #error "Exactly one TEST_* flag must be defined in config.h"
#endif

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== Smart Dorm AC Monitor ===");

#ifdef TEST_SENSORS
  Serial.println("Mode: TEST_SENSORS");
  if (!sensors_init()) Serial.println("sensors_init FAILED");
  if (!display_init()) Serial.println("display_init FAILED");
#endif

#ifdef TEST_IR
  Serial.println("Mode: TEST_IR");
  if (!ir_init()) Serial.println("ir_init FAILED");
#endif

#ifdef TEST_MQTT
  Serial.println("Mode: TEST_MQTT");
  if (!wifi_init()) {
    Serial.println("wifi_init FAILED");
  } else if (!wifi_connect()) {
    Serial.println("wifi_connect FAILED — creds?");
  } else if (!mqtt_init()) {
    Serial.println("mqtt_init FAILED");
  } else if (!mqtt_connect()) {
    Serial.println("mqtt_connect FAILED — broker?");
  } else {
    Serial.println("MQTT TEST: all good");
  }
#endif

#ifdef TEST_ALL
  Serial.println("Mode: TEST_ALL");
  sensors_init();
  display_init();
  ir_init();
  wifi_init();
  if (wifi_connect()) {
    mqtt_init();
    mqtt_connect();
  }
#endif
}

void loop() {
#ifdef TEST_SENSORS
  float t = 0, h = 0;
  bool ok = sensors_read(&t, &h);
  display_clear();
  if (ok) display_show_values(t, h);
  else    display_show_message("DHT11 error");
  delay(2000);
#endif

#ifdef TEST_IR
  ir_loop();
  delay(100);
#endif

#ifdef TEST_MQTT
  mqtt_loop();
  delay(100);
#endif

#ifdef TEST_ALL
  mqtt_loop();
  delay(100);
#endif
}