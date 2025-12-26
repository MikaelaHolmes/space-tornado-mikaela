#include "motor_control.h"
#include "config.h"
#include "rocket_state.h"
#include "logging.h"
#include <Arduino.h>

// PWM channel for motor speed
#define MOTOR_PWM_CHANNEL 0

void initMotorControl() {
    // Configure PWM for speed control to L298 ENA/ENB
    // The L298 enable pins control motor speed via PWM
    // Direction is handled by external 2-pole switches to IN1/IN2/IN3/IN4
    // Enable is handled by external 2-pole switch connecting PWM to ENA/ENB
    
    ledcSetup(MOTOR_PWM_CHANNEL, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
    ledcAttachPin(PIN_MOTOR_PWM, MOTOR_PWM_CHANNEL);
    
    // Initialize to zero speed
    ledcWrite(MOTOR_PWM_CHANNEL, 0);
    
    Logger.println("✅ Motor control initialized (L298 PWM mode)");
    Logger.printf("   PWM Pin: GPIO%d, Freq: %dHz, Resolution: %d-bit\n", 
                  PIN_MOTOR_PWM, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
    Logger.println("   Direction: External 2-pole switch");
    Logger.println("   Enable: External 2-pole switch to L298 ENA/ENB");
}

float calculateAcceleratedSpeed(float currentSpeed, float targetSpeed, float deltaTimeSeconds) {
    if (deltaTimeSeconds <= 0.0f) {
        return currentSpeed;
    }
    
    float difference = targetSpeed - currentSpeed;
    
    // If already at target, return it
    if (abs(difference) < 0.1f) {
        return targetSpeed;
    }
    
    // Calculate maximum change per second (percentage points)
    float maxChangePerSecond = MAX_ACCELERATION;
    
    // Calculate maximum change for this time period
    float maxChange = maxChangePerSecond * deltaTimeSeconds;
    
    // Apply logarithmic curve: change rate is proportional to remaining difference
    // This creates smooth acceleration/deceleration
    float changeRate = abs(difference) / 100.0f; // Normalize to 0-1
    float logarithmicFactor = log10(1.0f + changeRate * 9.0f); // Log curve: 0 to ~1
    float adjustedMaxChange = maxChange * (0.3f + 0.7f * logarithmicFactor); // Scale between 30-100% of max
    
    // Limit change to adjusted maximum
    float change = (difference > 0) ? 
        min(adjustedMaxChange, difference) : 
        max(-adjustedMaxChange, difference);
    
    return currentSpeed + change;
}

void updateMotorControl() {
    unsigned long currentTime = millis();
    float deltaTimeSeconds = (currentTime - rocketState.lastSpeedUpdate) / 1000.0f;
    
    // Update acceleration curve
    if (deltaTimeSeconds > 0.001f) { // Only if significant time has passed
        // Update current speed using acceleration curve
        if (isEnabled() && !isEmergencyStop()) {
            rocketState.currentSpeed = calculateAcceleratedSpeed(
                rocketState.currentSpeed, 
                rocketState.targetSpeed, 
                deltaTimeSeconds
            );
        } else {
            // System disabled or emergency stop - decelerate to zero
            rocketState.currentSpeed = calculateAcceleratedSpeed(
                rocketState.currentSpeed, 
                0.0f, 
                deltaTimeSeconds
            );
        }
        
        rocketState.lastSpeedUpdate = currentTime;
    }
    
    // Apply motor control outputs - just PWM, no direction/enable pins
    // Direction and enable are handled by external switches
    if (isEmergencyStop() || !isEnabled()) {
        // Emergency stop or disabled - zero PWM
        ledcWrite(MOTOR_PWM_CHANNEL, 0);
    } else {
        // Normal operation - output PWM based on current speed
        uint8_t pwmValue = (uint8_t)((rocketState.currentSpeed / MAX_MOTOR_SPEED) * MOTOR_PWM_MAX_VALUE);
        ledcWrite(MOTOR_PWM_CHANNEL, pwmValue);
    }
}

