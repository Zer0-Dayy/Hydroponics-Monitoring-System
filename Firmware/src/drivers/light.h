// The raw reading and lamp thresholds remain in pin mV after a lux calibration.
// The 11 ms spacing spreads conversions across mains flicker. Each call takes at most one conversion.
// An unplugged output may hold its previous voltage while the input capacitor leaks.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/adc_channel.h"
#include "domain/calibration.h"

#define LIGHT_SAMPLES 10
#define LIGHT_TRIM 2
#define LIGHT_SAMPLE_SPACING_MS 11

typedef struct LightConfig {
  AdcChannel* adc;                // already begun on BOARD_PIN_LIGHT_ADC
  LinearCalibration calibration;  // x = pin mV, y = lux; invalid = publish mV
} LightConfig;

typedef struct LightDriver {
  SensorDriver base;  // must stay first
  LightConfig config_;
  bool initialised_;
  bool busy_;
  bool saturated_;
  uint8_t count_;
  uint32_t samples_[LIGHT_SAMPLES];  // pin mV
  MonoMs startMs_;
  MonoMs lastSampleMs_;  // next tap is due LIGHT_SAMPLE_SPACING_MS after this
  Reading result_;
} LightDriver;

void lightDriverConstruct(LightDriver* self, const LightConfig* config);

// New lux fit from the applied configuration (on-device calibration, WP8).
// Called by the acquisition owner between windows; applies from the next one.
void lightDriverSetCalibration(LightDriver* self, const LinearCalibration* calibration);
