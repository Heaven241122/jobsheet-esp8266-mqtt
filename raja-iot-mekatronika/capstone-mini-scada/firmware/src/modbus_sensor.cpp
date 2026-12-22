#include "modbus_sensor.h"

#include "config.h"

namespace {

uint16_t crc16(const uint8_t* data, size_t len) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (uint8_t bit = 0; bit < 8; ++bit) {
      if (crc & 0x0001) {
        crc = (crc >> 1) ^ 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }
  return crc;
}

}  // namespace

namespace modbus {

void begin() {
  pinMode(PIN_RS485_DE_RE, OUTPUT);
  digitalWrite(PIN_RS485_DE_RE, LOW);
  Serial2.begin(MODBUS_BAUD, SERIAL_8N1, PIN_RS485_RX, PIN_RS485_TX);
  delay(10);
}

bool read(float& tempC, float& rhPct) {
  // XY-MD02: fungsi 0x04 (Input Register), register 0x0001 (suhu) dan 0x0002 (RH), skala 0,1.
  uint8_t req[8] = {MODBUS_SLAVE_ADDR, 0x04, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00};
  uint16_t reqCrc = crc16(req, 6);
  req[6] = static_cast<uint8_t>(reqCrc & 0xFF);
  req[7] = static_cast<uint8_t>(reqCrc >> 8);

  while (Serial2.available()) Serial2.read();

  digitalWrite(PIN_RS485_DE_RE, HIGH);
  delayMicroseconds(50);
  Serial2.write(req, sizeof(req));
  Serial2.flush();
  delayMicroseconds(100);
  digitalWrite(PIN_RS485_DE_RE, LOW);

  uint8_t resp[9] = {0};
  size_t got = 0;
  unsigned long start = millis();
  while (got < sizeof(resp) && (millis() - start) < MODBUS_TIMEOUT_MS) {
    if (Serial2.available()) {
      resp[got++] = static_cast<uint8_t>(Serial2.read());
    } else {
      delay(1);
    }
  }

  if (got != sizeof(resp)) return false;
  if (resp[0] != MODBUS_SLAVE_ADDR || resp[1] != 0x04 || resp[2] != 0x04) return false;

  uint16_t rxCrc = static_cast<uint16_t>(resp[7]) | (static_cast<uint16_t>(resp[8]) << 8);
  if (rxCrc != crc16(resp, 7)) return false;

  int16_t rawTemp = static_cast<int16_t>((static_cast<uint16_t>(resp[3]) << 8) | resp[4]);
  uint16_t rawRh = (static_cast<uint16_t>(resp[5]) << 8) | resp[6];
  float t = rawTemp / 10.0f;
  float rh = rawRh / 10.0f;
  if (rh < 0.0f || rh > 100.0f || t < -40.0f || t > 125.0f) return false;

  tempC = t;
  rhPct = rh;
  return true;
}

}  // namespace modbus
