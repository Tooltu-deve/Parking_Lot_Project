// ID2 – MQTT -> ESP32 -> Servo barie (phụ trách: Lê Văn Tiến)
//
// TODO (Tiến):
//   - Dùng thư viện ESP32Servo, gắn servo vào PIN_SERVO (PWM 50 Hz, xung 1–2 ms).
//   - Trong onBarrierCmd(): parse JSON {"action":"OPEN","type":"IN"} bằng ArduinoJson,
//     quay servo 90° rồi publish "OPEN" lên TOPIC_BARRIER_STATE.
//   - Trong barrierLoop(): sau 5 giây (dùng millis(), KHÔNG dùng delay) hạ barie,
//     publish "CLOSED".
#include <Arduino.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

void onBarrierCmd(const char *payload, size_t len) {
  Serial.printf("[ID2] Nhan lenh barie: %s (TODO: dieu khien servo)\n", payload);
}

}  // namespace

void barrierBegin() { netSubscribe(TOPIC_BARRIER_CMD, onBarrierCmd); }

void barrierLoop() {}
