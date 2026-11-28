#pragma once
#include "secret.h"

// I2C OLED
#define PIN_I2C_SDA   21
#define PIN_I2C_SCL   22
#define OLED_ADDR     0x3C
#define OLED_W        128
#define OLED_H        64

// DHT11
#define PIN_DHT       4
#define DHT_TYPE      DHT11

// IR
#define PIN_IR_RECV   27   // input
#define PIN_IR_SEND   18   // PWM-capable output

// Wi-Fi / MQTT (fill in P1, not P0)
#define WIFI_SSID     ""
#define WIFI_PASS     ""
#define MQTT_BROKER   ""
#define MQTT_PORT     1883

// Test switches — exactly ONE active in P1
// #define TEST_SENSORS
// #define TEST_IR
// #define TEST_MQTT
// #define TEST_ALL
