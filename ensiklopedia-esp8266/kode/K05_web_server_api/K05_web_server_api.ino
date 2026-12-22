// K05 - Web server + API JSON + mDNS. Buka http://esp-lab.local atau alamat IP-nya.
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

const char* SSID_WIFI = "NAMA_WIFI";
const char* PASS_WIFI = "PASSWORD_WIFI";
const uint8_t PIN_LED = D1;
ESP8266WebServer server(80);

// Halaman disimpan di flash (PROGMEM) supaya tidak menghabiskan RAM.
const char HALAMAN[] PROGMEM = R"HTML(<!doctype html><html lang="id"><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>ESP Lab</title>
<body style="font-family:sans-serif;text-align:center"><h1>ESP Lab</h1>
<button onclick="ubah()">Ubah LED</button><pre id="s"></pre><script>
async function muat(){s.textContent=JSON.stringify(await(await fetch('/api/status')).json(),null,1)}
async function ubah(){await fetch('/api/led',{method:'POST'});muat()}
muat();setInterval(muat,3000)</script></body></html>)HTML";

void kirimStatus() {
  char buf[128];
  snprintf(buf, sizeof(buf), "{\"led\":%s,\"rssi\":%d,\"heap\":%u,\"uptime\":%lu}",
           digitalRead(PIN_LED) ? "true" : "false", WiFi.RSSI(), ESP.getFreeHeap(), millis() / 1000);
  server.send(200, "application/json", buf);
}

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
  pinMode(PIN_LED, OUTPUT);
  WiFi.mode(WIFI_STA);
  WiFi.hostname("esp-lab");
  sambungWifi();
  Serial.println(WiFi.localIP());
  MDNS.begin("esp-lab");
  MDNS.addService("http", "tcp", 80);

  server.on("/", []() { server.send_P(200, "text/html", HALAMAN); });
  server.on("/api/status", HTTP_GET, kirimStatus);
  server.on("/api/led", HTTP_POST, []() {
    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
    kirimStatus();
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Tidak ditemukan"); });
  server.begin();
}

void loop() {
  server.handleClient();
  MDNS.update();
}
