// K11 - HTTPS dengan verifikasi sertifikat (BearSSL). Jam harus benar lebih dulu.
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <time.h>

const char* SSID_WIFI = "NAMA_WIFI";
const char* PASS_WIFI = "PASSWORD_WIFI";
const char* URL = "https://contoh.server-anda.id/api";

// Tempel sertifikat root CA (format PEM) milik server tujuan di sini.
const char ROOT_CA[] PROGMEM = R"PEM(-----BEGIN CERTIFICATE-----
TEMPEL_ISI_SERTIFIKAT_DI_SINI
-----END CERTIFICATE-----)PEM";

// Tunggu WiFi paling lama 20 detik; bila gagal, mulai ulang dan coba lagi.
void sambungWifi() {
  WiFi.begin(SSID_WIFI, PASS_WIFI);
  unsigned long mulai = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - mulai > 20000) {
      Serial.println("WiFi gagal, mulai ulang");
      delay(5000);
      ESP.restart();
    }
    delay(250);
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  sambungWifi();

  configTime("WIB-7", "id.pool.ntp.org", "pool.ntp.org");
  unsigned long mulai = millis();
  while (time(nullptr) < 1700000000) {   // tunggu jam NTP, maksimal 20 detik
    if (millis() - mulai > 20000) {
      Serial.println("NTP gagal, sertifikat tidak bisa diperiksa");
      return;
    }
    delay(250);
  }

  BearSSL::X509List ca(ROOT_CA);
  BearSSL::WiFiClientSecure tls;
  tls.setTrustAnchors(&ca);          // jangan pakai setInsecure() di produk jadi

  HTTPClient http;
  http.setTimeout(8000);
  if (http.begin(tls, URL)) {
    int kode = http.GET();
    Serial.printf("HTTP %d\n", kode);
    if (kode == HTTP_CODE_OK) Serial.println(http.getString());
    http.end();
  }
}

void loop() {}
