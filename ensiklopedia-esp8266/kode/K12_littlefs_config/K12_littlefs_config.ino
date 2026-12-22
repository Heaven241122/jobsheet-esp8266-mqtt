// K12 - Menyimpan pengaturan di LittleFS. Pilih Flash Size yang punya jatah FS.
#include <LittleFS.h>

int batasSuhu = 30;

bool muat() {
  File f = LittleFS.open("/config.txt", "r");
  if (!f) return false;
  int v = f.parseInt();
  f.close();
  if (v < 1 || v > 99) return false;
  batasSuhu = v;
  return true;
}

bool simpan() {
  File f = LittleFS.open("/config.txt", "w");
  if (!f) return false;
  f.println(batasSuhu);
  f.close();
  return true;
}

void setup() {
  Serial.begin(115200);
  if (!LittleFS.begin()) { Serial.println("LittleFS gagal"); return; }
  Serial.println(muat() ? "Pengaturan dimuat" : "Belum ada pengaturan, pakai bawaan");
  Serial.printf("Batas suhu = %d. Ketik angka 1-99 untuk mengubah.\n", batasSuhu);
}

void loop() {
  if (Serial.available()) {
    int v = Serial.parseInt();
    if (v >= 1 && v <= 99 && v != batasSuhu) {   // tulis hanya bila berubah
      batasSuhu = v;
      Serial.println(simpan() ? "Tersimpan" : "Gagal menyimpan");
    }
  }
}
