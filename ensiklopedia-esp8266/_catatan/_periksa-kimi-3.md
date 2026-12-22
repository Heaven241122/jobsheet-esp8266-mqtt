# Pemeriksaan kritis — Kimi 3

Cakupan: `07-pemrograman.md`, `09-tips-trik.md`, `10-pembiasaan.md`, `11-troubleshooting.md`, `13-ide-proyek.md`, seluruh K01–K12, dan JS01–JS12 di `../jobsheet-esp8266-smk`.

## Ringkasan

Ditemukan **9 temuan: 3 penting dan 6 kecil**. Semua path rujukan K01–K12, jobsheet SMK, jobsheet MQTT + Tailscale, riset keamanan, dan proyek CP1E ditemukan. Deskripsi ringkas K01–K12 di bab 07 sesuai isi program. Ketidakcocokan yang ditemukan berkaitan dengan cara contoh dipakai dalam latihan, bukan salah tautan.

Butir yang sudah dicek dan **tidak bermasalah**: tabel `rst cause` dan `boot mode` di bab 11, watchdog sekitar 3/8 detik, stack sekitar 4 KB, `WiFi.persistent == false` sebagai bawaan core 3.x, penggunaan RTC memory K08, kode status MQTT −2/5, serta pembagian ESP-NOW menjadi K09 pengirim dan K10 penerima.

## Temuan

### 1. Contoh K05 dan K11 melanggar aturan batas waktu yang diajarkan

- **File:** `10-pembiasaan.md:20,34`; berkaitan dengan `kode/K05_web_server_api/K05_web_server_api.ino:33` dan `kode/K11_https_get/K11_https_get.ino:20,23`.
- **Kutipan:** “Setiap penantian punya batas waktu” dan “`while (WiFi.status() != WL_CONNECTED)` tanpa batas | Batas waktu, lalu coba lagi atau tidur”.
- **Masalah:** K05 memakai `while (WiFi.status() != WL_CONNECTED) { ... }` tanpa batas. K11 juga menunggu WiFi dan NTP dengan `while` tanpa batas. Siswa diarahkan memakai K05 pada hari 16, sedangkan K11 menjadi dasar tiga ide proyek, sehingga contoh mengajarkan kembali pola yang baru dilarang. K11 dapat berhenti selamanya bila NTP diblokir.
- **Usulan pengganti:** Tambahkan batas sekitar 20 detik pada K05 dan K11, lalu coba lagi secara berkala, tidur, atau tampilkan kegagalan dengan jelas. Kalimat bab 10 sudah tepat dan dapat dipertahankan. Jika kode minimal tidak diubah, beri catatan pada tabel bab 07: “Contoh minimal ini masih memakai penantian tanpa batas; tambahkan batas waktu sebelum dipakai pada proyek.”
- **Tingkat:** **penting**.
- **Sumber:** Perbandingan langsung bab 10 dengan K05/K11; pola terbimbing yang sudah memakai batas 20 detik tersedia di `../jobsheet-esp8266-smk/JS01-web-server-led.md:297-310` dan `JS10-jam-ntp-oled.md:286-300,312-323`.

### 2. Keamanan MQTT baru membahas autentikasi, belum enkripsi transpor

- **File:** `09-tips-trik.md:42`; berkaitan dengan `kode/K06_mqtt_tangguh/K06_mqtt_tangguh.ino:16,46`.
- **Kutipan:** “Broker MQTT wajib memakai username dan password, dengan akun berbeda untuk tiap alat.”
- **Masalah:** Username/password mencegah akses anonim, tetapi K06 memakai `WiFiClient` dan port 1883 tanpa TLS. Kredensial, data, dan perintah tidak mendapat perlindungan kerahasiaan/integritas dari TLS pada koneksi tersebut. Siswa dapat menganggap penggunaan password saja sudah cukup untuk semua jaringan.
- **Usulan pengganti:** Tambahkan sesudah butir 3: “MQTT port 1883 pada contoh K06 hanya untuk LAN/VLAN yang dipercaya. Untuk koneksi yang melintasi jaringan tidak tepercaya, gunakan MQTT over TLS dengan verifikasi sertifikat atau terowongan VPN; username/password bukan pengganti enkripsi.”
- **Tingkat:** **penting**.
- **Sumber:** [Dokumentasi BearSSL ESP8266 — TLS dan MQTT](https://arduino-esp8266.readthedocs.io/en/3.1.2/esp8266wifi/bearssl-client-secure-class.html); [Eclipse Mosquitto — `mqtt://` port 1883 dan `mqtts://` port 8883](https://mosquitto.org/documentation/dynamic-security/); K06 baris 16 dan 46.

### 3. “Satu pin untuk ratusan LED” perlu penjelasan catu daya

- **File:** `09-tips-trik.md:34`.
- **Kutipan:** “Banyak LED warna | WS2812, satu pin untuk ratusan LED”.
- **Masalah:** Satu pin hanya untuk **data**, bukan untuk mencatu ratusan LED. Tanpa catatan daya, siswa SMK dapat mencatu strip dari papan NodeMCU. Ratusan piksel dapat memerlukan arus beberapa ampere; sinyal 3,3 V ke LED yang dicatu 5 V juga dapat memerlukan level shifter.
- **Usulan pengganti:** “Banyak LED warna | WS2812, satu pin **data** untuk banyak LED; pakai catu 5 V sesuai arus total, satukan GND, dan gunakan level shifter bila diperlukan. Jangan catu ratusan LED dari papan NodeMCU.”
- **Tingkat:** **penting**.
- **Sumber:** [Adafruit NeoPixel Überguide — Powering NeoPixels](https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels): perkiraan maksimum 60 mA per piksel, distribusi daya, GND bersama, dan bagian “Driving 5V NeoPixels from 3.3V Microcontrollers”.

### 4. Arti Exception 3 dan 9 terlalu sempit

- **File:** `07-pemrograman.md:94-95`.
- **Kutipan:** “`Exception (3)` | Membaca data flash dengan cara yang salah” dan “`Exception (9)` | Alamat tidak rata 4 byte”.
- **Masalah:** Exception 3 adalah `LoadStoreErrorCause`, yaitu galat alamat/data fisik saat **load atau store**, bukan khusus membaca flash. Exception 9 adalah load/store ke alamat yang tidak selaras; kebutuhan perataan mengikuti ukuran akses, tidak selalu 4 byte. Rumusan sekarang dapat mengarahkan diagnosis ke penyebab yang terlalu sempit.
- **Usulan pengganti:** “`Exception (3)` | Galat akses load/store; sering terkait alamat atau akses flash yang tidak sah” dan “`Exception (9)` | Load/store ke alamat tidak selaras; untuk akses 32 bit, alamat harus kelipatan 4 byte”.
- **Tingkat:** kecil.
- **Sumber:** [ESP8266 Arduino Core 3.1.2 — Exception Causes (EXCCAUSE)](https://arduino-esp8266.readthedocs.io/en/3.1.2/exception_causes.html).

### 5. Kanal 12–14 disamakan padahal dukungannya bergantung wilayah

- **File:** `11-troubleshooting.md:41`.
- **Kutipan:** “SSID tidak terlihat saat pindai | Router di kanal 12–14, atau hanya 5 GHz: pindahkan ke kanal 1, 6, atau 11”.
- **Masalah:** Kanal 12–13 sah di sejumlah wilayah dan tidak otomatis membuat SSID tidak terlihat; dukungannya bergantung konfigurasi negara pada router/ESP. Kanal 14 memang tidak dapat dipakai ESP secara bawaan. Pengelompokan 12–14 sebagai satu kondisi kurang tepat.
- **Usulan pengganti:** “SSID tidak terlihat saat pindai | Router hanya 5 GHz atau memakai kanal di luar konfigurasi regional ESP (misalnya kanal 14; kanal 12–13 pada konfigurasi 1–11): untuk uji, pindahkan ke kanal 1, 6, atau 11”.
- **Tingkat:** kecil.
- **Sumber:** [Espressif ESP-FAQ — Wi-Fi](https://docs.espressif.com/projects/esp-faq/en/latest/software-framework/wifi.html): rentang negara 1–11/1–13 dan keterbatasan kanal 14; [ESP8266 RTOS SDK — konfigurasi kanal WiFi](https://docs.espressif.com/projects/esp8266-rtos-sdk/en/release-v3.3/api-reference/wifi/esp_wifi.html).

### 6. Target hari 5 meminta hal yang tidak dibahas JS07

- **File:** `10-pembiasaan.md:53`.
- **Kutipan:** “JS07, PWM | Bisa menjelaskan rentang 255 dan 1023”.
- **Masalah:** JS07 hanya menjelaskan dan menetapkan rentang 0–255 melalui `analogWriteRange(255)`. Pembahasan bawaan core 3.x 0–255 dan pilihan 1023 justru ada di bab 05. Jadi rujukan JS07 saja tidak cukup untuk mencapai tanda berhasil tersebut.
- **Usulan pengganti:** “JS07 dan bagian PWM bab 05 | Bisa menjelaskan rentang bawaan 0–255 pada core 3.x serta penggunaan `analogWriteRange(1023)`”. Alternatif yang lebih sederhana: “JS07, PWM | Bisa menjelaskan rentang 0–255 dan duty cycle”.
- **Tingkat:** kecil.
- **Sumber:** `../jobsheet-esp8266-smk/JS07-pwm-slider-web.md:52-57,275`; `05-kemampuan-periferal.md:28-36`; [ESP8266 Arduino Core 3.1.2 — Analog output](https://arduino-esp8266.readthedocs.io/en/3.1.2/reference.html#analog-output).

### 7. Latihan K09/K10 disebut dua arah, padahal contohnya satu arah

- **File:** `10-pembiasaan.md:86`.
- **Kutipan:** “K09 dan K10, ESP-NOW | Dua ESP saling bicara”.
- **Masalah:** K09 hanya mengirim dan K10 hanya menerima/mencetak paket. Tidak ada pengiriman balik dari K10 ke K09. Frasa “saling bicara” menjanjikan komunikasi dua arah yang tidak diuji oleh contoh.
- **Usulan pengganti:** “K09 dan K10, ESP-NOW | Data dari K09 diterima dan ditampilkan K10”.
- **Tingkat:** kecil.
- **Sumber:** `kode/K09_espnow_kirim/K09_espnow_kirim.ino:29-35` dan `kode/K10_espnow_terima/K10_espnow_terima.ino:15-19,32-36`.

### 8. Petunjuk Exception Decoder perlu membedakan versi IDE

- **File:** `07-pemrograman.md:89`.
- **Kutipan:** “Pasang *ESP Exception Decoder*, lalu tempel *stack trace*-nya untuk mendapatkan nomor baris.”
- **Masalah:** Plugin Java asli dibuka melalui menu Tools pada Arduino IDE 1.x. Jobsheet juga mendukung Arduino IDE 2, yang memakai mekanisme ekstensi berbeda; siswa IDE 2 dapat gagal menemukan menu tersebut. Decoder IDE 2 pihak ketiga juga memiliki batas versi, jadi tautan dan versi perlu disebut eksplisit.
- **Usulan pengganti:** “Pada Arduino IDE 1.8, pasang plugin *ESP Exception Decoder* dan buka melalui Tools. Untuk Arduino IDE 2 atau VS Code, gunakan decoder yang mendukung versi tersebut sesuai petunjuk pemasangannya. Decode memakai hasil build sketch yang sama dengan firmware di papan.”
- **Tingkat:** kecil.
- **Sumber:** [Plugin asli me-no-dev/EspExceptionDecoder](https://github.com/me-no-dev/EspExceptionDecoder); [ekstensi dankeboy36/esp-exception-decoder — dukungan IDE/VS Code dan batas versinya](https://github.com/dankeboy36/esp-exception-decoder).

### 9. Dua perbaikan ejaan pada bab 13

- **File:** `13-ide-proyek.md:44,65`.
- **Kutipan:** “thermostat pengaman” dan “Lampu persahabatan antar-kota”.
- **Masalah:** Bentuk bahasa Indonesia yang baku adalah “termostat”. Bentuk terikat `antar-` ditulis serangkai dengan kata yang mengikutinya: “antarkota”.
- **Usulan pengganti:** “termostat pengaman” dan “Lampu persahabatan antarkota”.
- **Tingkat:** kecil.
- **Sumber:** KBBI, entri **termostat**; EYD V, penulisan bentuk terikat **antar-**.

## Pencocokan JS01–JS12

| Jobsheet | Rujukan pada lima bab | Hasil |
|---|---|---|
| JS01 | Bab 10 hari 15; bab 13 proyek 1 | Cocok: web server dan kontrol LED dari HP. |
| JS02 | Bab 10 hari 10; bab 13 proyek 21 | Cocok sebagai dasar DHT/`nan`; proyek DHT22 perlu mengganti `DHTTYPE`. |
| JS03 | Bab 10 hari 9 | Cocok: OLED SSD1306 dan I2C. |
| JS04 | Tidak dirujuk langsung | Tidak ada rujukan yang tidak cocok. |
| JS05 | Bab 10 hari 2 | Cocok: tombol, deteksi tepi, dan debounce. |
| JS06 | Bab 10 hari 4; bab 13 proyek 19 | Cocok: ADC dan rata-rata; proyek penyiram memakai dasar masukan analog. |
| JS07 | Bab 10 hari 5; bab 13 proyek 36 | Cocok untuk PWM, kecuali target 1023 pada temuan 6. |
| JS08 | Bab 10 hari 11; bab 13 proyek 7 | Cocok: HC-SR04 dan pembagi tegangan ECHO. |
| JS09 | Bab 10 hari 10; bab 13 proyek 4 dan 29 | Cocok: DS18B20, `NAN`, dan penanganan sensor terlepas. |
| JS10 | Bab 10 hari 17; bab 13 proyek 2, 11, 22 | Cocok: NTP, OLED, dan zona WIB. |
| JS11 | Bab 13 proyek 3 dan 24 | Cocok sebagai dasar bot/HTTPS; contoh jobsheet menerima perintah, sedangkan alarm proyek perlu diadaptasi menjadi kirim pesan saat sensor aktif. |
| JS12 | Tidak dirujuk langsung; bab 10 memakai K08 | Tidak ada rujukan yang tidak cocok; JS12 dan K08 sama-sama membahas deep sleep serta hitungan RTC. |

Pemeriksaan kecocokan kode dilakukan secara statis. Kompilasi tidak diulang karena core `esp8266:esp8266` tidak terpasang pada Arduino CLI lingkungan ini; pengujian papan fisik juga tidak dilakukan.
