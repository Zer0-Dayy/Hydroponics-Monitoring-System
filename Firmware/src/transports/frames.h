// Caller-owned scratch. Encode the JSON payload from nonblocking snapshot peeks.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "domain/config_blob.h"
#include "domain/event_journal.h"
#include "domain/reading.h"
#include "services/configuration.h"
#include "transports/wifi_mqtt.h"

#define TRANSPORT_NODE_NAME "Hydro-ESP1"

typedef struct TransportScratch {
  Snapshot snap;
  ConfigBlob cfg;
  char ssid[PROTOCOL_SSID_MAX + 1];
  char ip[16];
  MqttStatus mqtt;
} TransportScratch;

// Random per boot, drawn on first use (after the radio starts: true RNG).
uint32_t transportBootId(void);

// link: "ble" (the LAN link was removed after Stage 8.4).
// Compact State omits broker and network details to fit an ATT read.
size_t transportEncodeState(TransportScratch* s, const char* link, bool compact, char* buf, size_t cap);

// 0 if no snapshot has been published yet.
size_t transportEncodeTelemetry(TransportScratch* s, char* buf, size_t cap);

size_t transportEncodeEvent(const JournalEvent* e, bool gap, char* buf, size_t cap);
