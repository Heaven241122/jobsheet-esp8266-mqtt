#include "safety.h"

#include <Arduino.h>
#include <esp_task_wdt.h>

#include "config.h"

namespace safety {

namespace {
bool rawActive_ = false;
bool stableActive_ = false;
unsigned long rawChangedMs_ = 0;
}  // namespace

void begin() {
  // E-stop NC dihubungkan ke GND (GPIO32 INPUT_PULLUP; pull-up eksternal 4,7-10k
  // + kapasitor 100 nF ke GND disarankan untuk imunitas EMI).
  // Kontak tertutup = LOW (aman), ditekan/kabel putus = HIGH (ESTOP, fail-safe).
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  rawActive_ = digitalRead(PIN_ESTOP) == HIGH;
  stableActive_ = rawActive_;
  rawChangedMs_ = millis();
}

bool estopActive() {
  bool raw = digitalRead(PIN_ESTOP) == HIGH;
  unsigned long now = millis();
  if (raw != rawActive_) {
    rawActive_ = raw;
    rawChangedMs_ = now;
  }
  if (stableActive_ != rawActive_ && (now - rawChangedMs_) >= ESTOP_DEBOUNCE_MS) {
    stableActive_ = rawActive_;
  }
  return stableActive_;
}

void watchdogBegin() {
  // Arduino core esp32 3.x (ESP-IDF 5.x): API watchdog berbasis struct config.
  esp_task_wdt_config_t cfg = {};
  cfg.timeout_ms = WDT_TIMEOUT_MS;
  cfg.idle_core_mask = 0;
  cfg.trigger_panic = true;
  esp_err_t err = esp_task_wdt_init(&cfg);
  if (err == ESP_ERR_INVALID_STATE) {
    esp_task_wdt_reconfigure(&cfg);
    err = ESP_OK;
  }
  if (err == ESP_OK) {
    esp_task_wdt_add(NULL);
  }
}

void watchdogFeed() {
  esp_task_wdt_reset();
}

}  // namespace safety
