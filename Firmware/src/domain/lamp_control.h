// Preserves dwell across startup. Set the off threshold above the night reading with the lamp on.
// Saturated light counts as bright. Safety handles stale readings and overrides dwell when turning off.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "domain/reading.h"
#include "domain/types.h"

typedef struct LampControlConfig {
  float onBelowMv;     // must be < offAboveMv
  float offAboveMv;
  uint32_t minOnMs;
  uint32_t minOffMs;
  uint8_t faultsToOff;  // >= 1
} LampControlConfig;

typedef struct LampControl {
  LampControlConfig config;
  bool on;
  bool waiting;  // the level asks for a change the dwell is still holding back
  MonoMs lastChangeMs;
  uint8_t faults;  // unusable readings in a row
} LampControl;

// Starts OFF, as if it had just switched OFF at nowMs.
void lampControlInit(LampControl* self, const LampControlConfig* config, MonoMs nowMs);

// Feed one light reading; returns the lamp state to drive.
bool lampControlUpdate(LampControl* self, const Reading* light, MonoMs nowMs);

// Switch OFF now, ignoring the dwell (stale light data, interlock: §12). The
// OFF dwell starts here, so the lamp cannot come straight back on.
void lampControlForceOff(LampControl* self, MonoMs nowMs);

// Time in the current state.
static inline uint32_t lampControlHeldMs(const LampControl* self, MonoMs nowMs) {
  return (uint32_t)(nowMs - self->lastChangeMs);
}
