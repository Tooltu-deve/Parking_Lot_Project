// ID3 – Quang trở (LDR) -> ESP32 -> LED chiếu sáng (phụ trách: Lê Văn Tiến)
// Xử lý ngay trên ESP32, không qua MQTT.
//
// TODO (Tiến):
//   - analogRead(PIN_LDR) trả về 0–4095 (ADC 12 bit). Đo thử lúc sáng/tối để chọn ngưỡng.
//   - Dùng hai ngưỡng (hysteresis) để LED không nhấp nháy khi ánh sáng ở gần ngưỡng.
//   - digitalWrite(PIN_LIGHT_LED, HIGH/LOW).
#include <Arduino.h>

#include "config.h"
#include "modules.h"

void streetLightBegin() {
  pinMode(PIN_LIGHT_LED, OUTPUT);
  digitalWrite(PIN_LIGHT_LED, LOW);
}

void streetLightLoop() {}
