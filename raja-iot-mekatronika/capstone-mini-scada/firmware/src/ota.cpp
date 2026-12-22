#include "ota.h"

#include <Arduino.h>
#include <ArduinoOTA.h>

#include "secrets.h"
#include "safety.h"

namespace ota {

namespace {
bool configured_ = false;
bool started_ = false;

void configureOnce() {
  if (configured_) return;
  configured_ = true;
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([]() {
    safety::watchdogFeed();
    Serial.println("[ota] mulai update");
  });
  ArduinoOTA.onEnd([]() {
    safety::watchdogFeed();
    Serial.println("[ota] selesai, reboot");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    safety::watchdogFeed();
    if (total > 0 && (progress % (total / 10 + 1)) == 0) {
      Serial.printf("[ota] %u%%\n", static_cast<unsigned>(progress * 100UL / total));
    }
  });
  ArduinoOTA.onError([](ota_error_t error) {
    safety::watchdogFeed();
    Serial.printf("[ota] error %u\n", static_cast<unsigned>(error));
  });
}
}  // namespace

void begin() {
  configureOnce();
}

void handle(bool allowed) {
  configureOnce();
  if (allowed && !started_) {
    ArduinoOTA.begin();
    started_ = true;
    Serial.println("[ota] layanan aktif (motor mati, state IDLE/ESTOP)");
  } else if (!allowed && started_) {
    ArduinoOTA.end();
    started_ = false;
    Serial.println("[ota] layanan dimatikan (state RUN/FAULT)");
  }
  if (allowed && started_) {
    ArduinoOTA.handle();
  }
}

bool running() {
  return started_;
}

}  // namespace ota
