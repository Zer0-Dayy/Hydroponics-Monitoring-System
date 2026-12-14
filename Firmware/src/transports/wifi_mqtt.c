#include "transports/wifi_mqtt.h"

#include <freertos/FreeRTOS.h>
#include <string.h>

static portMUX_TYPE s_statusMux = portMUX_INITIALIZER_UNLOCKED;
static WifiStatus s_status;  // all zero = unconfigured
static MqttStatus s_mqttStatus;

const char* wifiStateName(WifiState s) {
  switch (s) {
    case WIFI_STATE_CONNECTING: return "connecting";
    case WIFI_STATE_CONNECTED: return "connected";
    case WIFI_STATE_FAILED: return "failed";
    default: return "unconfigured";
  }
}

void wifiMqttGetStatus(WifiStatus* out) {
  portENTER_CRITICAL(&s_statusMux);
  *out = s_status;
  portEXIT_CRITICAL(&s_statusMux);
}

const char* mqttStateName(MqttState s) {
  switch (s) {
    case MQTT_STATE_WAITING_WIFI: return "waiting_wifi";
    case MQTT_STATE_CONNECTING: return "connecting";
    case MQTT_STATE_CONNECTED: return "connected";
    case MQTT_STATE_FAILED: return "failed";
    default: return "off";
  }
}

void wifiMqttGetMqttStatus(MqttStatus* out) {
  portENTER_CRITICAL(&s_statusMux);
  *out = s_mqttStatus;
  portEXIT_CRITICAL(&s_statusMux);
}

#ifndef FW_ENABLE_WIFI

bool wifiMqttInit(void) { return false; }
void wifiMqttRequestStop(void) {}
void wifiMqttRequestStart(void) {}
bool wifiMqttRadioOff(void) { return true; }  // no Wi-Fi in this build: nothing to switch off
void wifiMqttGetStats(WifiMqttStats* out) { memset(out, 0, sizeof(*out)); }
void* wifiMqttTaskHandle(void) { return NULL; }

#else

#include <esp_system.h>
#include <esp_task_wdt.h>
#include <freertos/task.h>
#include <mqtt_client.h>
#include <stdio.h>

#include "app_config.h"
#include "diagnostics/logger.h"
#include "diagnostics/progress.h"
#include "domain/backoff.h"
#include "domain/sensor_set.h"
#include "hal/clock.h"
#include "services/configuration.h"
#include "services/rail_state.h"
#include "services/snapshot_store.h"
#include "transports/wifi_lan.h"

#define WIFI_HOSTNAME "hydro-esp1"
#define WIFI_WAKE_MS TASK_WAKE_MS_WIFI_MQTT
#define WIFI_ATTEMPT_TIMEOUT_MS 15000u  // one association + DHCP attempt
#define WIFI_JITTER_PCT 20u
#define WIFI_STATUS_REFRESH_MS 2000u    // RSSI / IP copy for State
#define WIFI_STATS_LOG_MS 60000u

typedef uint8_t Phase;
enum { PHASE_IDLE = 0, PHASE_ATTEMPT, PHASE_WAIT, PHASE_CONNECTED };

static StaticTask_t s_tcb;
static StackType_t s_stack[TASK_STACK_WIFI_MQTT];
static TaskHandle_t s_task = NULL;

static volatile bool s_stopRequested;
static volatile bool s_radioOff;  // WP9 acknowledgement: the radio is in WIFI_OFF
static portMUX_TYPE s_statsMux = portMUX_INITIALIZER_UNLOCKED;
static WifiMqttStats s_stats;
#define STATS_ADD(field, n)          \
  do {                               \
    portENTER_CRITICAL(&s_statsMux); \
    s_stats.field += (n);            \
    portEXIT_CRITICAL(&s_statsMux);  \
  } while (0)

// Task-private (static: not on the 6 KB stack).
static ConfigWifi s_creds;
static uint32_t s_credsChanges = UINT32_MAX;
static Backoff s_backoff;
static Phase s_phase;
static MonoMs s_deadlineMs;

static void setStatus(WifiState state) {
  WifiStatus st;
  memset(&st, 0, sizeof(st));
  st.state = state;
  memcpy(st.ssid, s_creds.ssid, sizeof(st.ssid));
  if (state == WIFI_STATE_CONNECTED) {
    wifiLanIp(st.ip);
    st.rssi = wifiLanRssi();
  }
  portENTER_CRITICAL(&s_statusMux);
  s_status = st;
  portEXIT_CRITICAL(&s_statusMux);
}

static WifiState currentState(void) {
  portENTER_CRITICAL(&s_statusMux);
  const WifiState state = s_status.state;
  portEXIT_CRITICAL(&s_statusMux);
  return state;
}

// esp-mqtt handles network I/O in its own task.
static ConfigMqtt s_broker;
static uint32_t s_brokerChanges = UINT32_MAX;
static char s_device[PROTOCOL_MQTT_DEVICE_MAX + 1];
static char s_base[MQTT_TOPIC_BASE_MAX + 1];
static char s_statusTopic[MQTT_TOPIC_BASE_MAX + 8];
static esp_mqtt_client_handle_t s_client;
static volatile bool s_brokerUp;     // written by the esp-mqtt task
static volatile bool s_brokerError;
static bool s_wasUp, s_errorLogged;
static uint32_t s_sent;
static MonoMs s_nextPublish;
static Snapshot s_snap;
static ConfigBlob s_cfg;
static char s_topic[MQTT_TOPIC_BASE_MAX + 24];
static char s_payload[64];

static void onMqttEvent(void* arg, esp_event_base_t base, int32_t id, void* data) {
  (void)arg;
  (void)base;
  (void)data;
  switch (id) {
    case MQTT_EVENT_CONNECTED:
      s_brokerError = false;
      s_brokerUp = true;
      break;
    case MQTT_EVENT_DISCONNECTED: s_brokerUp = false; break;
    case MQTT_EVENT_ERROR:
      s_brokerError = true;
      STATS_ADD(mqttErrors, 1);
      break;
    default: break;
  }
  if (s_task != NULL) xTaskNotifyGive(s_task);
}

// DNS can outlast the task watchdog during shutdown. The Supervisor still checks progress.
static void mqttStopClient(void) {
  if (s_client == NULL) return;
  esp_task_wdt_delete(NULL);
  if (s_brokerUp) {
    esp_mqtt_client_publish(s_client, s_statusTopic, "offline", 7, 1, 1);
  }
  esp_mqtt_client_stop(s_client);
  esp_mqtt_client_destroy(s_client);
  esp_task_wdt_add(NULL);
  s_client = NULL;
  s_brokerUp = false;
  s_brokerError = false;
  if (s_wasUp) logPrintf(LOG_LEVEL_INFO, "mqtt: stopped");
  s_wasUp = false;
}

static void mqttStartClient(void) {
  esp_mqtt_client_config_t c;
  memset(&c, 0, sizeof(c));
  c.host = s_broker.host;
  c.port = s_broker.port;
  c.transport = MQTT_TRANSPORT_OVER_TCP;
  c.client_id = s_device;
  c.lwt_topic = s_statusTopic;
  c.lwt_msg = "offline";
  c.lwt_qos = 1;
  c.lwt_retain = 1;
  c.keepalive = 30;
  c.reconnect_timeout_ms = (int)CFG_MQTT_RECONNECT_MS;
  c.network_timeout_ms = (int)CFG_MQTT_NETWORK_TIMEOUT_MS;
  c.buffer_size = 512;
  c.task_prio = CFG_MQTT_TASK_PRIORITY;
  c.task_stack = (int)CFG_MQTT_TASK_STACK_BYTES;
  s_client = esp_mqtt_client_init(&c);
  if (s_client == NULL) {
    logPrintf(LOG_LEVEL_ERROR, "mqtt: client init failed");
    return;
  }
  esp_mqtt_client_register_event(s_client, (esp_mqtt_event_id_t)ESP_EVENT_ANY_ID, onMqttEvent, NULL);
  if (esp_mqtt_client_start(s_client) != ESP_OK) {
    logPrintf(LOG_LEVEL_ERROR, "mqtt: client start failed");
    esp_mqtt_client_destroy(s_client);
    s_client = NULL;
    return;
  }
  s_errorLogged = false;
  logPrintf(LOG_LEVEL_INFO, "mqtt: connecting to %s:%u as %s", s_broker.host, (unsigned)s_broker.port, s_device);
}

static void followBroker(void) {
  uint32_t changes;
  ConfigMqtt next;
  configurationGetMqtt(&next, &changes);
  if (changes == s_brokerChanges) return;
  s_brokerChanges = changes;
  mqttStopClient();
  memcpy(&s_broker, &next, sizeof(s_broker));
  if (s_broker.device[0] != '\0') {
    snprintf(s_device, sizeof(s_device), "%s", s_broker.device);
  } else {
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(s_device, sizeof(s_device), "hydro-%02x%02x%02x", mac[3], mac[4], mac[5]);
  }
  snprintf(s_base, sizeof(s_base), "%s/%s", s_broker.prefix, s_device);
  snprintf(s_statusTopic, sizeof(s_statusTopic), "%s/status", s_base);
  if (s_broker.host[0] != '\0') logPrintf(LOG_LEVEL_INFO, "mqtt: publishing to %s/<metric>", s_base);
}

static void publishMetrics(MonoMs now) {
  if (!snapshotPeek(&s_snap)) return;
  const RailState rail = railStateRead();
  snapshotGateRail(&s_snap, rail.valid5v, rail.epoch);  // the rail may have failed since acquisition
  configurationPeekApplied(&s_cfg);
  for (uint8_t m = 0; m < METRIC_COUNT; ++m) {
    const Reading* r = &s_snap.readings[m];
    const size_t len = protocolEncodeMqttMetric(r, now, sensorMaskHas(s_cfg.sensorEnabled, sensorOfMetric(r->metric)),
                                                s_payload, sizeof(s_payload));
    if (len == 0 || protocolMqttTopic(s_broker.prefix, s_device, r->metric, s_topic, sizeof(s_topic)) == 0) continue;
    if (esp_mqtt_client_enqueue(s_client, s_topic, s_payload, (int)len, 0, 0, true) >= 0) ++s_sent;
  }
}

static void setMqttStatus(MqttState state) {
  portENTER_CRITICAL(&s_statusMux);
  s_mqttStatus.state = state;
  memcpy(s_mqttStatus.host, s_broker.host, sizeof(s_mqttStatus.host));
  s_mqttStatus.port = s_broker.port;
  memcpy(s_mqttStatus.topic, s_base, sizeof(s_mqttStatus.topic));
  s_mqttStatus.sent = s_sent;
  portEXIT_CRITICAL(&s_statusMux);
}

static void mqttService(MonoMs now, bool wifiUp) {
  followBroker();
  // Keep the client across Wi-Fi interruptions so it can reconnect.
  const bool wanted = s_broker.host[0] != '\0' && !s_stopRequested;
  if (!wanted && s_client != NULL) mqttStopClient();
  if (wanted && wifiUp && s_client == NULL) mqttStartClient();

  const bool up = s_client != NULL && s_brokerUp;
  if (up && !s_wasUp) {
    s_wasUp = true;
    s_errorLogged = false;
    STATS_ADD(mqttConnects, 1);
    logPrintf(LOG_LEVEL_INFO, "mqtt: connected");
    esp_mqtt_client_enqueue(s_client, s_statusTopic, "online", 6, 1, 1, true);
    s_nextPublish = now;
  } else if (!up && s_wasUp) {
    s_wasUp = false;
    logPrintf(LOG_LEVEL_WARN, "mqtt: broker connection lost");
  }
  if (s_client != NULL && wifiUp && s_brokerError && !s_errorLogged) {
    s_errorLogged = true;
    logPrintf(LOG_LEVEL_WARN, "mqtt: broker unreachable, retry every %lu ms", (unsigned long)CFG_MQTT_RECONNECT_MS);
  }
  if (up && wifiUp && now >= s_nextPublish) {
    publishMetrics(now);
    s_nextPublish = now + CFG_MQTT_PUBLISH_PERIOD_MS;
  }

  MqttState state;
  if (s_broker.host[0] == '\0') {
    state = MQTT_STATE_OFF;
  } else if (!wifiUp || s_stopRequested) {
    state = MQTT_STATE_WAITING_WIFI;
  } else if (up) {
    state = MQTT_STATE_CONNECTED;
  } else {
    state = s_brokerError ? MQTT_STATE_FAILED : MQTT_STATE_CONNECTING;
  }
  setMqttStatus(state);
}

// Wi-Fi station
static void teardown(void) { wifiLanDisconnect(); }

static void startAttempt(MonoMs now) {
  wifiLanConnect(s_creds.ssid, s_creds.password);
  s_deadlineMs = now + WIFI_ATTEMPT_TIMEOUT_MS;
  s_phase = PHASE_ATTEMPT;
}

static void scheduleRetry(MonoMs now) {
  const uint32_t delay = backoffNext(&s_backoff, esp_random());
  portENTER_CRITICAL(&s_statsMux);
  s_stats.lastBackoffMs = delay;
  portEXIT_CRITICAL(&s_statsMux);
  s_deadlineMs = now + delay;
  s_phase = PHASE_WAIT;
}

static void onConnected(void) {
  s_phase = PHASE_CONNECTED;
  backoffReset(&s_backoff);
  STATS_ADD(connects, 1);
  setStatus(WIFI_STATE_CONNECTED);
  logPrintf(LOG_LEVEL_INFO, "wifi: connected, %s (RSSI %ld dBm)", s_status.ip, (long)s_status.rssi);
}

// Credentials come from Configuration; a change takes effect at once.
static void followConfiguration(MonoMs now) {
  uint32_t changes;
  configurationGetWifi(&s_creds, &changes);
  if (changes != s_credsChanges) {
    s_credsChanges = changes;
    teardown();
    backoffReset(&s_backoff);
    if (s_creds.ssid[0] != '\0' && !s_stopRequested) {
      logPrintf(LOG_LEVEL_INFO, "wifi: joining \"%s\"", s_creds.ssid);
      startAttempt(now);
      setStatus(WIFI_STATE_CONNECTING);
    } else {
      s_phase = PHASE_IDLE;
      setStatus(WIFI_STATE_UNCONFIGURED);
    }
  }
}

static void logStats(void) {
  WifiMqttStats t;
  wifiMqttGetStats(&t);
  WifiStatus st;
  wifiMqttGetStatus(&st);
  MqttStatus m;
  wifiMqttGetMqttStatus(&m);
  logPrintf(LOG_LEVEL_INFO, "wifi: %s %s rssi %ld | joins %lu fails %lu backoff %lums | mqtt %s sent %lu errors %lu",
            wifiStateName(st.state), st.ip, (long)st.rssi, (unsigned long)t.connects, (unsigned long)t.connectFailures,
            (unsigned long)t.lastBackoffMs, mqttStateName(m.state), (unsigned long)m.sent, (unsigned long)t.mqttErrors);
}

static void wifiTask(void* arg) {
  (void)arg;
  if (esp_task_wdt_add(NULL) != ESP_OK) logPrintf(LOG_LEVEL_ERROR, "wifi: task watchdog add failed");
  MonoMs nextStatus = 0, nextStats = monoNowMs() + WIFI_STATS_LOG_MS;
  bool stopped = false;
  for (;;) {
    ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(WIFI_WAKE_MS));
    const MonoMs now = monoNowMs();

    if (s_stopRequested != stopped) {  // WP9 power transitions
      stopped = s_stopRequested;
      s_credsChanges = UINT32_MAX;     // re-evaluated below: idle when stopped, rejoin when started
      if (stopped) {
        mqttStopClient();
        teardown();
        s_radioOff = wifiLanRadioOff();  // the PowerCoord acknowledgement
        logPrintf(LOG_LEVEL_INFO, "wifi: stopped on request, radio %s", s_radioOff ? "off" : "OFF FAILED");
      } else {
        s_radioOff = false;
        if (!wifiLanRadioOn()) logPrintf(LOG_LEVEL_ERROR, "wifi: radio restart failed");
        logPrintf(LOG_LEVEL_INFO, "wifi: started on request");
      }
    }
    followConfiguration(now);

    switch (s_phase) {
      case PHASE_ATTEMPT:
        if (wifiLanConnected()) {
          onConnected();
        } else if (now >= s_deadlineMs) {
          wifiLanDisconnect();
          STATS_ADD(connectFailures, 1);
          scheduleRetry(now);
          setStatus(WIFI_STATE_FAILED);
          logPrintf(LOG_LEVEL_WARN, "wifi: join failed, retry in %lu ms", (unsigned long)s_stats.lastBackoffMs);
        }
        break;
      case PHASE_WAIT:
        if (now >= s_deadlineMs) {
          startAttempt(now);
          setStatus(WIFI_STATE_CONNECTING);
        }
        break;
      case PHASE_CONNECTED:
        if (!wifiLanConnected()) {
          logPrintf(LOG_LEVEL_WARN, "wifi: connection lost");
          teardown();
          scheduleRetry(now);  // from 1 s: the backoff was reset on connect
          setStatus(WIFI_STATE_CONNECTING);
          break;
        }
        if (now >= nextStatus) {  // RSSI, IP for State
          setStatus(WIFI_STATE_CONNECTED);
          nextStatus = now + WIFI_STATUS_REFRESH_MS;
        }
        break;
      default: break;
    }

    mqttService(now, s_phase == PHASE_CONNECTED && wifiLanConnected());

    if (now >= nextStats && currentState() != WIFI_STATE_UNCONFIGURED) {
      logStats();
      nextStats = now + WIFI_STATS_LOG_MS;
    }
    progressMark(TASK_ID_WIFI_MQTT);
    esp_task_wdt_reset();
  }
}

bool wifiMqttInit(void) {
  if (s_task != NULL) return true;
  backoffInit(&s_backoff, CFG_MQTT_BACKOFF_INITIAL_MS, CFG_MQTT_BACKOFF_MAX_MS, WIFI_JITTER_PCT);
  if (!wifiLanBegin(WIFI_HOSTNAME)) {
    logPrintf(LOG_LEVEL_ERROR, "wifi: station mode failed");
    return false;
  }
  const TaskSpec* spec = cfgTaskSpec(TASK_ID_WIFI_MQTT);
  s_task = xTaskCreateStaticPinnedToCore(wifiTask, spec->name, sizeof(s_stack), NULL, spec->priority, s_stack, &s_tcb,
                                         spec->core);
  if (s_task == NULL) return false;
  logPrintf(LOG_LEVEL_INFO, "wifi: started (core %u, prio %u)", (unsigned)spec->core, (unsigned)spec->priority);
  return true;
}

void wifiMqttRequestStop(void) {
  s_stopRequested = true;
  if (s_task != NULL) xTaskNotifyGive(s_task);
}

void wifiMqttRequestStart(void) {
  s_stopRequested = false;
  if (s_task != NULL) xTaskNotifyGive(s_task);
}

bool wifiMqttRadioOff(void) { return s_task == NULL || (s_stopRequested && s_radioOff); }

void wifiMqttGetStats(WifiMqttStats* out) {
  portENTER_CRITICAL(&s_statsMux);
  *out = s_stats;
  portEXIT_CRITICAL(&s_statsMux);
}

void* wifiMqttTaskHandle(void) { return s_task; }

#endif  // FW_ENABLE_WIFI
