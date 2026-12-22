// K10 - Penerima ESP-NOW. Catat MAC yang tampil, lalu isikan di K09.
#include <ESP8266WiFi.h>
#include <espnow.h>

const uint8_t KANAL = 1;
struct Paket {
  uint16_t idNode;
  float suhu;
  uint32_t urutan;
};

volatile bool adaData = false;
Paket terakhir;

void saatTerima(uint8_t* mac, uint8_t* data, uint8_t n) {
  if (n != sizeof(Paket)) return;           // tolak paket yang bentuknya salah
  memcpy(&terakhir, data, sizeof(terakhir));
  adaData = true;
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(KANAL);
  Serial.printf("\nMAC penerima: %s\n", WiFi.macAddress().c_str());
  if (esp_now_init() != 0) { Serial.println("ESP-NOW gagal"); return; }
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(saatTerima);
}

void loop() {
  if (adaData) {
    Paket salinan;
    noInterrupts();
    memcpy(&salinan, &terakhir, sizeof(salinan));
    adaData = false;
    interrupts();
    Serial.printf("Node %u  suhu %.1f C  urutan %u\n", salinan.idNode, salinan.suhu, salinan.urutan);
  }
}
