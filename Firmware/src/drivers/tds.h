// DFRobot SEN0244. The filtered pin mV feeds the datasheet curve and optional K-factor.
// Temperature compensation requires a fresh DS18B20 reading within 0–55 °C.
// A 0 V reading does not establish rail state. Acquisition handles rail validity.
// Each call takes at most one ADC conversion. The filter window spans at least 560 ms.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/adc_channel.h"
#include "domain/calibration.h"

#define TDS_SAMPLES 15
#define TDS_TRIM 5
#define TDS_SAMPLE_SPACING_MS 40

typedef struct TdsConfig {
  AdcChannel* adc;                // already begun on BOARD_PIN_TDS_ADC
  LinearCalibration calibration;  // K-factor: x = nominal ppm, y = ppm
} TdsConfig;

typedef struct TdsDriver {
  SensorDriver base;  // must stay first
  TdsConfig config_;
  bool initialised_;
  bool busy_;
  bool saturated_;
  uint8_t count_;
  uint32_t samples_[TDS_SAMPLES];  // pin mV
  MonoMs startMs_;
  MonoMs lastSampleMs_;  // next tap is due TDS_SAMPLE_SPACING_MS after this
  Reading waterTemperature_;
  Reading result_;
} TdsDriver;

void tdsDriverConstruct(TdsDriver* self, const TdsConfig* config);

// Compensation input from the latest DS18B20 reading (copied, not shared).
// Checked for health and age when the window finishes; no ADC access here.
void tdsDriverSetWaterTemperature(TdsDriver* self, const Reading* waterTemperature);

// New K-factor from the applied configuration (on-device calibration, WP8).
// Called by the acquisition owner between windows; applies from the next one.
void tdsDriverSetCalibration(TdsDriver* self, const LinearCalibration* calibration);
