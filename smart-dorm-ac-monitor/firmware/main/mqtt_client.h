#pragma once
#include "interfaces.h"

bool mqttBegin();
void mqttLoop();
void mqttPublishEnv(const EnvReading& env);
void mqttPublishAcState(bool on, int temp, int mode, int fan);