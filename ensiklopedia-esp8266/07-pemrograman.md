# 07. Pemrograman

## Pilihan cara memprogram

| Platform | Bahasa | Cocok untuk |
|---|---|---|
| **Arduino core** | C++ | Hampir semua orang; contoh dan pustaka terbanyak |
| PlatformIO | C++ | Arduino core dengan pengelolaan pustaka dan versi yang rapi |
| MicroPython | Python | Belajar cepat dan eksperimen interaktif; RAM lebih sempit |
| NodeMCU | Lua | Penggemar Lua |
| ESPHome | YAML | Rumah pintar dengan Home Assistant, hampir tanpa kode |
| Tasmota | Tanpa kode | Mengganti firmware sakelar/colokan pintar |
| WLED | Tanpa kode | Lampu LED WS2812 |
| ESP8266 RTOS SDK | C | Mendalami FreeRTOS; Espressif menyatakan seri V3.x sudah *End-of-Life* |
| Firmware AT | Perintah AT | ESP sebagai modem untuk mikrokontroler lain |

## Menyiapkan Arduino IDE

1. Buka **File → Preferences**, lalu isi *Additional Boards Manager URLs*:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
2. Buka **Boards Manager**, cari `esp8266`, pasang versi **3.1.2**.
3. Pilih papan **NodeMCU 1.0 (ESP-12E Module)** atau **LOLIN(WEMOS) D1 R2 & mini**.
4. Pilih port COM. Bila tidak muncul, pasang driver CP2102 atau CH340.
5. Unggah [`K01_info_chip`](kode/K01_info_chip/K01_info_chip.ino), lalu buka Serial Monitor 115200.

Menu yang perlu dikenali:

| Menu | Saran |
|---|---|
| Flash Size | `4MB (FS:2MB OTA:~1019KB)` bila memakai LittleFS |
| CPU Frequency | 80 MHz; naikkan ke 160 MHz untuk TLS |
| Erase Flash | `All Flash Contents` bila perilaku alat aneh setelah ganti program |
| Upload Speed | Turunkan ke 115200 bila unggah sering gagal |

## Pola pikir utama: jangan memblokir

```cpp
// Buruk: selama 10 detik tombol, web server, dan MQTT terabaikan
delay(10000);
kirimData();

// Baik: cek apakah sudah waktunya, lalu lanjut
if (millis() - tKirim >= 10000) {
  tKirim = millis();
  kirimData();
}
```

`millis()` kembali ke 0 setelah sekitar 49,7 hari. Bentuk pengurangan `millis() - tKirim` di atas tetap benar saat itu terjadi, sedangkan `millis() > tBerikutnya` tidak.

`delay()` memang memberi giliran pada WiFi, tetapi menghentikan program kamu sendiri. Contoh: [`K02_kedip_tanpa_delay`](kode/K02_kedip_tanpa_delay/K02_kedip_tanpa_delay.ino).

### State machine

Untuk alat yang punya tahapan, tulis keadaannya dengan jelas:

```cpp
enum Keadaan { DIAM, MENGISI, PENUH, GANGGUAN };
Keadaan k = DIAM;

void loop() {
  switch (k) {
    case DIAM:     if (levelRendah()) { pompa(true);  k = MENGISI; tMulai = millis(); } break;
    case MENGISI:  if (levelTinggi()) { pompa(false); k = PENUH; }
                   else if (millis() - tMulai > 600000UL) { pompa(false); k = GANGGUAN; } break;
    case PENUH:    if (!levelTinggi()) k = DIAM; break;
    case GANGGUAN: /* tunggu tombol reset manual */ break;
  }
}
```

Perhatikan batas waktu pada `MENGISI`: bila sensor rusak, pompa tetap berhenti.

## Menghemat RAM

| Kebiasaan | Alasan |
|---|---|
| `Serial.println(F("teks"))` | Teks tetap di flash |
| `const char x[] PROGMEM` untuk halaman HTML | Sama |
| `snprintf()` ke `char buf[]`, bukan `String + String` | Mencegah heap terpecah-pecah |
| `String s; s.reserve(200);` | Satu kali alokasi |
| Hindari larik besar di dalam fungsi | Stack hanya sekitar 4 KB |
| Pantau `ESP.getFreeHeap()` dan `ESP.getMaxFreeBlockSize()` | Kebocoran terlihat sebelum crash |

## Watchdog

Dua "anjing penjaga" me-reset chip bila program macet: watchdog software (sekitar 3 detik) dan hardware (sekitar 8 detik). Jangan dimatikan. Kalau reset karena watchdog, cari perulangan yang tidak punya `yield()` atau `delay()`.

## Membaca pesan crash

Pakai *ESP Exception Decoder*, lalu tempel *stack trace*-nya untuk mendapatkan nomor baris. Plugin aslinya untuk Arduino IDE 1.8; di IDE 2.x pasang ekstensi yang mendukung versi itu. Pakai hasil build yang sama dengan program di papan.

| Pesan | Dugaan pertama |
|---|---|
| `ISR not in IRAM!` | Fungsi interrupt lupa diberi `IRAM_ATTR` |
| `Exception (0)` | Instruksi ilegal; misalnya fungsi non-void tanpa `return` |
| `Exception (3)` | Galat baca/tulis memori; sering karena membaca data flash per byte tanpa fungsi `pgm_read` |
| `Exception (9)` | Alamat tidak selaras; akses 32-bit harus kelipatan 4 |
| `Exception (28)` / `(29)` | Pointer kosong atau rusak |
| `Soft WDT reset` | Perulangan terlalu lama tanpa `yield()` |
| `rst cause:4` | Watchdog hardware |

## Zona waktu Indonesia

| Zona | `configTime(...)` |
|---|---|
| WIB | `configTime("WIB-7", "id.pool.ntp.org");` |
| WITA | `configTime("WITA-8", "id.pool.ntp.org");` |
| WIT | `configTime("WIT-9", "id.pool.ntp.org");` |

Tandanya memang minus: format POSIX menulis selisih *menuju* UTC.

## Daftar contoh kode

Semua contoh sudah dikompilasi untuk `NodeMCU 1.0` dengan core 3.1.2. Contoh-contoh itu **belum diuji pada papan fisik**, jadi periksa rangkaian dan hasilnya saat praktik.

| Kode | Isi | Pustaka tambahan |
|---|---|---|
| [K01](kode/K01_info_chip/K01_info_chip.ino) | Info chip, flash, heap | - |
| [K02](kode/K02_kedip_tanpa_delay/K02_kedip_tanpa_delay.ino) | Multitugas dengan `millis()` | - |
| [K03](kode/K03_interrupt_tombol/K03_interrupt_tombol.ino) | Interrupt dan debounce | - |
| [K04](kode/K04_pindai_wifi_i2c/K04_pindai_wifi_i2c.ino) | Pemindai WiFi dan I2C | - |
| [K05](kode/K05_web_server_api/K05_web_server_api.ino) | Web server, API JSON, mDNS | - |
| [K06](kode/K06_mqtt_tangguh/K06_mqtt_tangguh.ino) | MQTT dengan Last Will | PubSubClient |
| [K07](kode/K07_ota/K07_ota.ino) | OTA berpassword | - |
| [K08](kode/K08_deep_sleep_rtc/K08_deep_sleep_rtc.ino) | Deep sleep dan RTC memory | - |
| [K09](kode/K09_espnow_kirim/K09_espnow_kirim.ino) / [K10](kode/K10_espnow_terima/K10_espnow_terima.ino) | ESP-NOW kirim / terima | - |
| [K11](kode/K11_https_get/K11_https_get.ino) | HTTPS dengan verifikasi | - |
| [K12](kode/K12_littlefs_config/K12_littlefs_config.ino) | Pengaturan di LittleFS | - |

---
[Daftar isi](README.md) | Lanjut: [08. Daya dan baterai](08-daya-baterai.md)
