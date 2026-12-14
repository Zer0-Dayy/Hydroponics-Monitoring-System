// Owns Wi-Fi station provisioning and retry backoff. The desktop app uses BLE.
// PowerCoordinator waits for wifiMqttRadioOff() before completing a low-power transition.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "domain/protocol_codec.h"  // PROTOCOL_SSID_MAX

typedef uint8_t WifiState;
enum { WIFI_STATE_UNCONFIGURED = 0, WIFI_STATE_CONNECTING, WIFI_STATE_CONNECTED, WIFI_STATE_FAILED };

typedef struct WifiStatus {
  WifiState state;
  char ssid[PROTOCOL_SSID_MAX + 1];
  char ip[16];             // dotted IPv4 when connected, else ""
  int32_t rssi;            // dBm when connected
} WifiStatus;

bool wifiMqttInit(void);          // starts the task; never waits for an access point
void wifiMqttRequestStop(void);   // WP9 power transition: drop Wi-Fi, radio off, preempt retry waits
void wifiMqttRequestStart(void);
bool wifiMqttRadioOff(void);      // true once a stop request has the radio in WIFI_OFF

void wifiMqttGetStatus(WifiStatus* out);  // zero wait, any task
const char* wifiStateName(WifiState s);   // contract spelling

typedef struct WifiMqttStats {
  uint32_t connects;          // station connections established
  uint32_t connectFailures;   // attempts that timed out or were refused
  uint32_t lastBackoffMs;
} WifiMqttStats;

void wifiMqttGetStats(WifiMqttStats* out);

// For Supervisor. NULL before init or without FW_ENABLE_WIFI.
void* wifiMqttTaskHandle(void);
