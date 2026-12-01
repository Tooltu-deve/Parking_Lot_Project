// ID5 – MQTT -> ESP32 -> LCD 16x2 I2C (phụ trách: Lê Văn Tiến)
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#include "config.h"
#include "modules.h"
#include "net.h"

namespace {

LiquidCrystal_I2C lcd(LCD_I2C_ADDR, 16, 2);   // địa chỉ, 16 cột, 2 dòng

// In tối đa 16 ký tự lên một dòng
void printLine(uint8_t row, const char *text, size_t n) {
  char line[17];                 // 16 ký tự + 1 ký tự kết thúc '\0'
  if (n > 16) n = 16;
  memcpy(line, text, n);
  line[n] = '\0';
  lcd.setCursor(0, row);         // (cột, dòng), đếm từ 0
  lcd.print(line);
}

void onLcdMessage(const char *payload, size_t len) {
  lcd.clear();
  printLine(0, payload, len);                          // ký tự 0–15
  if (len > 16) printLine(1, payload + 16, len - 16);  // ký tự 16–31
}

}  // namespace

void lcdDisplayBegin() {
  lcd.init();                    // khởi động I2C (SDA=21, SCL=22) và LCD
  lcd.backlight();
  lcd.print("Bai giu xe N14");
  lcd.setCursor(0, 1);
  lcd.print("Dang ket noi...");
  netSubscribe(TOPIC_LCD, onLcdMessage);
}

void lcdDisplayLoop() {}