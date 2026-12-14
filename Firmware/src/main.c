#include <Arduino.h>

#include "board_profile.h"
#include "diagnostics/logger.h"
#include "hal/arduino_entry.h"
#include "hal/gpio_safe.h"
#include "services/acquisition.h"
#include "services/configuration.h"
#include "services/flash_gate.h"
#include "services/power_coordinator.h"
#include "services/safety.h"
#include "services/snapshot_store.h"
#include "services/StatusLed.h"
#include "services/supervisor.h"
#include "transports/ble_transport.h"
#include "transports/wifi_mqtt.h"

void setup(void) {
  gpioApplySafeDefaults();

  logInit();
  logPrintf(LOG_LEVEL_INFO, "hydroponics firmware - stage 6 (BLE app link, calibration, low-power mode)");
  if (!flashGateInit()) logPrintf(LOG_LEVEL_ERROR, "flash gate init failed - pings unguarded");

  BoardValidation board = boardProfileValidate();
  logPrintf(LOG_LEVEL_INFO, "board gate: power sense %s, relay %s -> %s",
            board.powerSenseAssigned ? "yes" : "NO",
            board.relayAssigned ? "yes" : "NO",
            board.productionReady ? "pass" : "FAIL");

  if (!snapshotStoreInit()) logPrintf(LOG_LEVEL_ERROR, "snapshot store init failed");

  if (!configurationInit()) logPrintf(LOG_LEVEL_ERROR, "configuration init failed - compiled defaults");

  // Start Safety before acquisition so it can receive the first alarm.
  if (!safetyInit()) logPrintf(LOG_LEVEL_ERROR, "safety init failed - relay stays OFF");
  if (!acquisitionInit()) logPrintf(LOG_LEVEL_ERROR, "acquisition init failed");
  if (!powerCoordinatorInit()) logPrintf(LOG_LEVEL_ERROR, "power coordinator init failed - normal mode, no transitions");
  if (!bleTransportInit()) logPrintf(LOG_LEVEL_ERROR, "BLE transport init failed - no app link");
  if (!wifiMqttInit()) logPrintf(LOG_LEVEL_ERROR, "Wi-Fi init failed - Bluetooth only");
  if (!supervisorInit()) logPrintf(LOG_LEVEL_ERROR, "supervisor init failed");
  if (!statusLedInit()) logPrintf(LOG_LEVEL_ERROR, "status LED init failed");
}

void loop(void) {
  vTaskDelay(portMAX_DELAY);
}
