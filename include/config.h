#pragma once

// =============================================================================
// PIN ASSIGNMENTS - L298 Motor Driver + Fire Trigger
// =============================================================================

// Motor PWM output (L298 ENA/ENB pin via 2-pole switch for enable)
#define PIN_MOTOR_PWM 25            // PWM output to L298 ENA/ENB (via 2-pole switch)

// Motor direction is handled by external 2-pole switch to L298 IN1/IN2/IN3/IN4
// No direction pin needed - hardware switch handles forward/reverse

// Speed potentiometer (optional - if not connected, defaults to max speed)
#define PIN_SPEED_POT 34            // Analog input for speed potentiometer (ADC1_CH6)
#define POT_DETECTION_THRESHOLD 100 // ADC value below this = no pot connected
#define POT_MAX_ADC_VALUE 4000      // ADC value above this = pot at max (noise margin)

// Fire trigger system
#define PIN_FIRE_INPUT 35           // External 5V button input (drops LOW when pressed)
#define PIN_FIRE_OUTPUT 33          // Output to relay/UI (goes LOW when fire triggered)

// Exhaust system
#define PIN_EXHAUST_SOLENOID 32     // SSR trigger for exhaust solenoid
#define PIN_EXHAUST_IGNITER 27      // Spark igniter control

// Unused legacy pins
// #define PIN_MOTOR_DIRECTION 26   // Not needed - external 2-pole switch
// #define PIN_MOTOR_STOP 27        // Not needed - external switch
// #define PIN_MOTOR_ENABLE 14      // Not needed - external 2-pole switch
// #define PIN_DIRECTION_BUTTON 35  // Not needed - external switch
// #define PIN_ENABLE_SWITCH 36     // Not needed - external switch

// Configuration constants
#define MAX_MOTOR_SPEED 100.0f      // Maximum motor speed percentage (0-100)
#define MAX_ACCELERATION 5.0f       // Maximum acceleration per second (percentage points)
#define SPEED_INCREMENT 10.0f       // Speed increment/decrement percentage (for terminal commands)
#define MOTOR_PWM_FREQUENCY 1000    // PWM frequency for L298 (1kHz recommended)
#define MOTOR_PWM_RESOLUTION 8      // PWM resolution in bits (0-255)
#define MOTOR_PWM_MAX_VALUE 255     // Maximum PWM value

// Fire trigger timing
#define FIRE_DEBOUNCE_MS 50         // Debounce time for fire button
#define FIRE_MIN_PULSE_MS 100       // Minimum fire output pulse duration

// Timing constants
#define ACCELERATION_UPDATE_MS 50   // Update acceleration every 50ms
#define PHYSICAL_INPUT_DEBOUNCE_MS 50  // Debounce time for buttons/switches
#define SERIAL_COMMAND_TIMEOUT_MS 1000 // Timeout for serial command processing

// Web server
#define WEB_SERVER_PORT 80

// Bluetooth is DISABLED to save memory and reduce complexity
// All control is via WiFi web interface or serial

// Hardcoded WiFi (no captive portal)
#ifndef WIFI_SSID
#define WIFI_SSID "waste of money"
#endif
#ifndef WIFI_PASSWORD  
#define WIFI_PASSWORD "CHANGE_ME"
#endif

