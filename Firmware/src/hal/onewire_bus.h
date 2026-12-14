// Standard-speed open-drain 1-Wire with a 4.7 kΩ external pull-up. External power only.
// Interrupts stay masked for at most ~70 µs per slot. Reset takes ~1 ms, a byte ~0.6 ms and search ~15 ms.
// Keep these slots off the core receiving a pending sonar echo to avoid timestamp error.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Treat the members as private to onewire_bus.c. Initialise with ONE_WIRE_BUS_INIT.
typedef struct OneWireBus {
  int8_t pin_;
} OneWireBus;

#define ONE_WIRE_BUS_INIT {-1}

// false if the pin is not a usable GPIO; the bus then stays unusable.
bool oneWireBusBegin(OneWireBus* bus, int8_t pin);
// true = presence pulse detected. false also if the bus does not idle high
// (shorted to GND or missing pull-up).
bool oneWireBusReset(OneWireBus* bus);
void oneWireBusWriteByte(OneWireBus* bus, uint8_t value);
uint8_t oneWireBusReadByte(OneWireBus* bus);
// Search ROM [F0h] for the first device (lowest branch at each discrepancy).
// Does its own reset. true if a code with a valid CRC was read into rom.
bool oneWireBusSearchFirst(OneWireBus* bus, uint8_t rom[8]);
// Match ROM [55h] + code. Call right after a successful reset.
void oneWireBusSelect(OneWireBus* bus, const uint8_t rom[8]);
uint8_t oneWireBusCrc8(const uint8_t* data, size_t len);
