// BLE v2 prioritizes results and alarms over State and Telemetry.
// Expiry and session generation keep queued commands and replies within their original connection.
// Clients that fail to subscribe within 20 seconds are disconnected.
#pragma once
#include <stdbool.h>
#include <stdint.h>

bool bleTransportInit(void);

typedef struct BleTransportStats {
  uint32_t framesSent;
  uint32_t telemetryDropped;   // superseded: link congested
  uint32_t resultsDropped;     // link closed or buffers stayed full
  uint32_t commands;
  uint32_t commandErrors;      // malformed frames / fields
  uint32_t busy;               // replies "busy" (queues full)
  uint32_t rxOverflow;         // command bytes lost before parsing
  uint32_t maxSendMs;          // longest frame send (all chunks)
} BleTransportStats;

void bleTransportGetStats(BleTransportStats* out);

// For Supervisor. NULL before init or without FW_ENABLE_BLE.
void* bleTransportTaskHandle(void);
