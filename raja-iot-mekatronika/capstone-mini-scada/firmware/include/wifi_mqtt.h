#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <functional>

class WifiMqtt {
 public:
  using CommandHandler = std::function<void(const String& action)>;
  using ConnectedHandler = std::function<void()>;

  void begin(const CommandHandler& onCommand, const ConnectedHandler& onConnected);
  void loop();
  bool mqttConnected();
  bool wifiConnected() const;
  bool publish(const char* topic, const String& payload, bool retained);
  int rssi() const;
  String ip() const;

 private:
  WiFiClient net_;
  PubSubClient mqtt_{net_};
  CommandHandler onCommand_;
  ConnectedHandler onConnected_;
  String clientId_;
  unsigned long nextWifiAttemptMs_ = 0;
  unsigned long wifiBackoffMs_ = 2000;
  unsigned long nextMqttAttemptMs_ = 0;
  unsigned long mqttBackoffMs_ = 1000;
  bool ntpStarted_ = false;

  static WifiMqtt* instance_;
  static void mqttCallback(char* topic, uint8_t* payload, unsigned int length);
  void ensureWifi(unsigned long now);
  void ensureMqtt(unsigned long now);
};
