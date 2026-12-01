#include <Arduino.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

constexpr int ANGLE_CLOSED = 0;
constexpr int ANGLE_OPEN = 90;
constexpr unsigned long OPEN_MS = 5000;   // mở 5 giây rồi tự hạ

Servo servo;
bool isOpen = false;
unsigned long openedAt = 0;

void onBarrierCmd(const char *payload, size_t len) {
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, payload, len);
  if (err) {
    Serial.printf("[ID2] JSON loi: %s\n", err.c_str());
    return;
  }
  const char *action = doc["action"] | "";   // nếu thiếu thì là ""
  const char *type = doc["type"] | "?";
  if (strcmp(action, "OPEN") != 0) return;

  Serial.printf("[ID2] Mo barie (%s)\n", type);
  servo.write(ANGLE_OPEN);
  openedAt = millis();          // lệnh mới khi đang mở thì đếm lại 5 giây
  if (!isOpen) {
    isOpen = true;
    netPublish(TOPIC_BARRIER_STATE, "OPEN");
  }
}

}  // namespace

void barrierBegin() {
  servo.setPeriodHertz(50);              // chu kỳ 20 ms
  servo.attach(PIN_SERVO, 500, 2400);    // xung 0,5–2,4 ms ứng với 0–180°
  servo.write(ANGLE_CLOSED);
  netSubscribe(TOPIC_BARRIER_CMD, onBarrierCmd);
}

void barrierLoop() {
  if (isOpen && millis() - openedAt >= OPEN_MS) {
    servo.write(ANGLE_CLOSED);
    isOpen = false;
    netPublish(TOPIC_BARRIER_STATE, "CLOSED");
  }
}