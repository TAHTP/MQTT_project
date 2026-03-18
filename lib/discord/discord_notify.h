#ifndef DISCORD_NOTIFY_H
#define DISCORD_NOTIFY_H
#include <Arduino.h>

void sendToDiscord(const char* webhook, String message);
void sendSystemOnline();
void sendSensorLog(float t, float h);
void checkCriticalAlert(float temp);

#endif