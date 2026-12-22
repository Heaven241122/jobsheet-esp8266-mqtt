#pragma once

#include <Arduino.h>

// Versi firmware (bukan rahasia, jadi disimpan di sini, bukan di secrets.h).
#define FW_VERSION "1.0.0"

// Peta pin standar DevKit V1 (ESP32-WROOM-32):
// I2C SDA21 SCL22; UART2 RX16 TX17; SPI VSPI MOSI23 MISO19 SCK18 CS25;
// I/O aman 4,13,25,26,27,32,33; input saja 34,35,36,39 (pull-up eksternal).
// Dihindari: GPIO0/2/5/12/15 (strapping/boot), GPIO1/3 (UART0),
// GPIO14 (sinyal saat boot), GPIO6-11 (flash).

constexpr uint8_t PIN_RELAY = 26;        // relay/driver motor, I/O aman
constexpr uint8_t PIN_IR = 27;           // sensor IR benda, I/O aman
constexpr uint8_t PIN_ESTOP = 32;        // e-stop NC ke GND, INPUT_PULLUP, I/O aman
constexpr uint8_t PIN_RS485_DE_RE = 4;   // DE/RE MAX485, I/O aman
constexpr uint8_t PIN_RS485_RX = 16;     // UART2 RX (wajib 3,3 V: MAX3485/SP3485 atau pembagi tegangan dari RO MAX485)
constexpr uint8_t PIN_RS485_TX = 17;     // UART2 TX
constexpr uint8_t PIN_LED = 33;          // indikator, I/O aman

constexpr bool isSafeIo(uint8_t pin) {
  return pin == 4 || pin == 13 || pin == 25 || pin == 26 || pin == 27 || pin == 32 || pin == 33;
}

static_assert(isSafeIo(PIN_RELAY), "PIN_RELAY harus I/O aman");
static_assert(isSafeIo(PIN_IR), "PIN_IR harus I/O aman");
static_assert(isSafeIo(PIN_ESTOP), "PIN_ESTOP harus I/O aman");
static_assert(isSafeIo(PIN_RS485_DE_RE), "PIN_RS485_DE_RE harus I/O aman");
static_assert(isSafeIo(PIN_LED), "PIN_LED harus I/O aman");

constexpr bool RELAY_ON_LEVEL = HIGH;   // sesuaikan modul relay (aktif HIGH/LOW)
constexpr bool IR_ACTIVE_LEVEL = LOW;   // modul sensor IR aktif LOW

constexpr uint8_t MODBUS_SLAVE_ADDR = 0x01;   // alamat default XY-MD02
constexpr uint32_t MODBUS_BAUD = 9600;
constexpr uint16_t MODBUS_TIMEOUT_MS = 200;
constexpr uint8_t MODBUS_MAX_FAILS = 3;

constexpr uint32_t STATE_PUBLISH_MS = 1000;
constexpr uint32_t SENSOR_POLL_MS = 2000;
constexpr uint32_t IR_DEBOUNCE_MS = 150;
constexpr uint32_t ESTOP_DEBOUNCE_MS = 30;
constexpr uint32_t WDT_TIMEOUT_MS = 5000;
