#include "diagnostics/cpu_load.h"

#include <esp_attr.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

_Static_assert(portNUM_PROCESSORS == CPU_LOAD_CORES, "CPU diagnostics require two cores");

#define MIN_SAMPLE_US INT64_C(500000)
#define MAX_SAMPLE_US (CPU_LOAD_STALE_MS * INT64_C(1000))
#define PEAK_WINDOW_MS 60000u
#define PEAK_SAMPLES (PEAK_WINDOW_MS / (MIN_SAMPLE_US / 1000))

typedef struct CoreIdleTime {
  int64_t sinceUs;
  int64_t totalUs;
  bool idle;
} CoreIdleTime;

typedef struct CpuSample {
  uint32_t timeMs;
  uint8_t load[CPU_LOAD_CORES];
} CpuSample;

static portMUX_TYPE s_lock = portMUX_INITIALIZER_UNLOCKED;
static TaskHandle_t s_idleTasks[CPU_LOAD_CORES];
static CoreIdleTime s_cores[CPU_LOAD_CORES];
static int64_t s_lastUs;
static int64_t s_lastIdleUs[CPU_LOAD_CORES];
static CpuSample s_history[PEAK_SAMPLES];
static unsigned s_historyNext;
static unsigned s_historyCount;

void __real_vTaskSwitchContext(void);

// The prebuilt scheduler calls this through --wrap, including from IRAM interrupt paths.
void IRAM_ATTR __wrap_vTaskSwitchContext(void) {
  __real_vTaskSwitchContext();

  const unsigned core = xPortGetCoreID();
  const TaskHandle_t idle = __atomic_load_n(&s_idleTasks[core], __ATOMIC_ACQUIRE);
  if (!idle) return;

  CoreIdleTime* time = &s_cores[core];
  const bool isIdle = xTaskGetCurrentTaskHandleForCPU(core) == idle;
  if (time->sinceUs && time->idle == isIdle) return;

  portENTER_CRITICAL(&s_lock);
  const int64_t now = esp_timer_get_time();
  if (time->idle) time->totalUs += now - time->sinceUs;
  time->sinceUs = now;
  time->idle = isIdle;
  portEXIT_CRITICAL(&s_lock);
}

void cpuLoadInit(void) {
  for (unsigned core = 0; core < CPU_LOAD_CORES; ++core) {
    __atomic_store_n(&s_idleTasks[core], xTaskGetIdleTaskHandleForCPU(core), __ATOMIC_RELEASE);
  }
}

static uint8_t loadPercent(int64_t idleUs, int64_t elapsedUs) {
  const int64_t busyUs = elapsedUs - idleUs;
  return (uint8_t)((busyUs * 100 + elapsedUs / 2) / elapsedUs);
}

bool cpuLoadSample(CpuLoad out[CPU_LOAD_CORES]) {
  int64_t idleUs[CPU_LOAD_CORES];
  portENTER_CRITICAL(&s_lock);
  const int64_t now = esp_timer_get_time();
  for (unsigned core = 0; core < CPU_LOAD_CORES; ++core) {
    const CoreIdleTime* time = &s_cores[core];
    if (!time->sinceUs) {
      portEXIT_CRITICAL(&s_lock);
      return false;
    }
    idleUs[core] = time->totalUs + (time->idle ? now - time->sinceUs : 0);
  }
  portEXIT_CRITICAL(&s_lock);

  const int64_t elapsed = now - s_lastUs;
  if (s_lastUs && elapsed >= 0 && elapsed < MIN_SAMPLE_US) return false;
  const bool valid = s_lastUs && elapsed >= MIN_SAMPLE_US && elapsed <= MAX_SAMPLE_US;

  CpuSample* sample = &s_history[s_historyNext];
  for (unsigned core = 0; core < CPU_LOAD_CORES; ++core) {
    if (valid) sample->load[core] = loadPercent(idleUs[core] - s_lastIdleUs[core], elapsed);
    s_lastIdleUs[core] = idleUs[core];
  }
  s_lastUs = now;
  if (!valid) {
    if (elapsed < 0 || elapsed >= PEAK_WINDOW_MS * INT64_C(1000)) {
      s_historyCount = 0;
      s_historyNext = 0;
    }
    return false;
  }

  sample->timeMs = (uint32_t)(now / 1000);
  s_historyNext = (s_historyNext + 1) % PEAK_SAMPLES;
  if (s_historyCount < PEAK_SAMPLES) ++s_historyCount;
  for (unsigned core = 0; core < CPU_LOAD_CORES; ++core) {
    const uint8_t latest = sample->load[core];
    uint8_t peak = latest;
    for (unsigned i = 0; i < s_historyCount; ++i) {
      const CpuSample* past = &s_history[i];
      if (sample->timeMs - past->timeMs < PEAK_WINDOW_MS && past->load[core] > peak) {
        peak = past->load[core];
      }
    }
    out[core] = (CpuLoad){.loadPct = latest, .peakPct = peak};
  }
  return true;
}
