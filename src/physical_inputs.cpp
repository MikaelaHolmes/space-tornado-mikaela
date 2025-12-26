#include "physical_inputs.h"
#include "config.h"
#include "rocket_state.h"
#include "motor_control.h"
#include "logging.h"
#include <Arduino.h>

// Fire trigger state
static unsigned long lastFireInputChange = 0;
static bool lastFireInputState = HIGH;
static bool potConnected = false;

// Check if potentiometer is connected by reading ADC value
// If ADC reads near 0 (floating/disconnected), assume no pot
static bool checkPotConnected() {
    int reading = analogRead(PIN_SPEED_POT);
    // If reading is very low (below threshold), pot is likely not connected
    // Also do multiple reads to be sure
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += analogRead(PIN_SPEED_POT);
        delay(1);
    }
    int avg = sum / 5;
    return (avg > POT_DETECTION_THRESHOLD);
}

void initPhysicalInputs() {
    // Configure fire trigger input (external 5V button, drops LOW when pressed)
    pinMode(PIN_FIRE_INPUT, INPUT_PULLUP);
    
    // Configure fire trigger output (relay to UI, mirrors input)
    pinMode(PIN_FIRE_OUTPUT, OUTPUT);
    digitalWrite(PIN_FIRE_OUTPUT, HIGH);  // Start HIGH (not firing)
    
    // Read initial fire input state
    lastFireInputState = digitalRead(PIN_FIRE_INPUT);
    
    // Check if potentiometer is connected
    potConnected = checkPotConnected();
    if (potConnected) {
        Logger.println("✅ Speed potentiometer detected");
    } else {
        Logger.println("⚠️ No potentiometer detected - defaulting to MAX speed");
        // Set speed to max since no pot
        updateTargetSpeed(MAX_MOTOR_SPEED);
    }
    
    // System starts enabled (no enable switch in this config)
    setEnabled(true);
    
    Logger.println("✅ Physical inputs initialized");
    Logger.printf("   Fire input: GPIO%d, Fire output: GPIO%d\n", PIN_FIRE_INPUT, PIN_FIRE_OUTPUT);
}

void updatePhysicalInputs() {
    unsigned long currentTime = millis();
    
    // =========================================================================
    // FIRE TRIGGER RELAY
    // External 5V button drops to LOW when pressed
    // We relay this to an output pin for UI/other systems
    // =========================================================================
    bool fireInputState = digitalRead(PIN_FIRE_INPUT);
    
    if (fireInputState != lastFireInputState) {
        // Debounce
        if (currentTime - lastFireInputChange > FIRE_DEBOUNCE_MS) {
            lastFireInputChange = currentTime;
            lastFireInputState = fireInputState;
            
            // Relay the input to output (inverted: input LOW = output LOW = firing)
            digitalWrite(PIN_FIRE_OUTPUT, fireInputState);
            
            if (fireInputState == LOW) {
                // Fire button pressed
                setFiringThrusters(true);
                Logger.println("🔥 FIRE TRIGGERED (external button)");
            } else {
                // Fire button released
                setFiringThrusters(false);
                Logger.println("   Fire trigger released");
            }
        }
    }
    
    // =========================================================================
    // SPEED POTENTIOMETER (if connected)
    // If pot is connected, use it to control speed
    // If not connected, speed stays at max (set during init)
    // =========================================================================
    if (potConnected) {
        int potValue = analogRead(PIN_SPEED_POT);
        
        // Re-check if pot got disconnected (reading drops to near 0)
        if (potValue < POT_DETECTION_THRESHOLD) {
            // Pot might have been disconnected
            static unsigned long potDisconnectTime = 0;
            if (potDisconnectTime == 0) {
                potDisconnectTime = currentTime;
            } else if (currentTime - potDisconnectTime > 1000) {
                // Pot has been reading low for 1 second - assume disconnected
                potConnected = false;
                updateTargetSpeed(MAX_MOTOR_SPEED);
                Logger.println("⚠️ Potentiometer disconnected - defaulting to MAX speed");
                potDisconnectTime = 0;
            }
        } else {
            // Pot is connected and reading valid
            // Convert ADC reading (0-4095 for ESP32) to speed percentage (0-100)
            // Clamp at POT_MAX_ADC_VALUE to handle noise at max position
            if (potValue > POT_MAX_ADC_VALUE) potValue = 4095;
            float speedPercent = (potValue / 4095.0f) * MAX_MOTOR_SPEED;
            updateTargetSpeed(speedPercent);
        }
    }
}

