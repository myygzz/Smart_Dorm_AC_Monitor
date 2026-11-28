#pragma once

// ===== Jay: Sensors =====
struct EnvReading { float temperature_c; float humidity_pct; bool valid; };
bool       sensorsBegin();
EnvReading sensorsRead();

// ===== Jay: Display =====
void displayBegin();
void displayUpdate(const EnvReading& env, const char* acStatus,
                   bool wifiOk, bool mqttOk);

// ===== Kass: IR / AC =====
bool irBegin();
bool acPower(bool on);
bool acSetTemp(int celsius);           // 16..30
bool acSetMode(int mode);              // 0=cool 1=heat 2=fan 3=dry 4=auto
bool acSetFan(int level);              // 0=auto 1=low 2=med 3=high
bool acSetSwing(bool on);

// ===== Miguel: MQTT =====
bool mqttBegin();
void mqttLoop();
void mqttPublishEnv(const EnvReading& env);
void mqttPublishAcState(bool on, int temp, int mode, int fan);
