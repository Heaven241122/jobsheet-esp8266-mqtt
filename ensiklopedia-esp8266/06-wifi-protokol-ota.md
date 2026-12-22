# 06. WiFi, Protokol, dan OTA

![Arsitektur IoT](gambar/05-arsitektur-iot.svg)

## Mode WiFi

| Mode | Kode | Kegunaan |
|---|---|---|
| Station | `WIFI_STA` | Bergabung ke router. Paling umum |
| Access Point | `WIFI_AP` | ESP membuat WiFi sendiri; bawaan 4 klien |
| Keduanya | `WIFI_AP_STA` | Halaman setelan sambil tetap terhubung |
| Mati | `WIFI_OFF` | Menghemat daya |

Pada mode gabungan, AP dan station berbagi satu radio sehingga **kanalnya selalu sama**.

Membaca kekuatan sinyal (patokan praktis):

| RSSI | Kualitas |
|---|---|
| Lebih baik dari −60 dBm | Bagus |
| −60 s.d. −70 dBm | Cukup |
| −70 s.d. −80 dBm | Sering putus |
| Lebih buruk dari −80 dBm | Pindahkan alat atau tambah AP |

## Menyimpan password WiFi tanpa menulisnya di kode

- **WiFiManager** (pustaka tzapu): bila gagal tersambung, ESP membuat AP dan halaman setelan.
- **WPS** dan **SmartConfig**: tersedia di SDK, tetapi WiFiManager lebih mudah bagi pengguna awam.

## Memilih protokol

| Kebutuhan | Pilih | Contoh |
|---|---|---|
| Kontrol dari browser di rumah | HTTP + web server | [K05](kode/K05_web_server_api/K05_web_server_api.ino) |
| Banyak alat dan dasbor | **MQTT** | [K06](kode/K06_mqtt_tangguh/K06_mqtt_tangguh.ino) |
| Halaman yang berubah seketika | WebSocket / Server-Sent Events | pustaka ESPAsyncWebServer |
| Antar-ESP tanpa router, hemat baterai | **ESP-NOW** | [K09](kode/K09_espnow_kirim/K09_espnow_kirim.ino), [K10](kode/K10_espnow_terima/K10_espnow_terima.ino) |
| Mengambil data API internet | HTTPS | [K11](kode/K11_https_get/K11_https_get.ino) |
| Data cepat, boleh hilang | UDP | bawaan `WiFiUDP` |
| Alamat ramah `http://nama.local` | mDNS | ada di K05 |
| Jam yang akurat | NTP | [JS10](../jobsheet-esp8266-smk/JS10-jam-ntp-oled.md) |

Pembahasan protokol yang lebih dalam: [riset IoT bab 04](../riset-iot-lengkap/04-protokol.md).

### MQTT dalam satu menit

ESP *publish* ke topik, broker meneruskan ke semua yang *subscribe*. Tiga fitur yang wajib dikuasai:

- **Last Will**: broker mengumumkan "offline" bila koneksi putus tidak normal. Pada pemutusan normal, pesan ini tidak dikirim.
- **Retain**: pelanggan baru langsung menerima nilai terakhir.
- **Client ID unik**: dua alat ber-ID sama akan saling menendang.

### ESP-NOW dalam satu menit

Paket kecil (maksimal 250 byte) dikirim langsung ke alamat MAC tujuan tanpa proses sambung ke router. Karena itu waktu bangun alat baterai jauh lebih pendek. Pengirim dan penerima **harus berada di kanal yang sama**. Bila penerima juga terhubung ke router, semuanya mengikuti kanal router.

### HTTPS di chip kecil

TLS memakai banyak RAM: penyangga terima bawaan saja sekitar 16 KB. Beberapa trik:

- Buat hanya satu koneksi TLS pada satu waktu.
- Bila server mendukung MFLN (periksa dengan `probeMaxFragmentLength()`), perkecil dengan `setBufferSizes(1024, 512)`.
- Jam harus benar (NTP) sebelum memeriksa sertifikat.
- `setInsecure()` tetap mengenkripsi, tetapi **tidak memeriksa siapa servernya**. Pakai untuk percobaan saja.

## Batas jaringan

- Sekitar **5 koneksi TCP aktif** pada konfigurasi bawaan. ESP bukan server untuk banyak orang.
- Tidak bisa 5 GHz. Bila router menggabungkan nama 2,4 dan 5 GHz, pastikan 2,4 GHz tetap hidup.
- Arduino core 3.1.2 tidak mendukung WPA3. Router harus memakai WPA2 atau mode campuran WPA2/WPA3.
- WiFi sekolah dengan halaman login (*captive portal*) biasanya tidak bisa langsung dipakai.

## OTA: update lewat WiFi

| Cara | Pemakaian |
|---|---|
| ArduinoOTA ([K07](kode/K07_ota/K07_ota.ino)) | Unggah dari Arduino IDE di jaringan yang sama |
| `ESP8266HTTPUpdateServer` | Unggah berkas `.bin` lewat browser |
| `ESP8266httpUpdate` | Alat mengambil sendiri versi baru dari server |

Aturan aman OTA: pakai password, pastikan sketch muat dua kali di flash, jangan update saat baterai lemah, dan uji pada satu alat dulu. Jangan memutus listrik saat proses salin setelah reboot.

ESP8266 **tidak punya rollback otomatis**. Bila program baru masih bisa boot dan OTA-nya hidup, perbaikan bisa dikirim lewat WiFi lagi. Bila tidak, papan harus dipulihkan lewat USB.

Password dan MD5 hanya perlindungan dasar. Untuk alat yang lebih penting, batasi jaringannya dan pakai *signed updates* yang tersedia di core.

---
[Daftar isi](README.md) | Lanjut: [07. Pemrograman](07-pemrograman.md)
