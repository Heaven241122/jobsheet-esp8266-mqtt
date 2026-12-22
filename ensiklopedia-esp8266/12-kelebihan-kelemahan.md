# 12. Kelebihan, Kelemahan, dan Perbandingan

## Kelebihan

1. **Murah** dan mudah dibeli di Indonesia.
2. **WiFi sudah menyatu**, lengkap dengan TCP/IP.
3. **Komunitas besar**: hampir semua masalah pernah dibahas orang.
4. **Kompatibel dengan Arduino**, sehingga kurva belajarnya landai.
5. **Cepat untuk ukurannya**: 32-bit, 80/160 MHz.
6. **Flash lega** (umumnya 4 MB) untuk halaman web dan OTA.
7. **Bisa berdiri sendiri** tanpa mikrokontroler lain.
8. **Firmware siap pakai** yang matang: Tasmota, ESPHome, WLED.
9. **Sederhana**: periferal sedikit berarti lebih sedikit hal yang harus dipelajari.

## Kelemahan dan jalan keluarnya

| Kelemahan | Dampak | Jalan keluar |
|---|---|---|
| Berstatus NRND | Tidak cocok untuk produk baru | ESP32-C2/C3/C6 |
| Satu inti, dipakai bersama WiFi | Pewaktuan tidak presisi | Kode non-blocking; tugas presisi ke chip lain |
| RAM sempit | Crash saat TLS atau JSON besar | Streaming, `PROGMEM`, satu koneksi |
| Hanya 1 ADC 10-bit yang berderau | Sensor analog terbatas | ADS1115 |
| GPIO sedikit, beberapa bersyarat | Salah pin, gagal boot | MCP23017; ikuti [bab 04](04-pin-kelistrikan.md) |
| Chip dan GPIO hanya 3,3 V | 5 V pada GPIO atau pin 3V3 merusak chip | Pembagi tegangan atau level shifter; 5 V hanya lewat `Vin`/USB papan |
| Tanpa Bluetooth | Tidak bisa BLE | ESP32 |
| Tanpa WiFi 5 GHz | Tidak melihat jaringan 5 GHz | Aktifkan 2,4 GHz di router |
| Tanpa secure boot / enkripsi flash hardware | Rahasia bisa disalin | Segmentasi jaringan; ESP32 |
| Boros saat WiFi aktif | Baterai cepat habis | Deep sleep, ESP-NOW |
| PWM software | Pulsa sedikit goyang saat WiFi sibuk | PCA9685 |
| OTA tanpa rollback otomatis | Program baru yang gagal boot harus dipulihkan lewat USB | Uji bertahap |

## Dibandingkan yang lain

| | ESP8266 | ESP32 (klasik) | ESP32-C3 | Arduino Uno R3 | Raspberry Pi Pico W |
|---|---|---|---|---|---|
| CPU | 1 inti, 80/160 MHz | 2 inti, 240 MHz | 1 inti RISC-V, 160 MHz | 8-bit, 16 MHz | 2 inti M0+, 133 MHz |
| RAM | ±80 KB data | 520 KB | 400 KB | 2 KB | 264 KB |
| WiFi 2,4 GHz | ✅ | ✅ | ✅ | ❌ | ✅ |
| Bluetooth | ❌ | Classic + BLE | BLE 5 | ❌ | ✅ |
| ADC | 1 × 10-bit | 18 × 12-bit | 6 × 12-bit | 6 × 10-bit | 3 × 12-bit |
| Tegangan I/O | 3,3 V | 3,3 V | 3,3 V | 5 V | 3,3 V |
| Secure boot | ❌ | ✅ | ✅ | ❌ | ❌ |
| Paling cocok | Belajar IoT, proyek WiFi sederhana | Proyek kompleks | Pengganti modern ESP8266 | Belajar dasar elektronika | PIO dan MicroPython |

Pada ESP32 klasik, sebagian kanal ADC (ADC2) tidak bebas dipakai saat WiFi aktif. Gunakan kanal ADC1.

## Pilih yang mana?

![Pohon keputusan ESP8266 atau ESP32](gambar/10-pilih-esp.svg)

Catatan jujur: selisih harga ESP8266 dan ESP32-C3 sekarang sering kecil. Kalau membeli papan **baru** untuk proyek baru, ESP32-C3 biasanya lebih masuk akal. Alasan kuat memakai ESP8266 adalah papannya sudah ada, bahan ajarnya sudah siap, atau proyeknya memang sederhana.

---
[Daftar isi](README.md) | Lanjut: [13. Ide proyek](13-ide-proyek.md)
