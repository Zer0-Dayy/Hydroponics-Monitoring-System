#include "services/StatusLed.h"

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "app_config.h"
#include "board_profile.h"
#include "diagnostics/logger.h"
#include "diagnostics/progress.h"

#define LED_ON_MS 40u
#define LED_OFF_MS 110u
#define LED_ROUND_GAP_MS 500u

// Only the acquisition worker holding the lease stamps progress. The logger is event-driven.
#define LED_BIT(id) ((uint16_t)(1u << (id)))
static const uint16_t kShownTasks = LED_BIT(TASK_ID_SAFETY) | LED_BIT(TASK_ID_POWER_COORDINATOR) |
                                    LED_BIT(TASK_ID_ACQUISITION_NORMAL) | LED_BIT(TASK_ID_ACQUISITION_LOW_POWER) |
                                    LED_BIT(TASK_ID_WIFI_MQTT) | LED_BIT(TASK_ID_BLE_TRANSPORT) |
                                    LED_BIT(TASK_ID_CONFIGURATION) | LED_BIT(TASK_ID_SUPERVISOR);

static StaticTask_t s_tcb;
static StackType_t s_stack[TASK_STACK_STATUS_LED];
static TaskHandle_t s_task = NULL;
static MonoMs s_seen[TASK_ID_COUNT];

static uint8_t countFinishedTasks(void) {
  uint8_t n = 0;
  for (TaskId id = 0; id < TASK_ID_COUNT; ++id) {
    const MonoMs stamp = progressLastMs(id);
    if (stamp == s_seen[id]) continue;
    s_seen[id] = stamp;
    if (kShownTasks & LED_BIT(id)) ++n;
  }
  return n;
}

static void delayMs(uint32_t ms) {
  const TickType_t ticks = pdMS_TO_TICKS(ms);
  vTaskDelay(ticks > 0 ? ticks : 1);
}

static void ledTask(void* arg) {
  (void)arg;
  for (;;) {
    const uint8_t flashes = countFinishedTasks();
    for (uint8_t i = 0; i < flashes; ++i) {
      digitalWrite(BOARD_PIN_STATUS_LED, HIGH);
      delayMs(LED_ON_MS);
      digitalWrite(BOARD_PIN_STATUS_LED, LOW);
      delayMs(LED_OFF_MS);
    }
    delayMs(LED_ROUND_GAP_MS);
  }
}

void* statusLedTaskHandle(void) { return s_task; }

bool statusLedInit(void) {
  if (s_task != NULL) return true;
  digitalWrite(BOARD_PIN_STATUS_LED, LOW);  // level first, then output: no glitch on
  pinMode(BOARD_PIN_STATUS_LED, OUTPUT);
  digitalWrite(BOARD_PIN_STATUS_LED, LOW);
  const TaskSpec* spec = cfgTaskSpec(TASK_ID_STATUS_LED);
  s_task = xTaskCreateStaticPinnedToCore(ledTask, spec->name, sizeof(s_stack), NULL, spec->priority, s_stack, &s_tcb,
                                         spec->core);
  if (s_task == NULL) return false;
  logPrintf(LOG_LEVEL_INFO, "led: status LED on GPIO%d, one flash per working task per round", (int)BOARD_PIN_STATUS_LED);
  return true;
}
