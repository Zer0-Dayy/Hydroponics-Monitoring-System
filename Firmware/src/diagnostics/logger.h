// Nonblocking serial queue after logInit(). Records exceeding LOG_TEXT_LEN are truncated.
// Before initialization or in bring-up builds, logPrintf() writes directly. Task context only.
#pragma once
#include <stdint.h>

#define LOG_TEXT_LEN 128

typedef unsigned char LogLevel;
enum { LOG_LEVEL_ERROR = 0, LOG_LEVEL_WARN, LOG_LEVEL_INFO, LOG_LEVEL_DEBUG };

void logInit(void);  // creates the queue and the SerialLogger task
void logPrintf(LogLevel level, const char* fmt, ...)
    __attribute__((format(printf, 2, 3)));
uint32_t logDroppedCount(void);  // records lost to a full queue since boot
uint32_t logQueueDepth(void);    // records waiting to be printed (0 before logInit)
void* logTaskHandle(void);       // SerialLogger TaskHandle_t, NULL before logInit()
