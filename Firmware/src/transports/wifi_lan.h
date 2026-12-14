// WifiMqtt owns this Arduino station interface. Arduino initializes netif and the event loop.
// WiFi.persistent(false) keeps the station driver's credentials in RAM.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool wifiLanBegin(const char* hostname);  // station mode, RAM storage, no auto-reconnect
void wifiLanConnect(const char* ssid, const char* password);  // non-blocking
void wifiLanDisconnect(void);
bool wifiLanConnected(void);              // associated and has an IPv4 address
bool wifiLanIp(char out[16]);
int32_t wifiLanRssi(void);

// WP9 low power: WIFI_OFF (radio and its RF calibration stopped), and back to
// station mode. Both return false if the driver refused.
bool wifiLanRadioOff(void);
bool wifiLanRadioOn(void);

#ifdef __cplusplus
}
#endif
