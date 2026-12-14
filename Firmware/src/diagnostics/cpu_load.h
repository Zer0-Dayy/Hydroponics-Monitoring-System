#pragma once
#include <stdbool.h>
#include <stdint.h>

#define CPU_LOAD_CORES 2
#define CPU_LOAD_STALE_MS 2000u

typedef struct CpuLoad {
  uint8_t loadPct;
  uint8_t peakPct;
} CpuLoad;

void cpuLoadInit(void);
// Sample from the Supervisor once per second. Returns false until both cores have a baseline.
bool cpuLoadSample(CpuLoad out[CPU_LOAD_CORES]);
