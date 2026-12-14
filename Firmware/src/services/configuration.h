// Sole NVS writer. Boot publishes the applied configuration before acquisition starts.
// The hydro namespace stores cfg_a/cfg_b, wifi, sgp_base and rst_hist. Boot erases legacy lan_tok.
// Requests are checked for expiry and connection generation before flash writes.
// A successful sensor configuration reply confirms that acquisition applied the new revision.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "domain/config_blob.h"
#include "domain/protocol_codec.h"
#include "domain/types.h"

typedef uint8_t ConfigRequestKind;
enum {
  CONFIG_REQ_SET_SENSOR_ENABLED = 0,
  CONFIG_REQ_SET_WIFI,
  CONFIG_REQ_FORGET_WIFI,
  CONFIG_REQ_SET_CALIBRATION,
  CONFIG_REQ_RESET_CALIBRATION,
};

typedef struct ConfigResult {
  uint32_t tag;
  ProtocolError error;              // PROTOCOL_OK on success
  uint16_t cfgRev;                  // sensor / calibration requests: the applied revision
} ConfigResult;

// Called from the Configuration task: copy the result and return at once.
typedef void (*ConfigReplyFn)(const ConfigResult* result, void* ctx);

typedef struct ConfigRequest {
  ConfigRequestKind kind;
  uint32_t tag;            // caller's handle, echoed in the result
  uint32_t session;        // transport session generation at receive time
  uint32_t (*sessionNow)(void);  // current generation; NULL = no session check
  MonoMs expiresMs;        // not processed after this
  ConfigReplyFn reply;
  void* replyCtx;
  SensorId sensor;
  bool enabled;
  char ssid[PROTOCOL_SSID_MAX + 1];
  char password[PROTOCOL_PASSWORD_MAX + 1];
  int32_t calX1, calY1, calX2, calY2;  // SET_CALIBRATION, scaled as in protocol_codec.h
} ConfigRequest;

typedef struct ConfigWifi {
  char ssid[PROTOCOL_SSID_MAX + 1];
  char password[PROTOCOL_PASSWORD_MAX + 1];
} ConfigWifi;

bool configurationInit(void);

// Zero wait. false = queue full (reply "busy") or not initialised.
bool configurationSubmit(const ConfigRequest* request);

// Latest applied configuration (zero wait). Before init or on failure it
// fills the compiled defaults and returns false.
bool configurationPeekApplied(ConfigBlob* out);

// Stored SGP30 baseline from the last boot, for acquisition before init.
bool configurationStoredBaseline(uint16_t* co2eq, uint16_t* tvoc);

// Acquisition offers the current baseline (zero wait); written at most hourly
// and only when it changed.
void configurationOfferBaseline(uint16_t co2eq, uint16_t tvoc);

// Acquisition reports the revision it applied at a frame boundary.
void configurationAckApplied(uint16_t revision);

// Wi-Fi credentials for the Wi-Fi owner (Stage 8.4). changeCount increases on
// every set/forget, so the reader knows when to reconnect.
bool configurationGetWifi(ConfigWifi* out, uint32_t* changeCount);

// For Supervisor. NULL before init.
void* configurationTaskHandle(void);
