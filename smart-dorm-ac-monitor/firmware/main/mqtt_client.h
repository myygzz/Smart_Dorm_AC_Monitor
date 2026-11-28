#pragma once

bool mqtt_init();
bool mqtt_connect();
bool mqtt_is_connected();
void mqtt_loop();
bool mqtt_publish(const char* topic, const char* payload);