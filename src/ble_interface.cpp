#include "ble_interface.h"
#include "config.h"
#include "logging.h"

// ============================================================================
// BLUETOOTH IS DISABLED
// All Bluetooth functionality has been removed to save memory and complexity.
// Control is available via WiFi web interface or serial.
// ============================================================================

#ifdef DISABLE_BLUETOOTH

// Stub implementations when Bluetooth is disabled
void initBLEInterface() {
    Logger.println("ℹ️ BLE interface disabled (DISABLE_BLUETOOTH=1)");
}

void updateBLEInterface() {
    // No-op when disabled
}

void initBluetoothClassic() {
    Logger.println("ℹ️ Bluetooth Classic disabled (DISABLE_BLUETOOTH=1)");
}

void updateBluetoothClassic() {
    // No-op when disabled
}

#else

// Full implementation would go here if Bluetooth were enabled
// But since we're disabling it, this section is empty

void initBLEInterface() {}
void updateBLEInterface() {}
void initBluetoothClassic() {}
void updateBluetoothClassic() {}

#endif // DISABLE_BLUETOOTH
