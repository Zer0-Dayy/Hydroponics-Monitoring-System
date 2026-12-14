// Match the C++ setup() and loop() symbols used by the Arduino core.
#pragma once

void setup(void) __asm__("_Z5setupv");
void loop(void) __asm__("_Z4loopv");
