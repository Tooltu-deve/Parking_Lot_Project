// ID5 – MQTT -> ESP32 -> LCD 16x2 I2C (phụ trách: Lê Văn Tiến)
//
// TODO (Tiến):
//   - Dùng thư viện LiquidCrystal_I2C với địa chỉ LCD_I2C_ADDR (thường 0x27 hoặc 0x3F;
//     nếu LCD không hiện chữ, chạy một sketch "I2C scanner" để tìm địa chỉ).
//   - Trong onLcdMessage(): xoá màn hình, in 16 ký tự đầu ở dòng 1, phần còn lại ở dòng 2.
#include <Arduino.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

void onLcdMessage(const char *payload, size_t len) {
  Serial.printf("[ID5] Nhan noi dung LCD: %s (TODO: hien thi len LCD)\n", payload);
}

}  // namespace

void lcdDisplayBegin() { netSubscribe(TOPIC_LCD, onLcdMessage); }

void lcdDisplayLoop() {}
