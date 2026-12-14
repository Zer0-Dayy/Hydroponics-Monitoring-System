// 4502C PO uses a 10 kΩ / 15 kΩ divider. The fit takes recovered module mV.
// The provisional fit is available for calibration. A clipped ADC sample is a fault.
// Each call takes at most one conversion. Missed polls delay the window so taps stay spaced.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/adc_channel.h"
#include "domain/calibration.h"

#define PH_SAMPLES 10
#define PH_TRIM 2
#define PH_SAMPLE_SPACING_MS 30
// Provisional: below this at the pin the module is treated as unpowered.
// pH 14 is ~1.3 V at PO (~0.8 V at the pin), so 100 mV is far from real data.
#define PH_NO_SIGNAL_PIN_MV 100

typedef struct PhConfig {
  AdcChannel* adc;             // already begun on BOARD_PIN_PH_ADC
  uint32_t dividerTopOhm;      // BOARD_PH_DIVIDER_TOP_OHM
  uint32_t dividerBottomOhm;   // BOARD_PH_DIVIDER_BOTTOM_OHM
  LinearCalibration calibration;  // x = module mV, y = pH
  bool calibrationProvisional;    // true: fit not checked against buffers
} PhConfig;

typedef struct PhDriver {
  SensorDriver base;  // must stay first
  PhConfig config_;
  bool initialised_;
  bool busy_;
  bool saturated_;
  uint8_t count_;
  uint32_t samples_[PH_SAMPLES];  // pin mV
  MonoMs startMs_;
  MonoMs lastSampleMs_;  // next tap is due PH_SAMPLE_SPACING_MS after this
  Reading result_;
} PhDriver;

void phDriverConstruct(PhDriver* self, const PhConfig* config);

// New fit from the applied configuration (on-device calibration, WP8).
// Called by the acquisition owner between windows; applies from the next one.
void phDriverSetCalibration(PhDriver* self, const LinearCalibration* calibration, bool provisional);
