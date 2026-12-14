// Timing and task budgets. Architecture §§6–11.
#pragma once
#include <stdint.h>

// Schedule (§7)
#define CFG_FRAME_PERIOD_MS ((uint32_t)1000)         // ordinary sensors
#define CFG_BME280_PERIOD_MS ((uint32_t)250)         // fast climate check
#define CFG_BME280_BUDGET_MS ((uint32_t)12)          // conversion + read
#define CFG_DS18B20_CONVERSION_MAX_MS ((uint32_t)750)  // 12-bit
#define CFG_DS18B20_BUDGET_MS ((uint32_t)20)
#define CFG_HCSR04_TIMEOUT_MS ((uint32_t)30)
#define CFG_ANALOG_GROUP_BUDGET_MS ((uint32_t)5)
#define CFG_SNAPSHOT_BUDGET_MS ((uint32_t)10)
#define CFG_FRAME_RESERVATION_MS ((uint32_t)150)
#define CFG_SERVICE_STEP_TARGET_MS ((uint32_t)5)

// Staleness (§8)
#define CFG_STALE_BME280_MS ((uint32_t)1000)
#define CFG_STALE_ORDINARY_MS ((uint32_t)3000)

// Queues (§9)
#define CFG_ALARM_DETAIL_QUEUE_LEN ((uint32_t)16)
#define CFG_ALARM_JOURNAL_LEN ((uint32_t)64)
#define CFG_COMMAND_QUEUE_LEN ((uint32_t)8)
#define CFG_TELEMETRY_BACKLOG_LEN ((uint32_t)60)
#define CFG_LOG_QUEUE_LEN ((uint32_t)32)

// Power transitions (§11)
#define CFG_POWER_LOSS_DEBOUNCE_MS ((uint32_t)50)
#define CFG_POWER_RETURN_STABLE_MS ((uint32_t)500)
#define CFG_TRANSITION_ACK_MS ((uint32_t)200)
#define CFG_NETWORK_SHUTDOWN_ACK_MS ((uint32_t)2000)

// Network (§15)
#define CFG_MQTT_BACKOFF_INITIAL_MS ((uint32_t)1000)
#define CFG_MQTT_BACKOFF_MAX_MS ((uint32_t)60000)
#define CFG_MQTT_PUBLISH_PERIOD_MS ((uint32_t)10000)
#define CFG_MQTT_RECONNECT_MS ((uint32_t)5000)
#define CFG_MQTT_NETWORK_TIMEOUT_MS ((uint32_t)1500)  // under TASK_STALL_MS_WIFI_MQTT
#define CFG_BLE_STATE_PERIOD_MS ((uint32_t)2000)
#define CFG_BLE_TELEMETRY_PERIOD_MS ((uint32_t)3000)

// Safety and supervision (§10, §16)
#define CFG_SAFETY_HEALTH_CHECK_MS ((uint32_t)TASK_WAKE_MS_SAFETY)
#define CFG_SUPERVISOR_PERIOD_MS ((uint32_t)TASK_WAKE_MS_SUPERVISOR)
#define CFG_TASK_WATCHDOG_MS ((uint32_t)5000)

// Wi-Fi startup delayed Safety on core 0. Keep Safety on core 1.
// X(id, name, core, priority, stack bytes, wake ms, stall ms). Zero stall disables monitoring.
#define TASK_TABLE(X)                                                               \
  X(SAFETY,                "Safety",        1,    6,    3 * 1024, 100,     1000)    \
  X(POWER_COORDINATOR,     "PowerCoord",    0,    5,    4 * 1024, 100,     1000)    \
  X(ACQUISITION_NORMAL,    "AcqNormal",     1,    4,    4 * 1024, 0,       2000)    \
  X(ACQUISITION_LOW_POWER, "AcqLowPower",   0,    4,    4 * 1024, 0,       0)       \
  X(WIFI_MQTT,             "WifiMqtt",      0,    2,    6 * 1024, 50,      2000)    \
  X(BLE_TRANSPORT,         "BleTransport",  0,    2,    6 * 1024, 50,      2000)    \
  X(CONFIGURATION,         "Configuration", 0,    2,    4 * 1024, 500,     3000)    \
  X(SUPERVISOR,            "Supervisor",    0,    1,    3 * 1024, 1000,    0)       \
  X(SERIAL_LOGGER,         "SerialLogger",  1,    1,    2 * 1024, 0,       2000)    \
  X(STATUS_LED,            "StatusLed",     0,    1,    2 * 1024, 0,       0)

// The unpinned MQTT task must stay below Safety and acquisition in priority.
#define CFG_MQTT_TASK_PRIORITY ((uint8_t)2)
#define CFG_MQTT_TASK_STACK_BYTES ((uint32_t)6 * 1024)

typedef uint8_t TaskId;
#define TASK_X_ID(id, name, core, prio, stack, wake, stall) TASK_ID_##id,
enum { TASK_TABLE(TASK_X_ID) TASK_ID_COUNT };
#define TASK_X_STACK(id, name, core, prio, stack, wake, stall) TASK_STACK_##id = (stack),
enum { TASK_TABLE(TASK_X_STACK) };
#define TASK_X_WAKE(id, name, core, prio, stack, wake, stall) TASK_WAKE_MS_##id = (wake),
enum { TASK_TABLE(TASK_X_WAKE) };
#define TASK_X_STALL(id, name, core, prio, stack, wake, stall) TASK_STALL_MS_##id = (stall),
enum { TASK_TABLE(TASK_X_STALL) };

#ifdef __cplusplus
#define CFG_STATIC_ASSERT static_assert
#else
#define CFG_STATIC_ASSERT _Static_assert
#endif
#define TASK_X_CHECK(id, name, core, prio, stack, wake, stall)                                              \
  CFG_STATIC_ASSERT((core) == 0 || (core) == 1, #id ": core must be 0 or 1");                               \
  CFG_STATIC_ASSERT((prio) >= 1 && (prio) <= 10, #id ": keep priorities 1-10, far below the radio tasks");  \
  CFG_STATIC_ASSERT((stack) >= 2048 && (stack) % 4 == 0, #id ": stack below 2 KiB or not a multiple of 4"); \
  CFG_STATIC_ASSERT((stall) == 0 || ((stall) >= 2 * (wake) && (stall) < CFG_TASK_WATCHDOG_MS),             \
                    #id ": stall_ms must be >= 2 x wake_ms and below the task watchdog");
TASK_TABLE(TASK_X_CHECK)

typedef struct TaskSpec {
  const char* name;
  uint8_t core;
  uint8_t priority;
  uint32_t stackBytes;
  uint32_t wakeMs;   // 0 = no fixed wake
  uint32_t stallMs;  // 0 = not watched by the Supervisor
} TaskSpec;

static inline const TaskSpec* cfgTaskSpec(TaskId id) {
#define TASK_X_SPEC(id, name, core, prio, stack, wake, stall) {name, core, prio, stack, wake, stall},
  static const TaskSpec kTaskSpecs[TASK_ID_COUNT] = {TASK_TABLE(TASK_X_SPEC)};
#undef TASK_X_SPEC
  return &kTaskSpecs[id < TASK_ID_COUNT ? id : 0];
}

// CPU frequency (§13) - 80 MHz low power is only a candidate
#define CFG_CPU_MHZ_NORMAL ((uint32_t)160)
