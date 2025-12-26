#include "wifi_manager.h"
#include "logging.h"
#include "web_interface.h"
#include <nvs_flash.h>
#include <ESPmDNS.h>

// WiFi Setup Variables - simplified, no captive portal
bool isConfigMode = false;

// WiFi connection callback
static WiFiConnectedCallback wifiConnectedCallback = nullptr;

bool connectToWiFi() {
    Logger.printf("📡 Connecting to WiFi: %s\n", WIFI_SSID);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    Logger.println("📡 WiFi connection initiated in background");
    return true;
}

void initWiFi(WiFiConnectedCallback onConnected) {
    Logger.printf("🔧 Starting WiFi initialization (hardcoded credentials)...\n");
    Logger.printf("   SSID: %s\n", WIFI_SSID);
    
    wifiConnectedCallback = onConnected;
    isConfigMode = false;
    
    connectToWiFi();
    
    Logger.println("📡 WiFi initialization complete - connection status will be monitored in background");
}

void initOTA() {
    ArduinoOTA.setHostname(OTA_HOSTNAME);
    ArduinoOTA.setPassword(OTA_PASSWORD);
    ArduinoOTA.setPort(OTA_PORT);
    
    ArduinoOTA.onStart([]() { Logger.println("OTA Start"); });
    ArduinoOTA.onEnd([]() { Logger.println("OTA End"); });
    ArduinoOTA.onError([](ota_error_t error) { Logger.printf("OTA Error: %u\n", error); });
    
    Logger.println("🔄 OTA configuration complete - will start when WiFi is ready");
}

void startOTA() {
    ArduinoOTA.begin();
    Logger.printf("✅ OTA Ready: %s:%d\n", WiFi.localIP().toString().c_str(), OTA_PORT);
}

void stopOTA() {
    ArduinoOTA.end();
    Logger.println("🔄 OTA stopped due to WiFi change");
}

void handleWiFiLoop() {
    static bool connectionLogged = false;
    static bool otaStarted = false;
    static unsigned long lastReconnectAttempt = 0;
    
    if (WiFi.getMode() == WIFI_STA) {
        if (WiFi.status() == WL_CONNECTED && !connectionLogged) {
            Logger.printf("✅ WiFi connected successfully!\n");
            Logger.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
            Logger.printf("Signal Strength: %d dBm\n", WiFi.RSSI());
            
            IPAddress dns1(8, 8, 8, 8);
            IPAddress dns2(1, 1, 1, 1);
            WiFi.config(WiFi.localIP(), WiFi.gatewayIP(), WiFi.subnetMask(), dns1, dns2);
            Logger.println("🌐 DNS configured: 8.8.8.8, 1.1.1.1");
            
            if (wifiConnectedCallback != nullptr) {
                Logger.println("📞 Calling WiFi connected callback...");
                wifiConnectedCallback();
            }
            
            // Start mDNS so device is discoverable at spacetornado.local
            if (MDNS.begin("spacetornado")) {
                MDNS.addService("http", "tcp", 80);
                Logger.println("📡 mDNS started: spacetornado.local");
            } else {
                Logger.println("⚠️ mDNS failed to start");
            }
            
            if (!otaStarted) {
                startOTA();
                otaStarted = true;
            }
            connectionLogged = true;
            // Initialize main web interface when connected
            extern void initWebInterface();
            initWebInterface();
        } else if (WiFi.status() != WL_CONNECTED && connectionLogged) {
            // Lost connection - try to reconnect
            Logger.println("⚠️ WiFi connection lost - attempting reconnect...");
            connectionLogged = false;
            if (otaStarted) {
                stopOTA();
                otaStarted = false;
            }
        } else if (WiFi.status() != WL_CONNECTED && !connectionLogged) {
            // Not connected - retry every 10 seconds
            if (millis() - lastReconnectAttempt > 10000) {
                Logger.println("📡 Retrying WiFi connection...");
                WiFi.disconnect();
                WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
                lastReconnectAttempt = millis();
            }
        }
    }
    
    if (otaStarted && WiFi.status() == WL_CONNECTED) {
        ArduinoOTA.handle();
    }
    
    // Web interface is handled asynchronously by AsyncWebServer
}

