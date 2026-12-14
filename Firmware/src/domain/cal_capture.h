// Capture uses the last snapshot. Fit inputs are module mV for pH, nominal ppm at 25 °C
// for TDS (requires fresh water temperature), and pin mV for light.
#pragma once
#include <stdint.h>

#include "domain/reading.h"

typedef uint8_t CaptureStatus;
enum {
  CAPTURE_OK = 0,
  CAPTURE_STALE,           // no usable reading newer than maxAgeMs (also FAULT / UNPOWERED)
  CAPTURE_NO_TEMPERATURE,  // TDS only: water temperature missing, old or out of range
  CAPTURE_UNSUPPORTED      // not a calibratable sensor
};

typedef struct CaptureLimits {
  uint32_t maxAgeMs;            // the sensor's reading must be at most this old
  uint32_t temperatureMaxAgeMs; // TDS compensation input
  uint32_t phDividerTopOhm;
  uint32_t phDividerBottomOhm;
} CaptureLimits;

CaptureStatus calCaptureFromSnapshot(SensorId sensor, const Snapshot* snap, MonoMs now, const CaptureLimits* limits,
                                     float* xOut, uint32_t* ageMsOut);
