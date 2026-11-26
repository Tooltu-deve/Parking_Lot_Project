#include "net.h"

#include <PubSubClient.h>
#include <WiFi.h>

#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Chua co include/secrets.h: hay sao chep include/secrets.example.h thanh include/secrets.h"
#endif

namespace {

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

struct Subscription {
  const char *topic;
  TopicHandler handler;
};
constexpr size_t MAX_SUBS = 8;
Subscription subs[MAX_SUBS];
size_t subCount = 0;

char clientId[32];
unsigned long lastWifiAttempt = 0;
unsigned long lastMqttAttempt = 0;
constexpr unsigned long RETRY_MS = 3000;

// PubSubClient gọi hàm này cho MỌI tin nhắn tới; ta chuyển cho đúng handler theo topic.
void onMessage(char *topic, byte *payload, unsigned int len) {
  static char buf[256];
  size_t n = len < sizeof(buf) - 1 ? len : sizeof(buf) - 1;
  memcpy(buf, payload, n);
  buf[n] = '\0';
  Serial.printf("[MQTT] <- %s: %s\n", topic, buf);

  for (size_t i = 0; i < subCount; i++) {
    if (strcmp(subs[i].topic, topic) == 0) subs[i].handler(buf, n);
  }
}

void ensureWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  if (millis() - lastWifiAttempt < RETRY_MS * 3 && lastWifiAttempt != 0) return;
  lastWifiAttempt = millis();
  Serial.printf("[WiFi] Dang ket noi toi \"%s\"...\n", WIFI_SSID);
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void ensureMqtt() {
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - lastMqttAttempt < RETRY_MS && lastMqttAttempt != 0) return;
  lastMqttAttempt = millis();

  Serial.printf("[MQTT] Dang ket noi %s:%d (id=%s)...\n", MQTT_HOST, MQTT_PORT, clientId);
  // Last Will: nếu ESP32 mất kết nối đột ngột, broker tự publish "offline".
  bool ok = mqtt.connect(clientId, nullptr, nullptr, TOPIC_STATUS, 1, true, "offline");
  if (!ok) {
    Serial.printf("[MQTT] That bai, state=%d. Thu lai sau %lu ms\n", mqtt.state(), RETRY_MS);
    return;
  }
  Serial.println("[MQTT] Da ket noi");
  mqtt.publish(TOPIC_STATUS, "online", true);
  for (size_t i = 0; i < subCount; i++) {
    mqtt.subscribe(subs[i].topic);
    Serial.printf("[MQTT] Subscribe %s\n", subs[i].topic);
  }
}

}  // namespace

void netBegin() {
  uint64_t mac = ESP.getEfuseMac();
  snprintf(clientId, sizeof(clientId), "n14-esp32-%04X%08X", (uint16_t)(mac >> 32), (uint32_t)mac);

  WiFi.mode(WIFI_STA);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
  mqtt.setBufferSize(512);
  ensureWifi();
}

void netLoop() {
  ensureWifi();
  ensureMqtt();
  mqtt.loop();
}

bool netConnected() { return mqtt.connected(); }

bool netPublish(const char *topic, const char *payload, bool retained) {
  if (!mqtt.connected()) return false;
  Serial.printf("[MQTT] -> %s: %s\n", topic, payload);
  return mqtt.publish(topic, payload, retained);
}

void netSubscribe(const char *topic, TopicHandler handler) {
  if (subCount >= MAX_SUBS) {
    Serial.println("[MQTT] Qua nhieu subscription, tang MAX_SUBS trong net.cpp");
    return;
  }
  subs[subCount++] = {topic, handler};
  if (mqtt.connected()) mqtt.subscribe(topic);
}
