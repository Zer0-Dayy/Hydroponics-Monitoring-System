// The GPIO8 ISR invalidates the rail, masks its interrupt and wakes PowerCoordinator.
// AcqNormal installs the ISR service on core 1. Re-arm after the 50 ms mode debounce.
// Only PowerCoordinator restores rail validity and grants acquisition leases.
// Safety stays on core 1 in both modes. CPU frequency and sleep configuration stay fixed.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "domain/power_mode.h"

// Starts the task. On failure the normal worker is granted every sensor and
// the rail is restored, so sensing runs as before WP9.
bool powerCoordinatorInit(void);

PowerMode powerModeCurrent(void);  // zero wait, any task

// For Supervisor. NULL before init.
void* powerCoordinatorTaskHandle(void);
