// K06 - MQTT dengan sambung ulang tanpa memblokir dan Last Will (status online/offline).
// Pustaka: PubSubClient
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

const char* SSID_WIFI = "NAMA_WIFI";
const char* PASS_WIFI = "PASSWORD_WIFI";
const char* BROKER    = "192.168.1.10";
const char* MQTT_USER = "esp";
const char* MQTT_PASS = "GANTI_PASSWORD";
const char* T_STATUS = "rumah/esp1/status";
const char* T_DATA   = "rumah/esp1/data";
const char* T_SET    = "rumah/esp1/led/set";
const uint8_t PIN_LED = D1;

WiFiClient tcp;
PubSubClient mqtt(tcp);
unsigned long tCoba = 0, tKirim = 0;

void pesanMasuk(char* topik, byte* isi, unsigned int n) {
  if (strcmp(topik, T_SET) != 0) return;
  if (n == 2 && memcmp(isi, "ON", 2) == 0) digitalWrite(PIN_LED, HIGH);
  if (n == 3 && memcmp(isi, "OFF", 3) == 0) digitalWrite(PIN_LED, LOW);
}

void jagaMqtt() {
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - tCoba < 5000) return;      // jangan membanjiri broker
  tCoba = millis();
  String id = "esp-" + String(ESP.getChipId(), HEX);  // ID harus unik
  if (mqtt.connect(id.c_str(), MQTT_USER, MQTT_PASS, T_STATUS, 1, true, "offline")) {
    mqtt.publish(T_STATUS, "online", true);
    mqtt.subscribe(T_SET, 1);
  } else {
    Serial.printf("MQTT gagal, kode %d\n", mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(SSID_WIFI, PASS_WIFI);
  tcp.setTimeout(2000);
  mqtt.setSocketTimeout(2);          // batas tunggu CONNACK/baca (bawaan 15 detik)
  mqtt.setServer(BROKER, 1883);
  mqtt.setCallback(pesanMasuk);
}

void loop() {
  jagaMqtt();
  mqtt.loop();
  if (mqtt.connected() && millis() - tKirim >= 10000) {
    tKirim = millis();
    char buf[64];
    snprintf(buf, sizeof(buf), "{\"rssi\":%d,\"heap\":%u}", WiFi.RSSI(), ESP.getFreeHeap());
    mqtt.publish(T_DATA, buf);
  }
}
