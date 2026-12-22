// K09 - Pengirim ESP-NOW: data antar-ESP tanpa router.
#include <ESP8266WiFi.h>
#include <espnow.h>

uint8_t macPenerima[] = {0x24, 0x6F, 0x28, 0x00, 0x00, 0x00};  // ganti: lihat Serial K10
const uint8_t KANAL = 1;

struct Paket {           // harus sama persis dengan penerima, maksimal 250 byte
  uint16_t idNode;
  float suhu;
  uint32_t urutan;
} paket;

void sesudahKirim(uint8_t* mac, uint8_t status) {
  Serial.println(status == 0 ? "Terkirim" : "Gagal");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(KANAL);
  if (esp_now_init() != 0) { Serial.println("ESP-NOW gagal"); return; }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(sesudahKirim);
  esp_now_add_peer(macPenerima, ESP_NOW_ROLE_SLAVE, KANAL, NULL, 0);
}

void loop() {
  paket.idNode = 1;
  paket.suhu = 27.5;     // ganti dengan bacaan sensor
  paket.urutan++;
  esp_now_send(macPenerima, (uint8_t*)&paket, sizeof(paket));
  delay(2000);
}
