// Giả lập ESP32 qua MQTT để phát triển phía Node-RED khi chưa có phần cứng.
// Gửi/nhận đúng topic và payload như firmware thật (xem docs/mqtt-contract.md).
//
//   cd tools/fake-esp32 && npm install && npm start
//
// Phím tắt khi đang chạy:
//   c  = bật/tắt "có xe ở cổng"      h  = bấm nút "Gọi bảo vệ"      q  = thoát
import mqtt from 'mqtt';

const HOST = process.env.MQTT_URL || 'mqtt://broker.emqx.io:1883';
const P = 'vlcntt-n14-c43c/parking';
const T = {
  gate: `${P}/gate`,
  barrierCmd: `${P}/barrier/cmd`,
  barrierState: `${P}/barrier/state`,
  help: `${P}/help`,
  lcd: `${P}/lcd`,
  status: `${P}/device/status`,
};

const client = mqtt.connect(HOST, {
  clientId: `n14-fake-esp32-${Math.random().toString(16).slice(2, 8)}`,
  will: { topic: T.status, payload: 'offline', qos: 1, retain: true },
});

let carPresent = false;
let closeTimer = null;

client.on('connect', () => {
  console.log(`[fake-esp32] Đã kết nối ${HOST}`);
  client.publish(T.status, 'online', { qos: 1, retain: true });
  client.subscribe([T.barrierCmd, T.lcd]);
});
client.on('error', (err) => console.error('[fake-esp32] Lỗi MQTT:', err.message));

// ID1: gửi khoảng cách mỗi giây
setInterval(() => {
  if (!client.connected) return;
  const distance = carPresent ? 8 + Math.round(Math.random() * 8) : 60 + Math.round(Math.random() * 40);
  const payload = JSON.stringify({ car: distance < 20, distance });
  client.publish(T.gate, payload);
  console.log(`-> gate ${payload}`);
}, 1000);

// ID2, ID5: nhận lệnh từ web
client.on('message', (topic, buf) => {
  const msg = buf.toString();
  console.log(`<- ${topic.slice(P.length + 1)} ${msg}`);
  if (topic === T.barrierCmd) {
    client.publish(T.barrierState, 'OPEN');
    clearTimeout(closeTimer);
    closeTimer = setTimeout(() => client.publish(T.barrierState, 'CLOSED'), 5000);
  }
});

// Phím tắt
if (process.stdin.isTTY) {
  process.stdin.setRawMode(true);
  process.stdin.setEncoding('utf8');
  process.stdin.on('data', (key) => {
    if (key === 'c') {
      carPresent = !carPresent;
      console.log(`[fake-esp32] Có xe ở cổng: ${carPresent}`);
    } else if (key === 'h') {
      client.publish(T.help, JSON.stringify({ pressed: true }));
      console.log('-> help {"pressed":true}');
    } else if (key === 'q' || key === '\u0003') {
      client.publish(T.status, 'offline', { qos: 1, retain: true }, () => process.exit(0));
    }
  });
  console.log('Phím tắt: c = bật/tắt có xe, h = gọi bảo vệ, q = thoát');
}
