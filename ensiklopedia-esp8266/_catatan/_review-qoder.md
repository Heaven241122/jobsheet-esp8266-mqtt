# Review kode oleh Qoder

Cakupan: K01–K12 (`kode/**/*.ino`, core esp8266 3.1.2, papan `nodemcuv2`) dan potongan kode di `04-pin-kelistrikan.md`, `05-kemampuan-periferal.md`, `07-pemrograman.md`. Semua temuan diverifikasi terhadap sumber core 3.1.2 di `Q:/acli/data/packages/esp8266/hardware/esp8266/3.1.2`.

## File .ino yang diubah (4)

1. **K06_mqtt_tangguh.ino** — pemakaian API salah: `tcp.setTimeout(2000)` hanya membatasi koneksi TCP; `PubSubClient` memakai `socketTimeout` bawaannya sendiri (15 detik) untuk menunggu CONNACK dan `readByte()`, sehingga sambung ulang tetap bisa memblokir `loop()` hingga 15 detik. Ditambah `mqtt.setSocketTimeout(2);` (detik) di `setup()`. Logika reconnect, LWT, subscribe QoS 1, dan publish retained sudah benar.
2. **K08_deep_sleep_rtc.ino** — `rtcUserMemoryRead()` mengembalikan `bool`; bila gagal, `d` tidak terinisialisasi lalu `d.tanda` dibaca (perilaku tak tentu). Pengecekan digabung: `if (!ESP.rtcUserMemoryRead(...) || d.tanda != TANDA)`. Offset `BLOK=64` sudah benar (satuan blok 4 byte = byte 256, aman dari 128 byte pertama yang dipakai OTA) dan `deepSleep(60e6)` benar (mikrodetik).
3. **K10_espnow_terima.ino** — race condition antara callback `saatTerima` dan `loop()`: struct `terakhir` (non-volatile) disalin di callback lalu dibaca di loop, bisa sobek (torn read) bila callback memotong di tengah `printf`. Sekarang loop menyalin `terakhir` ke variabel lokal dan membersihkan `adaData` di dalam `noInterrupts()/interrupts()`, lalu mencetak salinan. Callback tetap valid untuk SDK ESP-NOW.
4. **K12_littlefs_config.ino** — `muat()` menganggap berhasil walau `parseInt()` menghasilkan 0 (file kosong/rusak), sehingga `batasSuhu` menjadi 0 di luar rentang 1–99. Ditambah validasi `1..99`; nilai tidak sah memakai bawaan 30. `LittleFS.begin()` tanpa argumen sudah benar di core 3.1.2 (default `autoFormat=true`).

Hasil uji kompilasi (perintah tugas):
- K06_mqtt_tangguh: lolos (exit 0)
- K08_deep_sleep_rtc: lolos (exit 0)
- K10_espnow_terima: lolos (exit 0)
- K12_littlefs_config: lolos (exit 0)

## Sketch tanpa perubahan

- **K01** info chip: API benar, tidak ada bug.
- **K02** kedip tanpa delay: benar, LED aktif LOW ditangani.
- **K03** interrupt tombol: `ISR IRAM_ATTR`, `millis()` aman di ISR (IRAM_ATTR di core 3.1.2), variabel `volatile`, debounce 200 ms, baca 32-bit atomik di loop — benar.
- **K04** pindai WiFi/I2C: `Wire.begin(D2, D1)` sesuai SDA/SCL; `scanNetworks()` + `scanDelete()` benar. Minor: nilai gagal `scanNetworks()` (<0) tidak dibedakan (hanya mencetak -2).
- **K05** web server/API/mDNS: API benar (`send_P`, `MDNS.update()`, hostname sebelum `begin()`). Masalah hanya penantian WiFi tanpa batas waktu (lihat bagian laporan).
- **K07** OTA: urutan `setPassword`/`setHostname`/callback sebelum `begin()`, `ArduinoOTA.handle()` di loop, dan `waitForConnectResult()` sudah benar. Tidak ada bug nyata.
- **K09** ESP-NOW kirim: `wifi_set_channel(1)`, `add_peer` kanal 1, signature callback kirim benar. Tidak ada bug nyata.
- **K11** HTTPS GET: `ROOT_CA[] PROGMEM` dengan `X509List` benar (PEM PROGMEM didukung core), `HTTPClient::begin(tls, ...)` men-clone client yang berbagi `_ctx` sehingga trust anchor tetap terbawa, `setTimeout(8000)` diterapkan saat connect, `configTime("WIB-7", ...)` sintaks POSIX benar. Masalah: penantian WiFi dan NTP tanpa batas (laporan).

## Masalah yang hanya dilaporkan (bukan .ino diubah)

- **K05 & K11**: `while (WiFi.status() != WL_CONNECTED)` dan `while (time(nullptr) < 1700000000)` tanpa batas waktu. Bila AP atau NTP tidak tersedia, sketch menggantung selamanya tanpa pesan. Ini bertentangan dengan prinsip batas waktu di `10-pembiasaan.md` (temuan Kimi 3 #1). Tidak diubah karena perbaikannya menuntut desain retry/kegagalan yang bukan perubahan minimal; diserahkan ke Claude apakah ingin ditambahkan timeout + pesan gagal.
- **K07**: bila WiFi gagal saat boot, `waitForConnectResult()` lalu `delay(5s)` + `restart()` berulang terus; bukan bug fatal (dan lazim untuk OTA), hanya catatan.
- **K12**: `Serial.parseInt()` di `loop()` bisa memblokir hingga ~1 detik saat ada karakter non-digit/baris baru (perilaku `Stream::parseInt`). Fungsional, tidak diubah.

## Laporan untuk .md (tidak diubah)

- **05-kemampuan-periferal.md**:
  - Klaim PWM "GPIO 0–16, kecuali 6–11" sebenarnya **benar** di core 3.1.2: kode waveform PWM menerima pin 0–16 (pin 16 ditangani via register GP16O). Klaim Wakil bahwa GPIO16 tidak bisa PWM tidak berlaku untuk core 3.1.2.
  - Komentar `analogWriteFreq(1000); // 100 sampai 40000 Hz`: sumber core 3.1.2 meng-clamp ke 100–60000 Hz (batas atas 60 kHz, bukan 40 kHz).
  - Tabel RTC memory "Deep sleep, reset": perlu catatan bahwa isi tidak dijamin saat hard reset/tombol RST atau listrik putus, dan 128 byte pertama dipakai OTA (catatan OTA sudah ada). Teks sudah menyebut penanda/CRC — baik.
  - `ESP.getVcc()` sudah diberi catatan mV dan pembagi di papan — benar.
  - ADC `mentah * 3.2 / 1023.0` sudah konsisten dengan pembagi 220k/100k (perbaikan dari versi lama).
- **07-pemrograman.md**:
  - Tabel pesan crash: `Exception (3)` kini ditulis "Galat baca/tulis memori; sering karena membaca data flash per byte tanpa `pgm_read`" — akurat untuk `LoadStoreErrorCause`. `Exception (9)` "akses 32-bit harus kelipatan 4" — akurat. `ISR not in IRAM!` sudah benar untuk core 3.x.
  - Daftar contoh MQTT: K06 memakai port 1883 tanpa TLS; sebaiknya ada catatan singkat bahwa username/password bukan pengganti enkripsi (temuan Kimi 3 #2), meski tidak wajib untuk contoh LAN.
- **04-pin-kelistrikan.md**:
  - Potongan `digitalWrite(pin, HIGH)` sebelum `pinMode(pin, OUTPUT)` valid di ESP8266 (latch GPOS/GPOC tetap tersimpan saat output diaktifkan) — tidak ada kesalahan API.
  - (Dari catatan Wakil, bukan cakupan kode) Tabel mode boot belum memuat kasus GPIO2 (D4) = LOW yang membuat gagal boot; perlu ditambahkan.

## Hal yang ragu

- Sifat konkurensi callback ESP-NOW (`saatTerima`): di core 3.1.2 callback dijalankan di konteks SDK dan pemakaian `Serial` umum di contoh; meski begitu saya tetap memasang salinan di bawah `noInterrupts()` karena itu praktik aman dan murah. Bila Claude menilai callback tidak pernah memotong loop, perubahan K10 tetap tidak berbahaya.
- Apakah K05/K11 perlu diberi batas waktu (mis. 20 detik + restart/tidur) seperti usulan Kimi 3? Saya biarkan karena mengubah alur contoh minimal; mohon keputusan Claude.
- K12: validasi 1–99 mengubah perilaku file rusak dari "dimuat sebagai 0" menjadi "pakai bawaan 30" — sesuai pesan "Ketik angka 1-99".
