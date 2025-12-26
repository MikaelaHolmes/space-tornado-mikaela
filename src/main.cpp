#include <Arduino.h>
#include "config.h"
#include "logging.h"
#include "rocket_state.h"
#include "motor_control.h"
#include "physical_inputs.h"
#include "exhaust_control.h"
#include "wifi_manager.h"
#include "serial_interface.h"

// Bluetooth is disabled via build flags

void setup() {
    delay(1000); // Allow serial to initialize
    
    // Initialize logging first
    Logger.addLogger(Serial);
    Logger.println("\n\n=== Space Tornado Starting ===\n");
    Logger.println("Bluetooth: DISABLED");
    
    // Initialize all systems
    initRocketState();
    initMotorControl();
    initPhysicalInputs();
    initExhaustControl();
    initSerialInterface();
    
    // Initialize WiFi with hardcoded credentials (no captive portal)
    initWiFi([]() {
        Logger.println("✅ WiFi connected - web interface available");
    });
    
    // Initialize OTA
    initOTA();
    
    Logger.println("✅ Space Tornado initialized and ready!");
}

void loop() {
    // Handle WiFi management (non-blocking)
    handleWiFiLoop();
    
    // Update physical inputs (potentiometer, fire button relay)
    updatePhysicalInputs();
    
    // Update motor control (PWM output)
    updateMotorControl();
    
    // Update exhaust control
    updateExhaustControl();
    
    // Handle serial interface (terminal commands)
    updateSerialInterface();
    
    // Small delay to prevent tight loop
    delay(10);
}
