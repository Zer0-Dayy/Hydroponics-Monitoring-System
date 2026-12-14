// Safety alone writes the relay. gpioApplySafeDefaults() sets its inactive level before Safety starts.
#pragma once
#include <stdbool.h>

// on = coil energised. Polarity from BOARD_RELAY1_ACTIVE_LOW.
void relayWrite(bool on);
bool relayIsOn(void);
