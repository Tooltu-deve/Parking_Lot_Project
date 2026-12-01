// ID4 – Nút "Gọi bảo vệ" -> ESP32 -> MQTT (phụ trách: Nguyễn Tấn Tú)
//
// Nguyên lý:
//   1. Nút nối giữa PIN_HELP_BUTTON và GND, chân để INPUT_PULLUP: nhả = HIGH, nhấn = LOW.
//   2. Tiếp điểm cơ khí bị "dội" (nảy HIGH/LOW liên tục vài ms khi nhấn/nhả), nên chỉ
//      chấp nhận trạng thái mới khi nó giữ nguyên ổn định đủ DEBOUNCE_MS.
//   3. Chỉ publish khi trạng thái ổn định đổi từ HIGH sang LOW (cạnh xuống), nên giữ nút
//      lâu cũng chỉ gửi một lần; muốn gọi tiếp phải nhả ra rồi nhấn lại.
#include <Arduino.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

constexpr unsigned long DEBOUNCE_MS = 50;

int lastReading = HIGH;         // giá trị đọc được ở lần loop trước (có thể đang dội)
int stableState = HIGH;         // trạng thái đã ổn định (đã chống dội)
unsigned long lastChangeAt = 0; // thời điểm lastReading đổi gần nhất

}  // namespace

void helpButtonBegin() { pinMode(PIN_HELP_BUTTON, INPUT_PULLUP); }

void helpButtonLoop() {
  int reading = digitalRead(PIN_HELP_BUTTON);

  // Giá trị vừa đổi -> bắt đầu đếm lại thời gian ổn định
  if (reading != lastReading) {
    lastReading = reading;
    lastChangeAt = millis();
    return;
  }

  // Chưa ổn định đủ lâu, hoặc không có gì thay đổi
  if (millis() - lastChangeAt < DEBOUNCE_MS || reading == stableState) return;

  stableState = reading;
  if (stableState != LOW) return;  // vừa nhả nút: không làm gì

  // Cạnh xuống: vừa nhấn nút
  Serial.println("[ID4] Nut goi bao ve duoc nhan");
  if (!netPublish(TOPIC_HELP, "{\"pressed\":true}")) {
    Serial.println("[ID4] Chua ket noi MQTT, khong gui duoc");
  }
}
