// J17 UART0 loop test at 115200 8N1. Commands and replies are line-delimited.
#include <Arduino.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "driver/uart.h"
#include "hal/arduino_entry.h"

#define CALC_UART UART_NUM_0
#define CALC_PERIOD_MS 1000u
#define CALC_LINE_MAX 32

static bool s_paused = false;

static void calcWrite(const char *text) { uart_write_bytes(CALC_UART, text, strlen(text)); }

// uint64 -> decimal without relying on printf's %llu support.
static const char *u64ToString(uint64_t value, char *buffer, size_t size) {
  char *cursor = buffer + size - 1;
  *cursor = '\0';
  do {
    *--cursor = (char)('0' + (value % 10u));
    value /= 10u;
  } while (value != 0u && cursor > buffer);
  return cursor;
}

static bool isPrime(uint32_t n) {
  if (n < 2u) return false;
  if (n % 2u == 0u) return n == 2u;
  for (uint32_t d = 3u; d <= n / d; d += 2u) {
    if (n % d == 0u) return false;
  }
  return true;
}

// F(0)=0, F(1)=1; F(93) is the last one that fits in uint64.
static bool fibonacci(uint32_t n, uint64_t *out) {
  if (n > 93u) return false;
  uint64_t a = 0u, b = 1u;
  for (uint32_t i = 0u; i < n; ++i) {
    uint64_t next = a + b;
    a = b;
    b = next;
  }
  *out = a;
  return true;
}

// Steps for n to reach 1 (n=0 -> 0 by convention). 64-bit to avoid overflow.
static uint32_t collatzSteps(uint32_t n) {
  if (n == 0u) return 0u;
  uint64_t x = n;
  uint32_t steps = 0u;
  while (x != 1u) {
    x = (x & 1u) ? 3u * x + 1u : x / 2u;
    ++steps;
  }
  return steps;
}

static void sendResult(const char *tag, uint32_t n, bool withTime) {
  char sq[24], tri[24], fib[24], line[160];
  uint64_t fibValue = 0u;
  bool fibOk = fibonacci(n, &fibValue);
  int len = snprintf(line, sizeof line, "%s n=%lu sq=%s tri=%s fib=%s prime=%d collatz=%lu", tag,
                     (unsigned long)n, u64ToString((uint64_t)n * n, sq, sizeof sq),
                     u64ToString((uint64_t)n * ((uint64_t)n + 1u) / 2u, tri, sizeof tri),
                     fibOk ? u64ToString(fibValue, fib, sizeof fib) : "ovf", isPrime(n) ? 1 : 0,
                     (unsigned long)collatzSteps(n));
  if (withTime && len > 0 && (size_t)len < sizeof line) {
    snprintf(line + len, sizeof line - (size_t)len, " t=%lu", (unsigned long)millis());
  }
  calcWrite(line);
  calcWrite("\r\n");
}

static void handleLine(const char *line) {
  if (line[0] == '\0') return;
  if (strcmp(line, "p") == 0) {
    s_paused = !s_paused;
    calcWrite(s_paused ? "OK paused\r\n" : "OK running\r\n");
    return;
  }
  uint64_t value = 0u;
  for (const char *c = line; *c != '\0'; ++c) {
    if (*c < '0' || *c > '9') {
      calcWrite("ERR not a number\r\n");
      return;
    }
    value = value * 10u + (uint64_t)(*c - '0');
    if (value > UINT32_MAX) {
      calcWrite("ERR above 4294967295\r\n");
      return;
    }
  }
  sendResult("ANS", (uint32_t)value, false);
}

void setup(void) {
  uart_config_t config = {
      .baud_rate = 115200,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_APB,
  };
  uart_driver_install(CALC_UART, 512, 0, 0, NULL, 0);
  uart_param_config(CALC_UART, &config);
  delay(100);
  calcWrite("\r\n=== bring-up: uart_calc (115200 8N1) ===\r\n");
  calcWrite("send a number + Enter for ANS, 'p' to pause the CALC stream\r\n");
}

void loop(void) {
  static uint32_t counter = 0u;
  static uint32_t lastSend = 0u;
  static char line[CALC_LINE_MAX + 1];
  static size_t used = 0u;
  static bool overflow = false;

  uint8_t byte;
  while (uart_read_bytes(CALC_UART, &byte, 1, pdMS_TO_TICKS(10)) == 1) {
    if (byte == '\r') continue;
    if (byte == '\n') {
      line[used] = '\0';
      if (overflow) {
        calcWrite("ERR line too long\r\n");
      } else {
        handleLine(line);
      }
      used = 0u;
      overflow = false;
    } else if (used < CALC_LINE_MAX) {
      line[used++] = (char)byte;
    } else {
      overflow = true;
    }
  }

  uint32_t now = millis();
  if (!s_paused && now - lastSend >= CALC_PERIOD_MS) {
    lastSend = now;
    sendResult("CALC", ++counter, true);
  }
}
