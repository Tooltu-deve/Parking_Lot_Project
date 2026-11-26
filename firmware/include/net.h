#pragma once
// Module mạng DÙNG CHUNG: kết nối WiFi + MQTT, tự kết nối lại khi rớt mạng.
// Các module chức năng chỉ gọi netPublish()/netSubscribe(), không đụng tới WiFi/MQTT trực tiếp.
#include <Arduino.h>

// Hàm xử lý khi có tin nhắn tới một topic. payload đã được kết thúc bằng '\0'.
typedef void (*TopicHandler)(const char *payload, size_t len);

void netBegin();
void netLoop();  // gọi liên tục trong loop()
bool netConnected();
bool netPublish(const char *topic, const char *payload, bool retained = false);
// Đăng ký nhận topic. Gọi trong xxxBegin(); tự đăng ký lại sau mỗi lần kết nối lại.
void netSubscribe(const char *topic, TopicHandler handler);
