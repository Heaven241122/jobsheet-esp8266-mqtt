# 08 · Firmware & Perangkat Lunak Tertanam (*Embedded Software*)

## Ringkasan
Perangkat IoT hanya sebaik *firmware*-nya. Sensor dan radio terbaik akan sia-sia jika program di dalam mikrokontroler macet saat Wi-Fi putus, kehabisan memori setelah tiga hari, atau tidak bisa diperbarui dari jauh. Bab ini membahas pilihan *toolchain* dan bahasa, perbedaan *bare-metal* dan RTOS, pola desain firmware yang andal (non-blocking, *state machine*, *watchdog*, *auto-reconnect*), manajemen memori, penyimpanan konfigurasi, teknik hemat daya dari sisi perangkat lunak, serta cara menguji dan men-*debug*. Contoh utamanya ESP8266/ESP32 karena itu yang dipakai di praktik SMK.

---

## 1. Posisi firmware dalam sistem IoT

```
[Sensor/aktuator] ⇄ [FIRMWARE di MCU] ⇄ [Radio/jaringan] ⇄ [Broker/Cloud] ⇄ [Dashboard/Aplikasi]
                       │
                       ├─ membaca & menyaring data sensor
                       ├─ mengendalikan aktuator (aman saat gagal)
                       ├─ menjaga koneksi (Wi-Fi, MQTT, TLS)
                       ├─ menyimpan konfigurasi & data sementara
                       └─ menerima pembaruan (OTA)
```

Firmware bekerja dengan batasan yang tidak ada di komputer biasa:
- **RAM kecil**: ESP8266 ±80 KB untuk data pengguna (tipikal tersisa 40–50 KB setelah Wi-Fi aktif); ESP32 klasik 520 KB SRAM internal (±320 KB di antaranya DRAM untuk data/heap, sebagian dipakai Wi-Fi/BT), beberapa modul ditambah PSRAM 2–8 MB.
- **Tidak ada layar/operator**: perangkat harus pulih sendiri dari kesalahan.
- **Berjalan berbulan-bulan tanpa restart**: kebocoran memori sekecil apa pun akan menumpuk.
- **Interaksi dengan dunia fisik**: bug bisa menyalakan pompa atau pemanas tanpa henti.

---

## 2. Toolchain dan bahasa pemrograman

| Pilihan | Bahasa | Kelebihan | Kekurangan | Cocok untuk |
|---|---|---|---|---|
| **Arduino IDE / Arduino core** | C++ (dengan pustaka Arduino) | Mudah, pustaka melimpah, banyak tutorial | Kontrol terbatas, manajemen proyek besar kurang rapi | Pemula, praktik SMK |
| **PlatformIO** (VS Code) | C++ (Arduino atau ESP-IDF) | Manajemen pustaka & versi per proyek, multi-board, unit test | Perlu belajar sedikit konfigurasi `platformio.ini` | Proyek tim, menengah |
| **ESP-IDF** (resmi Espressif) | C/C++ | Akses penuh fitur ESP32: FreeRTOS, secure boot, flash encryption, partisi OTA | Kurva belajar lebih curam | Produk, tingkat lanjut |
| **MicroPython / CircuitPython** | Python | Cepat mencoba (REPL), mudah dibaca | Lebih lambat & boros RAM, kontrol waktu nyata terbatas | Belajar konsep, prototipe cepat |
| **Zephyr RTOS** | C | RTOS vendor-netral (Linux Foundation), dukungan banyak chip (nRF, STM32, ESP32) | Kompleks untuk pemula | Produk multi-platform |
| **Rust (esp-rs, Embassy)** | Rust | Keamanan memori saat kompilasi | Ekosistem masih berkembang | Tingkat lanjut |
| **Bahasa blok (Blockly, mBlock)** | Visual | Sangat ramah pemula | Tidak untuk sistem serius | Pengenalan awal |

Saran jalur belajar: **Arduino IDE → PlatformIO → ESP-IDF/FreeRTOS**. MicroPython bagus untuk eksperimen cepat, tetapi kuasai C/C++ untuk memahami batasan memori dan waktu.

---

## 3. Bare-metal vs RTOS

**Bare-metal (super-loop)**: satu `loop()` berjalan berulang, semua tugas dipanggil bergiliran. Ini model dasar Arduino.

```cpp
void loop() {
  bacaSensor();      // harus cepat
  urusMqtt();        // harus cepat
  perbaruiLed();     // harus cepat
}
```

**RTOS (*Real-Time Operating System*)**: beberapa *task* berjalan "bersamaan" dengan prioritas masing-masing; ada penjadwal (*scheduler*), antrean (*queue*), *semaphore*, dan *mutex*.

| Aspek | Bare-metal | RTOS (mis. FreeRTOS) |
|---|---|---|
| Kerumitan | Rendah | Sedang–tinggi |
| Respons waktu nyata | Tergantung tugas terlama di loop | Terjamin per prioritas |
| Memori | Hemat | Tiap task butuh *stack* sendiri |
| Risiko khas | Satu fungsi lambat memblokir semua | *Race condition*, *deadlock*, *stack overflow* |
| Contoh | ESP8266 Arduino, AVR | ESP32 (ESP-IDF & Arduino-ESP32 sudah berjalan di atas FreeRTOS), Zephyr |

Catatan penting: di **ESP32**, sketsa Arduino sebenarnya sudah berjalan sebagai satu task FreeRTOS (`loopTask`), dan tumpukan Wi-Fi berjalan di task lain. Karena itu `xTaskCreatePinnedToCore()` bisa langsung dipakai. ESP32 dual-core (ESP32 klasik, S3) bisa menempatkan task di core 0 atau 1; varian single-core (C3, C6, S2) tidak.

Contoh pola RTOS sederhana: satu task membaca sensor dan mengirim ke antrean, satu task lain mengirim ke MQTT.

```cpp
QueueHandle_t antrean;

void taskSensor(void *) {
  for (;;) {
    float suhu = bacaSuhu();
    xQueueSend(antrean, &suhu, 0);           // tidak menunggu bila penuh
    vTaskDelay(pdMS_TO_TICKS(2000));         // tidur 2 detik, CPU dipakai task lain
  }
}

void taskKirim(void *) {
  float suhu;
  for (;;) {
    if (xQueueReceive(antrean, &suhu, portMAX_DELAY)) kirimMqtt(suhu);
  }
}

void setup() {
  antrean = xQueueCreate(10, sizeof(float));
  xTaskCreate(taskSensor, "sensor", 3072, nullptr, 2, nullptr);
  xTaskCreate(taskKirim,  "kirim",  6144, nullptr, 1, nullptr);
}
void loop() { vTaskDelay(portMAX_DELAY); }
```

---

## 4. Pola firmware yang andal

### 4.1 Non-blocking: hindari `delay()` panjang
`delay(5000)` membuat kode aplikasi berhenti selama 5 detik: tombol tidak terbaca, `mqtt.loop()` tidak dipanggil sehingga sesi MQTT bisa putus karena *keep-alive*, dan perintah dari dashboard terlambat. (Di ESP8266, `delay()` sendiri tetap memanggil `yield()` sehingga tidak memicu *watchdog*. Yang memicu *watchdog reset* adalah *busy loop* panjang tanpa `yield()`/`delay()`, misalnya `while (!siap) {}`.) Gunakan pola `millis()`:

```cpp
unsigned long terakhir = 0;
const unsigned long JEDA = 5000;

void loop() {
  mqtt.loop();                                   // selalu dilayani
  if (millis() - terakhir >= JEDA) {             // aman terhadap overflow millis()
    terakhir = millis();
    kirimData();
  }
}
```
Bentuk `millis() - terakhir >= JEDA` tetap benar saat `millis()` kembali ke nol setelah ±49,7 hari, sedangkan `millis() >= terakhir + JEDA` tidak.

### 4.2 State machine
Perangkat IoT punya "keadaan": belum terkoneksi Wi-Fi, terkoneksi Wi-Fi tapi belum MQTT, normal, mode konfigurasi, mode OTA, galat. Menuliskannya sebagai *finite state machine* membuat perilaku jelas dan mudah diuji.

```mermaid
stateDiagram-v2
  [*] --> SambungWiFi
  SambungWiFi --> SambungMQTT: WiFi OK
  SambungWiFi --> ModeKonfigurasi: gagal > 60 dtk
  SambungMQTT --> Normal: MQTT OK
  SambungMQTT --> SambungWiFi: WiFi putus
  Normal --> SambungMQTT: MQTT putus
  Normal --> SambungWiFi: WiFi putus
  ModeKonfigurasi --> SambungWiFi: SSID baru disimpan
```

### 4.3 Auto-reconnect dengan *backoff*
Jangan mencoba menyambung ulang setiap 10 ms; itu membebani broker dan menguras baterai. Gunakan jeda yang membesar (1 s, 2 s, 4 s … maks 60 s) ditambah sedikit acak (*jitter*) supaya ratusan perangkat yang mati listrik bersamaan tidak menyerbu broker pada detik yang sama.

### 4.4 Watchdog timer
*Watchdog* adalah penghitung perangkat keras yang me-*reset* MCU bila program tidak "melapor" dalam waktu tertentu. Ini jaring pengaman terakhir terhadap macet.
- ESP8266: punya software WDT (±3 detik) dan hardware WDT (±8 detik); `yield()`/`delay()` memberi kesempatan sistem.
- ESP32 (ESP-IDF): *Task Watchdog Timer* (TWDT) memantau task, *Interrupt WDT* memantau interupsi. Daftarkan task penting dengan `esp_task_wdt_add()` lalu panggil `esp_task_wdt_reset()` secara berkala.
- Prinsip: beri makan watchdog **hanya** di titik yang membuktikan program sehat (mis. setelah satu siklus loop lengkap), jangan di dalam interupsi timer yang tetap jalan walau program utama macet.

### 4.5 Gagal dengan aman (*fail-safe*)
Tentukan keadaan aman aktuator bila komunikasi hilang: pompa mati setelah 10 menit tanpa perintah, pemanas mati jika sensor suhu tidak terbaca, relay kembali ke posisi aman saat *boot*. Jangan pernah membiarkan aktuator berbahaya hanya bergantung pada perintah "OFF" dari cloud.

### 4.6 Penanganan sensor yang gagal
Periksa nilai tidak wajar (`NaN`, -127 °C dari DS18B20 yang terlepas, 85 °C nilai awal DS18B20), batasi rentang, lakukan *retry*, dan laporkan status sensor ke server, bukan sekadar mengirim angka palsu.

---

## 5. Manajemen memori

| Masalah | Gejala | Pencegahan |
|---|---|---|
| **Fragmentasi heap** | Setelah berhari-hari, alokasi gagal walau "free heap" masih cukup | Hindari `String` Arduino yang sering disambung di loop; pakai `char[]` berukuran tetap, `snprintf`, `reserve()` |
| **Stack overflow** | Reset acak, pesan "Stack canary watchpoint triggered" (ESP32) | Beri ukuran stack task yang cukup; cek `uxTaskGetStackHighWaterMark()` |
| **Kebocoran memori** | Free heap turun terus | Setiap `malloc/new` punya pasangan `free/delete`; pantau `ESP.getFreeHeap()` dan kirim sebagai telemetri |
| **Buffer overflow** | Data rusak, celah keamanan | Selalu batasi panjang (`strncpy`, `snprintf`), validasi panjang payload MQTT |
| **Literal string memenuhi RAM (ESP8266)** | RAM habis | Gunakan makro `F("teks")` / `PROGMEM` |

Kebiasaan baik: kirim `free_heap`, `min_free_heap`, `uptime`, `rssi`, dan alasan reset terakhir (`esp_reset_reason()` / `ESP.getResetReason()`) sebagai telemetri berkala. Data ini sangat membantu mendiagnosis perangkat di lapangan.

---

## 6. Penyimpanan data di perangkat

| Media | Contoh API | Kegunaan | Catatan |
|---|---|---|---|
| **NVS** (ESP32) | `Preferences` (Arduino), `nvs_*` (IDF) | Konfigurasi: SSID, token, kalibrasi | Pasangan kunci-nilai, sudah menerapkan *wear leveling* |
| **EEPROM emulasi** (ESP8266) | `EEPROM.begin/commit` | Konfigurasi kecil | Sebenarnya sektor flash; jangan `commit()` tiap detik |
| **Sistem berkas** | LittleFS (SPIFFS sudah usang) | File HTML, sertifikat, *log*, antrean data offline | Cocok untuk *store-and-forward* |
| **RTC memory** | `RTC_DATA_ATTR` (ESP32), `ESP.rtcUserMemory*` (ESP8266) | Data bertahan saat *deep sleep* | Hilang bila catu daya diputus |
| **Kartu microSD** | SD/SdFat | Logging volume besar | Tambah konsumsi daya |

Flash punya batas siklus tulis (tipikal puluhan ribu hingga ±100 ribu siklus per sektor). Menulis log setiap detik ke sektor yang sama dapat merusak flash dalam hitungan minggu–bulan. Kumpulkan dulu di RAM, tulis berkala.

Jangan menanam (*hard-code*) password Wi-Fi atau token di kode sumber yang di-*commit* ke GitHub. Gunakan file konfigurasi terpisah yang di-*ignore*, atau mekanisme provisioning (lihat §8).

---

## 7. Hemat daya dari sisi perangkat lunak

Perangkat keras menentukan batas bawah konsumsi (bab 02), tetapi firmware menentukan berapa lama perangkat berada di mode boros.

| Mode ESP32 (tipikal, tergantung modul & papan) | Arus | Yang tetap hidup |
|---|---|---|
| Aktif + Wi-Fi mengirim | 120–240 mA (puncak lebih tinggi) | Semua |
| Modem sleep | ±20–30 mA | CPU, radio dimatikan di antara *beacon* |
| Light sleep | ±0,8 mA | RAM dipertahankan, cepat bangun |
| Deep sleep | ±10–150 µA (chip ±10 µA; papan pengembangan sering jauh lebih tinggi karena regulator & LED) | RTC, ULP, memori RTC |

Strategi:
1. **Bangun → ukur → kirim → tidur**, secepat mungkin. Sambungan Wi-Fi + TLS bisa memakan 1–3 detik; itu porsi energi terbesar.
2. Percepat koneksi: IP statis, simpan BSSID & kanal access point, gunakan sesi MQTT persisten.
3. **Kumpulkan beberapa pengukuran** di memori RTC, kirim sekaligus (mis. ukur tiap 5 menit, kirim tiap 30 menit).
4. Pertimbangkan radio yang lebih cocok (BLE, LoRa, ESP-NOW) bila Wi-Fi terlalu boros.
5. Matikan sensor lewat pin/transistor saat tidur.

Contoh estimasi: baterai 2.000 mAh, perangkat aktif 3 detik pada 150 mA tiap 10 menit, tidur 20 µA.
Rata-rata ≈ (3 × 150 + 597 × 0,02) / 600 ≈ 0,77 mA → ±2.600 jam ≈ **108 hari** (sebelum memperhitungkan *self-discharge* dan efisiensi regulator, jadi realistisnya lebih pendek).

ESP8266 bangun dari deep sleep dengan me-reset dirinya; pin **GPIO16 harus disambung ke RST** agar timer bisa membangunkannya.

---

## 8. Konfigurasi & provisioning di sisi perangkat

Cara memasukkan SSID/password dan identitas perangkat tanpa mengubah kode:
- **Captive portal / mode AP**: perangkat menjadi access point sementara, pengguna mengisi form (pustaka WiFiManager).
- **BLE provisioning** atau **SoftAP provisioning** (komponen `wifi_provisioning` ESP-IDF): ponsel mengirim kredensial. Ini cara yang kini disarankan Espressif.
- **SmartConfig / ESP-Touch**: cara lama (*legacy*) lewat paket broadcast/multicast, sering gagal di router modern (isolasi klien, *band steering*).
- **Improv Wi-Fi** (via serial/BLE, dipakai ESPHome).
- **Provisioning pabrik**: identitas unik & sertifikat ditulis saat produksi.

Gunakan ID unik dari MAC address (`ESP.getChipId()` / `ESP.getEfuseMac()`) sebagai *client ID* MQTT, sehingga dua perangkat tidak saling menendang dari broker karena memakai client ID yang sama (kesalahan yang sangat umum di praktik kelas).

Detail provisioning massal dan manajemen armada dibahas di bab 09.

---

## 9. OTA dari sisi firmware

Garis besar (rollout dibahas di bab 05, aspek kriptografis di bab 06):
- Flash dibagi ke **partisi aplikasi ganda** (`ota_0`, `ota_1`) + `otadata`. Firmware baru ditulis ke partisi yang tidak aktif, lalu *bootloader* diarahkan ke sana.
- **Rollback**: ESP-IDF mendukung `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`. Firmware baru harus memanggil `esp_ota_mark_app_valid_cancel_rollback()` setelah lulus uji diri (mis. berhasil konek MQTT); jika ia crash sebelum itu, bootloader kembali ke versi lama.
- Ukuran firmware tidak boleh melebihi ukuran satu partisi OTA. Pada ESP8266 1 MB/4 MB, pilih *flash layout* yang menyisakan ruang OTA.
- Selalu sertakan nomor versi firmware di telemetri.
- Di Arduino: `ArduinoOTA` (dari IDE di jaringan lokal), `HTTPUpdate` / `ESPhttpUpdate` (unduh dari server).

---

## 10. Pengujian dan debugging

| Alat/teknik | Kegunaan |
|---|---|
| **Serial monitor & log berlevel** | `ESP_LOGE/W/I/D` (IDF), makro `DEBUG_PRINT` yang bisa dimatikan |
| **Decoder exception/backtrace** | ESP Exception Decoder (Arduino), `idf.py monitor` otomatis menerjemahkan alamat ke baris kode |
| **Core dump** (ESP32) | Simpan keadaan saat crash ke flash, analisis kemudian |
| **JTAG/SWD** | *Breakpoint* dan langkah per baris; ESP32-C3/S3/C6 punya USB-JTAG bawaan |
| **Logic analyzer** (murah 8 kanal 24 MHz) | Melihat sinyal I2C/SPI/UART yang salah |
| **Multimeter / power profiler** | Mengukur arus deep sleep sebenarnya |
| **Unit test** | PlatformIO `pio test` (Unity), uji logika di PC tanpa perangkat |
| **Simulator** | Wokwi (keluarga ESP32, Arduino, RP2040, STM32 di browser; Wi-Fi & MQTT pada ESP32; ESP8266 tidak didukung resmi), Tinkercad Circuits (Arduino Uno) |
| **Hardware-in-the-loop (HIL)** | Rig uji otomatis untuk produk |
| **Uji ketahanan** | Cabut Wi-Fi, matikan broker, putus listrik berkali-kali, jalankan 72 jam sambil memantau heap |

Daftar periksa sebelum perangkat dipasang:
1. Wi-Fi/broker dimatikan 10 menit lalu dihidupkan: perangkat pulih sendiri?
2. Catu daya diputus mendadak saat menulis konfigurasi: konfigurasi tidak rusak?
3. Sensor dicabut: firmware tidak macet dan melaporkan galat?
4. Heap stabil setelah 24–72 jam?
5. Aktuator kembali ke keadaan aman saat reset?
6. Versi firmware & alasan reset terkirim?

---

## 11. Struktur proyek yang rapi

```
proyek-sensor/
├─ platformio.ini
├─ include/
│  └─ konfigurasi.h        # pin, interval, topik MQTT
├─ src/
│  ├─ main.cpp             # setup() & state machine
│  ├─ jaringan.cpp/.h      # Wi-Fi + MQTT + reconnect
│  ├─ sensor.cpp/.h        # pembacaan & validasi sensor
│  └─ aktuator.cpp/.h      # kendali + fail-safe
├─ data/                   # file LittleFS (halaman web, sertifikat CA)
├─ test/                   # unit test
└─ rahasia.h.example       # contoh; rahasia.h asli masuk .gitignore
```

Gunakan *version control* (Git) sejak awal, tulis nomor versi di kode (`#define FW_VERSI "1.2.0"`), dan catat perubahan.

---

## 12. Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

- **Latihan 1 – non-blocking**: ubah sketsa blink + kirim MQTT yang memakai `delay()` menjadi berbasis `millis()`; buktikan tombol tetap responsif.
- **Latihan 2 – client ID unik**: satu kelas memakai satu broker; minta siswa mengamati apa yang terjadi bila dua ESP memakai client ID sama, lalu perbaiki dengan MAC address.
- **Latihan 3 – LWT & status**: set *Last Will* `status = offline` (retained), kirim `online` saat tersambung, tampilkan di Node-RED.
- **Latihan 4 – telemetri kesehatan**: kirim `uptime`, `rssi`, `free_heap`, `reset_reason` tiap menit, buat grafik di Node-RED/Grafana, biarkan menyala semalam.
- **Latihan 5 – deep sleep**: sensor suhu bertenaga baterai, ukur arus tidur dengan multimeter dan hitung estimasi umur baterai seperti §7.
- **Latihan 6 – OTA**: perbarui firmware lewat ArduinoOTA tanpa kabel USB.
- Tidak punya alat cukup? Latihan 1–4 bisa dicoba di **Wokwi** memakai ESP32 (Wokwi tidak mendukung ESP8266).

---

## Rangkuman poin
- Pilih toolchain sesuai tahap: Arduino untuk mulai, PlatformIO untuk proyek rapi, ESP-IDF untuk produk.
- ESP32 sudah berjalan di atas FreeRTOS; pahami task, queue, dan prioritas.
- Hindari `delay()` panjang; gunakan `millis()`, state machine, dan reconnect dengan backoff + jitter.
- Watchdog dan desain *fail-safe* adalah kewajiban untuk perangkat yang mengendalikan benda fisik.
- Pantau heap, stack, RSSI, dan alasan reset sebagai telemetri.
- Flash punya batas siklus tulis; tulis konfigurasi/log secara bijak.
- Hemat daya terutama ditentukan oleh berapa lama radio menyala.
- OTA butuh partisi ganda dan mekanisme rollback.
- Uji ketahanan (putus jaringan, putus listrik, uji 72 jam) sebelum dipasang di lapangan.

## Sumber rujukan
- Espressif, *ESP-IDF Programming Guide* (bagian FreeRTOS, Watchdogs, Sleep Modes, OTA, NVS, Provisioning).
- Espressif, *ESP32 Series Datasheet* dan *ESP8266EX Datasheet* (angka arus tipikal).
- Dokumentasi *Arduino core for ESP8266* dan *Arduino-ESP32*.
- FreeRTOS, *Mastering the FreeRTOS Real Time Kernel* (panduan resmi).
- Dokumentasi PlatformIO (Unit Testing, Library Management).
- Dokumentasi Zephyr Project.
- Dokumentasi Wokwi Simulator.
- Elecia White, *Making Embedded Systems* (O'Reilly).
