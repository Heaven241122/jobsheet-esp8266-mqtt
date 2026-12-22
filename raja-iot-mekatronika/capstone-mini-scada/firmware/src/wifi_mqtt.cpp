#include "wifi_mqtt.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "config.h"
#include "secrets.h"
#include "topics.h"

WifiMqtt* WifiMqtt::instance_ = nullptr;

void WifiMqtt::begin(const CommandHandler& onCommand, const ConnectedHandler& onConnected) {
  onCommand_ = onCommand;
  onConnected_ = onConnected;
  instance_ = this;

  uint64_t mac = ESP.getEfuseMac();
  char suffix[9];
  snprintf(suffix, sizeof(suffix), "%08x", static_cast<uint32_t>(mac));
  clientId_ = String("mini-pabrik-konveyor1-") + suffix;

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  nextWifiAttemptMs_ = millis() + 10000;

  mqtt_.setServer(MQTT_HOST, MQTT_PORT);
  mqtt_.setSocketTimeout(2);
  mqtt_.setCallback(mqttCallback);
  mqtt_.setBufferSize(768);
  nextMqttAttemptMs_ = 0;
  mqttBackoffMs_ = 1000;
}

void WifiMqtt::mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  if (!instance_) return;
  if (strcmp(topic, TOPIC_CMD) != 0) return;
  String message;
  message.reserve(length);
  for (unsigned int i = 0; i < length; ++i) message += static_cast<char>(payload[i]);
  if (instance_->onCommand_) instance_->onCommand_(message);
}

void WifiMqtt::ensureWifi(unsigned long now) {
  if (WiFi.status() == WL_CONNECTED) {
    wifiBackoffMs_ = 2000;
    if (!ntpStarted_) {
      configTime(0, 0, "pool.ntp.org", "time.google.com");
      ntpStarted_ = true;
    }
    return;
  }
  if (static_cast<long>(now - nextWifiAttemptMs_) < 0) return;
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  nextWifiAttemptMs_ = now + wifiBackoffMs_;
  wifiBackoffMs_ = min(wifiBackoffMs_ * 2, 30000UL);
}

void WifiMqtt::ensureMqtt(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt_.connected()) {
    mqtt_.loop();
    return;
  }
  if (static_cast<long>(now - nextMqttAttemptMs_) < 0) return;

  bool ok = mqtt_.connect(clientId_.c_str(), MQTT_USER, MQTT_PASS, TOPIC_STATUS, 1, true, "offline");
  if (ok) {
    mqttBackoffMs_ = 1000;
    publish(TOPIC_STATUS, "online", true);
    mqtt_.subscribe(TOPIC_CMD, 1);
    Serial.printf("[mqtt] terhubung sebagai %s\n", clientId_.c_str());
    if (onConnected_) onConnected_();
  } else {
    nextMqttAttemptMs_ = now + mqttBackoffMs_;
    mqttBackoffMs_ = min(mqttBackoffMs_ * 2, 30000UL);
    Serial.printf("[mqtt] connect gagal (state=%d), coba lagi %lu ms\n", mqtt_.state(), mqttBackoffMs_);
  }
}

void WifiMqtt::loop() {
  unsigned long now = millis();
  ensureWifi(now);
  ensureMqtt(now);
}

bool WifiMqtt::mqttConnected() {
  return mqtt_.connected();
}

bool WifiMqtt::wifiConnected() const {
  return WiFi.status() == WL_CONNECTED;
}

bool WifiMqtt::publish(const char* topic, const String& payload, bool retained) {
  if (!mqtt_.connected()) return false;
  return mqtt_.publish(topic, payload.c_str(), retained);
}

int WifiMqtt::rssi() const {
  return WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0;
}

String WifiMqtt::ip() const {
  return WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("");
}
