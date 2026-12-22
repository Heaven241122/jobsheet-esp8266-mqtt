// K08 - Tidur 60 detik, hitungan bangun disimpan di RTC memory.
// Pasang jumper D0 (GPIO16) ke RST SETELAH unggah selesai.
struct DataRtc {
  uint32_t tanda;
  uint32_t hitungan;
};
const uint32_t TANDA = 0xE5B8266A;   // penanda bahwa isi RTC memory sah
const uint32_t BLOK = 64;            // satuan 4 byte; blok 0-31 dipakai proses OTA

void setup() {
  Serial.begin(115200);
  DataRtc d;
  if (!ESP.rtcUserMemoryRead(BLOK, (uint32_t*)&d, sizeof(d)) || d.tanda != TANDA) {            // baru dicolok listrik: isi masih acak
    d.tanda = TANDA;
    d.hitungan = 0;
  }
  d.hitungan++;
  ESP.rtcUserMemoryWrite(BLOK, (uint32_t*)&d, sizeof(d));

  Serial.printf("\nBangun ke-%u, sebab: %s\n", d.hitungan, ESP.getResetReason().c_str());
  // ... baca sensor dan kirim data di sini ...
  Serial.flush();
  ESP.deepSleep(60e6);               // mikrodetik
}

void loop() {}                       // tidak pernah tercapai
