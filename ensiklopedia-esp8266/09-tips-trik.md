# 09. Tips, Trik, dan Keamanan

## Perangkat keras

1. **Kabel USB dulu yang dicurigai.** Banyak kabel hanya untuk mengisi daya.
2. **Uji per bagian.** Jalankan contoh pustaka sensor sendirian sebelum digabung.
3. **Jauhkan antena dari logam**, baterai, dan kabel. Biarkan ujung antena keluar dari tepi breadboard atau PCB.
4. **Relay dan motor punya catu daya sendiri**, GND tetap disatukan.
5. **Jangan taruh sensor suhu di dekat ESP.** Panas ESP menaikkan bacaan beberapa derajat.
6. **Kabel I2C pendek**, idealnya di bawah 30 cm. Untuk jarak jauh pakai RS-485.
7. **Warna kabel konsisten**: merah untuk positif, hitam untuk GND.

## Perangkat lunak

1. **Matikan WiFi bila tidak perlu**: `WiFi.mode(WIFI_OFF)`.
2. **Tidak menulis setelan WiFi ke flash berulang-ulang.** Di core 3.x `WiFi.persistent` sudah `false` secara bawaan.
3. **`WiFi.setSleep(false)`** (atau `WiFi.setSleepMode(WIFI_NONE_SLEEP)`) membuat web server lebih tanggap, dengan harga konsumsi arus lebih besar.
4. **Beri nama alat**: `WiFi.hostname("sensor-dapur")` memudahkan pencarian di router.
5. **Tampilkan versi**: `#define VERSI "1.2.0"` dan kirim lewat MQTT.
6. **Kirim data kesehatan alat**: RSSI, heap bebas, uptime, dan sebab reset. Masalah terlihat sebelum alat mati.
7. **Simpan `nan` jauh-jauh dari database**: periksa `isnan()` sebelum mengirim.
8. **Acak sedikit waktu kirim** agar puluhan alat tidak menyerbu broker bersamaan setelah listrik menyala.
9. **Reboot terjadwal bukan perbaikan.** Cari kebocoran heap-nya.

## Mengakali pin yang kurang

| Kebutuhan | Solusi |
|---|---|
| Tambah pin digital | MCP23017, PCF8574 |
| Tambah output saja | 74HC595 |
| Tambah pin analog | ADS1115, atau multiplexer 74HC4051 pada A0 (CD4051 kurang baik di 3,3 V) |
| Banyak tombol dengan 1 pin | Tangga resistor pada A0 |
| Banyak PWM/servo | PCA9685 |
| Banyak LED warna | WS2812, satu pin **data**. Catu 5 V terpisah: hitung sampai 60 mA per LED saat putih penuh |

## Mengamankan alat

ESP8266 **tidak punya secure boot dan enkripsi flash berbasis hardware** seperti ESP32. Siapa pun yang memegang alatnya bisa menyalin isi flash, termasuk password WiFi. Karena itu:

1. Pisahkan perangkat IoT di **WiFi tamu atau VLAN** tersendiri.
2. Jangan *port forwarding* ESP ke internet. Untuk akses jauh pakai VPN seperti Tailscale; caranya ada di [jobsheet MQTT + Tailscale](../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md).
3. Broker MQTT wajib memakai username dan password, dengan akun berbeda untuk tiap alat. Port 1883 tidak terenkripsi, jadi pakai hanya di jaringan lokal yang dipercaya. Di luar itu gunakan TLS atau VPN.
4. OTA dan halaman setelan wajib berpassword.
5. Pisahkan rahasia ke `secrets.h`, lalu masukkan ke `.gitignore`.
6. Pakai core terbaru. Pada 2019 dipublikasikan celah WiFi pada SDK Espressif (CVE-2019-12586, 12587, 12588) yang dapat membuat perangkat crash atau dibajak koneksinya.
7. Pindai dan uji **hanya jaringan milik sendiri** atau yang sudah memberi izin.

Pembahasan lengkap: [riset IoT bab 06](../riset-iot-lengkap/06-keamanan-standar-regulasi.md).

## Yang tidak boleh diserahkan ke ESP8266

Tombol darurat, pengaman mesin, alat bantu medis, pemutus gas, dan pembatas suhu pemanas harus tetap bekerja **secara mekanis atau elektris tanpa ESP**. ESP boleh memantau, tetapi bukan pengaman terakhir.

---
[Daftar isi](README.md) | Lanjut: [10. Pembiasaan](10-pembiasaan.md)
