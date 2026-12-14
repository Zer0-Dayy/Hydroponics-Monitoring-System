// Switched 5 V sonar. Trigger at 3.3 V and divide ECHO before GPIO18.
// Start takes ~12 µs. Poll reads captured edges with no busy wait. Raw values are echo µs.
// A 30 ms timeout covers the 4 m round trip. ECHO held high at start requires reinitialization.
// Before removing power, set TRIG low and ECHO to an input without pulls.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/pulse_capture.h"

typedef struct Hcsr04Config {
  PulseCapture* capture;  // already begun on BOARD_PIN_HCSR04_TRIG / _ECHO
  uint32_t timeoutMs;     // CFG_HCSR04_TIMEOUT_MS
} Hcsr04Config;

typedef struct Hcsr04Driver {
  SensorDriver base;  // must stay first
  Hcsr04Config config_;
  bool initialised_;
  bool busy_;
  MonoMs startMs_;
  Reading result_;
} Hcsr04Driver;

void hcsr04DriverConstruct(Hcsr04Driver* self, const Hcsr04Config* config);
