#pragma once
// Mỗi chức năng là một module riêng (một file .cpp riêng, một người phụ trách),
// gồm xxxBegin() gọi một lần trong setup() và xxxLoop() gọi liên tục trong loop().
// Không dùng delay() trong xxxLoop(): dùng millis() để không chặn các module khác.

// ID1 – HC-SR04 -> MQTT (Tú)            src/gate_sensor.cpp
void gateSensorBegin();
void gateSensorLoop();

// ID2 – MQTT -> Servo barie (Tiến)       src/barrier.cpp
void barrierBegin();
void barrierLoop();

// ID3 – Quang trở -> LED (Tiến)          src/street_light.cpp
void streetLightBegin();
void streetLightLoop();

// ID4 – Nút gọi bảo vệ -> MQTT (Tú)      src/help_button.cpp
void helpButtonBegin();
void helpButtonLoop();

// ID5 – MQTT -> LCD (Tiến)               src/lcd_display.cpp
void lcdDisplayBegin();
void lcdDisplayLoop();
