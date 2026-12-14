// Externally powered 1-Wire probe. Search once and use Match ROM for later operations.
// Reapply 12-bit resolution to the scratchpad without writing EEPROM. Allow 750 ms for conversion.
// A +85 °C power-on register value signals a restart. Faults require reinitialization.
// Blocking budgets: init ~50 ms, start ~7 ms, ready poll ~12 ms.
#pragma once
#include "drivers/sensor_driver.h"
#include "hal/onewire_bus.h"

typedef struct Ds18b20Config {
  OneWireBus* bus;  // already begun on BOARD_PIN_ONE_WIRE
} Ds18b20Config;

typedef struct Ds18b20Driver {
  SensorDriver base;  // must stay first
  Ds18b20Config config_;
  bool initialised_;
  bool busy_;
  bool hasRom_;
  uint8_t rom_[8];
  MonoMs startMs_;
  Reading result_;
} Ds18b20Driver;

void ds18b20DriverConstruct(Ds18b20Driver* self, const Ds18b20Config* config);

// ROM code selected by the last successful init(). false before that.
bool ds18b20DriverGetRom(const Ds18b20Driver* self, uint8_t rom[8]);
