# Ensiklopedia ESP8266

Semua hal penting tentang ESP8266 dalam satu tempat: sejarah, isi chip, pin, kemampuan, pemrograman, jaringan, daya, tips, latihan pembiasaan, kelebihan dan kelemahan, sampai 40 ide proyek IoT. Ditulis untuk siswa SMK, guru, dan penghobi. Disusun Desember 2026.

![NodeMCU ESP8266](gambar/foto-board.jpg)

**Versi cetak:** [Ensiklopedia-ESP8266.pdf](pdf/Ensiklopedia-ESP8266.pdf) (semua bab dalam satu berkas)

## Daftar isi

| Bab | Isi |
|---|---|
| [01. Sejarah](01-sejarah.md) | Dari ESP-01 misterius sampai status NRND |
| [02. Anatomi dan spesifikasi](02-anatomi-spesifikasi.md) | CPU, memori, radio, konsumsi arus, foto die |
| [03. Papan dan modul](03-papan-modul.md) | Galeri foto, perbandingan, jebakan saat membeli |
| [04. Pin dan kelistrikan](04-pin-kelistrikan.md) | Pinout, mode boot, 5 V/24 V, relay |
| [05. Kemampuan periferal](05-kemampuan-periferal.md) | GPIO, PWM, ADC, I2C, SPI, UART, I2S, penyimpanan |
| [06. WiFi, protokol, dan OTA](06-wifi-protokol-ota.md) | STA/AP, HTTP, MQTT, ESP-NOW, HTTPS, OTA |
| [07. Pemrograman](07-pemrograman.md) | Pilihan platform, `millis()`, RAM, crash, 12 contoh kode |
| [08. Daya dan baterai](08-daya-baterai.md) | Mode tidur, hitungan umur baterai |
| [09. Tips, trik, dan keamanan](09-tips-trik.md) | Trik hardware/software, mengamankan alat |
| [10. Pembiasaan](10-pembiasaan.md) | Ritual kerja dan rencana latihan 30 hari |
| [11. Pemecahan masalah](11-troubleshooting.md) | Gejala, dugaan, tindakan |
| [12. Kelebihan dan kelemahan](12-kelebihan-kelemahan.md) | Perbandingan dengan ESP32, Uno, dan Pico W |
| [13. Ide proyek](13-ide-proyek.md) | 40 ide: rumah, sekolah, tani, industri, kreatif |
| [14. Glosarium, sumber, kredit](14-glosarium-sumber.md) | Istilah, rujukan, lisensi foto |

## Mulai dari mana?

- **Baru pertama kali:** bab 03 → 04 → 07, lalu rencana 30 hari di bab 10.
- **Papan bermasalah:** langsung ke bab 11.
- **Mencari proyek:** bab 13.
- **Memilih chip untuk produk:** bab 12.

## Lima hal yang wajib diingat

1. ESP8266 bekerja pada **3,3 V**, bukan 5 V.
2. Pin paling aman: **D1, D2, D5, D6, D7**.
3. WiFi hanya **2,4 GHz**.
4. Hindari `delay()` panjang; pakai `millis()`.
5. Sebagian besar masalah aneh berasal dari **daya dan kabel**.

Praktikum langkah demi langkah ada di [jobsheet ESP8266 SMK](../jobsheet-esp8266-smk/README.md).
