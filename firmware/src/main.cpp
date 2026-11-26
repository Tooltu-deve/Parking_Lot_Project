// Firmware ESP32 – Bãi giữ xe thông minh (nhóm 14)
// main.cpp chỉ gọi các module; logic từng chức năng nằm trong file riêng của module đó.
#include <Arduino.h>

#include "modules.h"
#include "net.h"

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== Bai giu xe thong minh – nhom 14 ===");

  netBegin();

  gateSensorBegin();   // ID1
  barrierBegin();      // ID2
  streetLightBegin();  // ID3
  helpButtonBegin();   // ID4
  lcdDisplayBegin();   // ID5
}

void loop() {
  netLoop();

  gateSensorLoop();
  barrierLoop();
  streetLightLoop();
  helpButtonLoop();
  lcdDisplayLoop();
}
