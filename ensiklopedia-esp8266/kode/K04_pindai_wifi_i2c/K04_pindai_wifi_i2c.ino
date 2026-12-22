// K04 - Memindai jaringan WiFi 2,4 GHz dan alamat perangkat I2C (SDA=D2, SCL=D1).
#include <ESP8266WiFi.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  Wire.begin(D2, D1);
}

void loop() {
  int n = WiFi.scanNetworks();
  Serial.printf("\n%d jaringan ditemukan\n", n);
  for (int i = 0; i < n; i++) {
    Serial.printf("%4d dBm  kanal %2d  %s\n", WiFi.RSSI(i), WiFi.channel(i), WiFi.SSID(i).c_str());
  }
  WiFi.scanDelete();

  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) Serial.printf("I2C ditemukan di 0x%02X\n", a);
  }
  delay(10000);
}
