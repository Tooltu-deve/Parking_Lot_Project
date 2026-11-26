// ID1 – Cảm biến siêu âm HC-SR04 -> ESP32 -> MQTT (phụ trách: Nguyễn Tấn Tú)
//
// Nguyên lý đo (chặng 1.1 trong thuyết minh):
//   1. ESP32 kéo TRIG lên HIGH 10 µs -> HC-SR04 phát 8 xung siêu âm 40 kHz.
//   2. HC-SR04 giữ ECHO ở HIGH trong suốt thời gian sóng đi tới vật và dội về.
//   3. pulseIn() đo độ rộng xung ECHO (µs) = thời gian đi + về.
//   4. Khoảng cách = thời gian × vận tốc âm thanh / 2
//      vận tốc âm thanh ~343 m/s = 0,0343 cm/µs; chia 2 vì sóng đi cả hai chiều.
#include <Arduino.h>
#include <ArduinoJson.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

constexpr float CAR_THRESHOLD_CM = 20.0f;     // < 20 cm coi như có xe ở cổng
constexpr unsigned long PUBLISH_MS = 1000;    // gửi lên MQTT mỗi 1 giây
constexpr unsigned long ECHO_TIMEOUT_US = 30000;  // ~5 m; quá thời gian này coi như không có vật

unsigned long lastPublish = 0;

// Trả về khoảng cách (cm), hoặc -1 nếu không nhận được sóng phản xạ.
float measureDistanceCm() {
  digitalWrite(PIN_US_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_US_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_US_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_US_ECHO, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1;
  return duration * 0.0343f / 2.0f;
}

}  // namespace

void gateSensorBegin() {
  pinMode(PIN_US_TRIG, OUTPUT);
  pinMode(PIN_US_ECHO, INPUT);
  digitalWrite(PIN_US_TRIG, LOW);
}

void gateSensorLoop() {
  if (millis() - lastPublish < PUBLISH_MS) return;
  lastPublish = millis();

  float distance = measureDistanceCm();
  bool car = distance >= 0 && distance < CAR_THRESHOLD_CM;

  // Chặng 1.2: ESP32 -> Broker, payload JSON {"car":true,"distance":15}
  JsonDocument doc;
  doc["car"] = car;
  doc["distance"] = distance < 0 ? -1 : (int)roundf(distance);
  char payload[64];
  serializeJson(doc, payload, sizeof(payload));
  netPublish(TOPIC_GATE, payload);
}
