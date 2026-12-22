// K01 - Menampilkan identitas dan kondisi chip ESP8266.
#include <ESP8266WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.printf("Chip ID        : %08X\n", ESP.getChipId());
  Serial.printf("Frekuensi CPU  : %u MHz\n", ESP.getCpuFreqMHz());
  Serial.printf("Flash asli     : %u KB\n", ESP.getFlashChipRealSize() / 1024);
  Serial.printf("Flash di IDE   : %u KB\n", ESP.getFlashChipSize() / 1024);
  Serial.printf("Ukuran sketch  : %u KB\n", ESP.getSketchSize() / 1024);
  Serial.printf("Ruang OTA      : %u KB\n", ESP.getFreeSketchSpace() / 1024);
  Serial.printf("Versi SDK/core : %s / %s\n", ESP.getSdkVersion(), ESP.getCoreVersion().c_str());
  Serial.printf("Sebab reset    : %s\n", ESP.getResetReason().c_str());
  Serial.printf("MAC            : %s\n", WiFi.macAddress().c_str());
}

void loop() {
  Serial.printf("Heap bebas %u B | blok terbesar %u B | fragmentasi %u%%\n",
                ESP.getFreeHeap(), ESP.getMaxFreeBlockSize(), ESP.getHeapFragmentation());
  delay(5000);
}
