#pragma once
// Cấu hình chung của firmware. Giữ khớp với docs/mqtt-contract.md.

// ===== MQTT =====
#define MQTT_HOST "broker.emqx.io"
#define MQTT_PORT 1883

#define TOPIC_PREFIX        "vlcntt-n14-c43c/parking"
#define TOPIC_GATE          TOPIC_PREFIX "/gate"           // ID1  ESP32 -> Web
#define TOPIC_BARRIER_CMD   TOPIC_PREFIX "/barrier/cmd"    // ID2  Web -> ESP32
#define TOPIC_BARRIER_STATE TOPIC_PREFIX "/barrier/state"  // ID2  ESP32 -> Web
#define TOPIC_HELP          TOPIC_PREFIX "/help"           // ID4  ESP32 -> Web
#define TOPIC_LCD           TOPIC_PREFIX "/lcd"            // ID5  Web -> ESP32
#define TOPIC_STATUS        TOPIC_PREFIX "/device/status"  // chung: online/offline (LWT)

// ===== Chân cắm =====
// ID1 – HC-SR04
#define PIN_US_TRIG 5
#define PIN_US_ECHO 18   // qua cầu chia áp 1k/2k
// ID2 – Servo barie
#define PIN_SERVO 13
// ID3 – Quang trở + LED
#define PIN_LDR 34       // ADC1
#define PIN_LIGHT_LED 26
// ID4 – Nút gọi bảo vệ
#define PIN_HELP_BUTTON 27
// ID5 – LCD I2C dùng SDA=21, SCL=22 mặc định
#define LCD_I2C_ADDR 0x27
