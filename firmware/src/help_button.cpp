// ID4 – Nút "Gọi bảo vệ" -> ESP32 -> MQTT (phụ trách: Nguyễn Tấn Tú)
//
// TODO (Tú):
//   - Đọc PIN_HELP_BUTTON (INPUT_PULLUP: nhả = HIGH, nhấn = LOW).
//   - Chống dội phím (debounce ~50 ms bằng millis()).
//   - Chỉ publish {"pressed":true} lên TOPIC_HELP một lần cho mỗi lần nhấn (bắt cạnh xuống).
#include <Arduino.h>

#include "config.h"
#include "modules.h"
#include "net.h"

void helpButtonBegin() { pinMode(PIN_HELP_BUTTON, INPUT_PULLUP); }

void helpButtonLoop() {}
