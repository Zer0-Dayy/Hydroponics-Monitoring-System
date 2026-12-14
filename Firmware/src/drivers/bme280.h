// Bosch BST-BME280-DS001. Forced mode with 1× oversampling and integer compensation.
// I2C budget: init ~13 ms + 16 transactions, start 1 transaction, ready poll at most 2.
// Faults clear initialization. A reset ctrl_hum register detects a module power cycle.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/i2c_bus.h"

typedef struct Bme280Config {
  I2cBus* bus;
  uint8_t address;  // BOARD_BME280_I2C_ADDRESS
} Bme280Config;

#define BME280_METRICS 3  // results_ index: 0 T, 1 H, 2 P

typedef struct Bme280Calib {
  uint16_t t1;
  int16_t t2, t3;
  uint16_t p1;
  int16_t p2, p3, p4, p5, p6, p7, p8, p9;
  uint8_t h1, h3;
  int16_t h2, h4, h5;
  int8_t h6;
} Bme280Calib;

typedef struct Bme280Driver {
  SensorDriver base;  // must stay first
  Bme280Config config_;
  Bme280Calib calib_;
  int32_t tFine_;
  MonoMs startMs_;
  bool initialised_;
  bool busy_;
  Reading results_[BME280_METRICS];
} Bme280Driver;

void bme280DriverConstruct(Bme280Driver* self, const Bme280Config* config);
