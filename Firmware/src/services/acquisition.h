// Only the lease holder accesses the buses. External power uses AcqNormal on core 1.
// In low power AcqLowPower on core 0 reads retained 3.3 V sensors.
// PowerCoordinator moves the lease only after quiesce and release. A rail epoch change invalidates in-flight 5 V readings.
// AcqNormal installs the GPIO ISR service on core 1.
#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdbool.h>
#include <stdint.h>

#include "app_config.h"
#include "domain/power_mode.h"
#include "domain/sensor_set.h"
#include "domain/types.h"

// Retained 3.3 V supply: the sensors that keep running in low power (§15).
#define ACQ_LOW_POWER_SENSORS                                                              \
  ((SensorMask)((1u << SENSOR_BME280) | (1u << SENSOR_DS18B20) | (1u << SENSOR_LIGHT) | \
                (1u << SENSOR_SGP30)))

bool acquisitionInit(void);  // construct drivers, create both workers; no lease yet

// Lease protocol, called only by PowerCoordinator (§14). Grant refuses (false)
// while another worker still holds the lease: never two owners.
bool acquisitionGrant(PowerWorker worker, uint32_t generation, SensorMask allowed);
bool acquisitionRequestQuiesce(uint32_t generation);
uint32_t acquisitionReleasedGeneration(void);  // 0 = nothing released yet

// True once AcqNormal has begun the buses (and the GPIO ISR service on core 1).
bool acquisitionHalsReady(void);

// Task id of the lease holder for the progress check; TASK_ID_COUNT if none.
TaskId acquisitionActiveTaskId(void);

// Counters for Supervisor (copied under a lock; zero-wait).
typedef struct AcquisitionStats {
  uint32_t frames;
  uint32_t frameLate;      // frame releases more than SCHEDULE_LATE_TOLERANCE_MS late
  uint32_t frameSkipped;
  uint32_t frameJitterMaxMs;
  uint32_t bmeLate;
  uint32_t bmeSkipped;
  uint32_t guardTimeouts;  // steps cancelled by the frame / slot guard
  uint32_t driverFailures; // start/poll results other than OK/PENDING/READY
  uint32_t ruleEvents;     // TRIP + CLEAR submitted to Safety
} AcquisitionStats;

void acquisitionGetStats(AcquisitionStats* out);

// SGP30 baseline status name ("none", "learning", "restored", "valid"),
// refreshed every frame. Zero wait, any task.
const char* acquisitionSgp30BaselineName(void);

// The lease holder's task (AcqNormal if none), e.g. to wake it for a new
// configuration. NULL before acquisitionInit().
TaskHandle_t acquisitionTaskHandle(void);
// For Supervisor's stack check.
TaskHandle_t acquisitionNormalTaskHandle(void);
TaskHandle_t acquisitionLowPowerTaskHandle(void);
