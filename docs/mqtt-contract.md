# Hợp đồng MQTT & sơ đồ chân – Nhóm 14

> File này là "nguồn sự thật" chung của hai thành viên. Đổi topic, payload hay chân cắm
> thì **sửa file này trước**, rồi mới sửa `firmware/include/config.h` và flow Node-RED.

## Broker

| Thông số | Giá trị |
|---|---|
| Host | `broker.emqx.io` (dự phòng: `broker.hivemq.com`) |
| Cổng | `1883` (TCP, không mã hoá) |
| Tiền tố topic | `vlcntt-n14-c43c/parking` |

Broker công cộng thì ai cũng subscribe được, nên tiền tố có thêm chuỗi ngẫu nhiên `c43c`
để tránh trùng với nhóm khác. Phần sau tiền tố giữ đúng như Bảng 5 của thuyết minh
(thuyết minh ghi `nhom14/parking/...`).

## Topic

`<P>` = `vlcntt-n14-c43c/parking`

| Topic | Chiều | Payload ví dụ | ID | Phụ trách |
|---|---|---|---|---|
| `<P>/gate` | ESP32 → Web | `{"car":true,"distance":15}` | 1 | Tú |
| `<P>/barrier/cmd` | Web → ESP32 | `{"action":"OPEN","type":"IN"}` (`type`: `IN`/`OUT`) | 2 | Tiến |
| `<P>/barrier/state` | ESP32 → Web | `OPEN` / `CLOSED` (chuỗi thường) | 2 | Tiến |
| `<P>/help` | ESP32 → Web | `{"pressed":true}` | 4 | Tú |
| `<P>/lcd` | Web → ESP32 | `Con trong: 9 cho` (chuỗi, tối đa 32 ký tự = 2 dòng × 16) | 5 | Tiến |
| `<P>/device/status` | ESP32 → Web | `online` / `offline` (retained, `offline` là LWT) | chung | – |

Ghi chú:

- `<P>/gate`: ESP32 gửi mỗi 1 giây. `distance` tính bằng cm; `-1` nghĩa là không nhận
  được sóng phản xạ (ngoài tầm đo). `car = distance >= 0 && distance < 20`.
- `<P>/device/status` không có trong thuyết minh. Đây là topic phụ để biết ESP32 đang
  online hay đã mất kết nối (broker tự gửi `offline` nhờ cơ chế Last Will).

## Chân cắm ESP32 (DevKit 38 chân, WROOM-32)

| Linh kiện | Chân linh kiện | GPIO ESP32 | Ghi chú | ID |
|---|---|---|---|---|
| HC-SR04 | TRIG | 5 | | 1 |
| HC-SR04 | ECHO | 18 | **Qua cầu chia áp 1 kΩ / 2 kΩ** (5 V → 3,3 V) | 1 |
| HC-SR04 | VCC / GND | 5V / GND | | 1 |
| Servo SG90 | Tín hiệu (cam) | 13 | PWM 50 Hz | 2 |
| Servo SG90 | VCC (đỏ) / GND (nâu) | 5V / GND | | 2 |
| Quang trở (LDR) | Cầu chia áp với 10 kΩ | 34 | Chỉ input, thuộc ADC1 (ADC2 không dùng được khi bật WiFi) | 3 |
| LED chiếu sáng | Anode (qua 100 Ω) | 26 | | 3 |
| Nút "Gọi bảo vệ" | 1 chân → GPIO, chân còn lại → GND | 27 | `INPUT_PULLUP`, nhấn = LOW | 4 |
| LCD 1602 I2C | SDA / SCL | 21 / 22 | Địa chỉ I2C thường là `0x27` (có module là `0x3F`) | 5 |
| LCD 1602 I2C | VCC / GND | 5V / GND | | 5 |

Tránh dùng GPIO 0, 2, 12, 15 (chân strapping, ảnh hưởng lúc khởi động) và GPIO 6–11
(nối với flash).
