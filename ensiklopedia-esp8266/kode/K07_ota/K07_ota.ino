// K07 - Update program lewat WiFi (OTA). Unggah pertama tetap lewat USB.
#include <ESP8266WiFi.h>
#include <ArduinoOTA.h>

const char* SSID_WIFI = "NAMA_WIFI";
const char* PASS_WIFI = "PASSWORD_WIFI";

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID_WIFI, PASS_WIFI);
  if (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.println("WiFi gagal, coba lagi");
    delay(5000);
    ESP.restart();
  }
  ArduinoOTA.setHostname("esp-ota");
  ArduinoOTA.setPassword("GANTI_PASSWORD_OTA");  // jangan dikosongkan
  ArduinoOTA.onStart([]() { Serial.println("OTA mulai"); });
  ArduinoOTA.onEnd([]() { Serial.println("\nOTA selesai"); });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("OTA galat %u\n", e); });
  ArduinoOTA.begin();
  Serial.println(WiFi.localIP());
}

void loop() {
  ArduinoOTA.handle();   // harus sering dipanggil; hindari delay() panjang
}
