// ID3 – Quang trở (LDR) -> ESP32 -> LED chiếu sáng (phụ trách: Lê Văn Tiến)
// Xử lý ngay trên ESP32, không qua MQTT.
#include <Arduino.h>

#include "config.h"
#include "modules.h"

namespace {

// BƯỚC 1: để PRINT_RAW = true, che/chiếu sáng LDR, xem Serial Monitor rồi chọn ngưỡng.
constexpr bool PRINT_RAW = false;
constexpr bool DARK_IS_HIGH = true;   // Wokwi: true. Mạch thật (LDR lên 3V3): thường false
constexpr int TH_ON = 3400;           // ngưỡng "đủ tối" -> bật
constexpr int TH_OFF = 2500;          // ngưỡng "đủ sáng" -> tắt
constexpr unsigned long READ_MS = 200;

unsigned long lastRead = 0;
bool lightOn = false;

int readLdr() {                        // lấy trung bình 8 lần để giảm nhiễu ADC
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_LDR);
  return sum / 8;
}

}  // namespace

void streetLightBegin() {
  pinMode(PIN_LIGHT_LED, OUTPUT);
  digitalWrite(PIN_LIGHT_LED, LOW);
  analogSetPinAttenuation(PIN_LDR, ADC_11db);   // đo được dải ~0–3,3 V
}

void streetLightLoop() {
  if (millis() - lastRead < READ_MS) return;
  lastRead = millis();

  int raw = readLdr();
  int darkness = DARK_IS_HIGH ? raw : 4095 - raw;   // quy về: số càng lớn càng tối
  if (PRINT_RAW) Serial.printf("[ID3] LDR raw=%d darkness=%d\n", raw, darkness);

  if (!lightOn && darkness > TH_ON) {
    lightOn = true;
    digitalWrite(PIN_LIGHT_LED, HIGH);
    Serial.println("[ID3] Troi toi -> bat den");
  } else if (lightOn && darkness < TH_OFF) {
    lightOn = false;
    digitalWrite(PIN_LIGHT_LED, LOW);
    Serial.println("[ID3] Troi sang -> tat den");
  }
}