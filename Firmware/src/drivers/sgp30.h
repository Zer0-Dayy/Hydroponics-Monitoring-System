// Sensirion SGP30 v1.0, shared I2C at 0x58. CO2eq is estimated from VOCs.
// One sample per second. Read once after the conversion delay because the sensor NACKs while busy.
// After three consecutive missed or faulted samples, reinitialize and restore the RAM baseline.
// Without a stored baseline, allow 12 hours for learning. Configuration owns persistent storage.
// I2C budget: init ~30 ms + 4 transactions, start 1, poll up to 3 during baseline capture.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/i2c_bus.h"

typedef struct Sgp30Config {
  I2cBus* bus;
  uint8_t address;  // BOARD_SGP30_I2C_ADDRESS
} Sgp30Config;

#define SGP30_METRICS 2  // results_ index: 0 TVOC, 1 CO2eq

// Baseline compensation state, reported separately from the readings (§10).
typedef uint8_t Sgp30BaselineStatus;
enum {
  SGP30_BASELINE_NONE = 0,  // not initialised yet
  SGP30_BASELINE_LEARNING,  // no baseline restored; learning for 12 h
  SGP30_BASELINE_RESTORED,  // stored baseline applied after iaq_init
  SGP30_BASELINE_VALID      // learned for 12 h without a restart
};

typedef struct Sgp30Driver {
  SensorDriver base;  // must stay first
  Sgp30Config config_;
  bool initialised_;
  uint8_t step_;             // measurement step (sgp30.c)
  uint8_t consecutiveGaps_;
  uint16_t featureSet_;
  MonoMs startMs_;
  MonoMs initMs_;
  MonoMs lastStartMs_;
  MonoMs baselineReadyMs_;   // when the baseline answer can be read
  MonoMs baselineFetchDueMs_;
  Sgp30BaselineStatus baselineStatus_;
  MonoMs learningStartMs_;
  bool hasBaseline_;         // baselineCo2eq_/baselineTvoc_ hold a usable baseline
  uint16_t baselineCo2eq_;
  uint16_t baselineTvoc_;
  bool hasPendingBaseline_;  // set by sgp30DriverSetBaseline(), applied at init
  uint16_t pendingCo2eq_;
  uint16_t pendingTvoc_;
  bool humidityEnabled_;     // sgp30DriverSetHumidity() has been called
  bool humidityValid_;       // its last input was fresh
  bool humidityDirty_;       // humidity8p8_ not yet written to the chip
  uint16_t humidity8p8_;     // g/m3 in 8.8 fixed point, 0 = compensation off
  MonoMs humidityInputMs_;   // intervalEndMs of the older of the two inputs
  Reading results_[SGP30_METRICS];
} Sgp30Driver;

void sgp30DriverConstruct(Sgp30Driver* self, const Sgp30Config* config);

// Humidity compensation input from the latest BME280 temperature and humidity
// readings (copied, not shared). Both must be OK and fresh at `now`
// (CFG_STALE_BME280_MS); otherwise compensation is switched off on the chip
// (written as 0) and the readings report DependencyInvalid. The same happens
// if the caller stops calling this and the last input ages past that limit.
// Written after the next measurement (changes under ~0.03 g/m3 are ignored);
// no bus access here.
void sgp30DriverSetHumidity(Sgp30Driver* self, const Reading* airTemperature,
                            const Reading* airHumidity, MonoMs now);

// Stored baseline (from NVS) to restore at the next init(). Values in the
// order get_iaq_baseline returns them.
void sgp30DriverSetBaseline(Sgp30Driver* self, uint16_t co2eq, uint16_t tvoc);

// Latest baseline worth storing. false while LEARNING (Sensirion: do not
// store a baseline before 12 h unless one was restored).
bool sgp30DriverGetBaseline(const Sgp30Driver* self, uint16_t* co2eq, uint16_t* tvoc);

Sgp30BaselineStatus sgp30DriverBaselineStatus(const Sgp30Driver* self);
const char* sgp30BaselineStatusName(Sgp30BaselineStatus s);

// Feature set word read in init() (0 until then), e.g. 0x0022.
uint16_t sgp30DriverFeatureSet(const Sgp30Driver* self);
