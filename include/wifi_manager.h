#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <ArduinoOTA.h>
#include "config.h"

typedef void (*WiFiConnectedCallback)();

#ifndef OTA_HOSTNAME
#define OTA_HOSTNAME "space-tornado"
#endif

#ifndef OTA_PASSWORD
#define OTA_PASSWORD "tornado-ota-2024"
#endif

#ifndef OTA_PORT
#define OTA_PORT 3232
#endif

void initWiFi(WiFiConnectedCallback onConnected = nullptr);
void initOTA();
void startOTA();
void stopOTA();
bool connectToWiFi();
void handleWiFiLoop();

extern bool isConfigMode;

#endif // WIFI_MANAGER_H

