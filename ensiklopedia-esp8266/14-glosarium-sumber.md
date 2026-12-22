# 14. Glosarium, Sumber, dan Kredit Gambar

## Glosarium

| Istilah | Arti |
|---|---|
| ADC | Pengubah sinyal analog menjadi angka |
| AP / STA | ESP sebagai pemancar WiFi / sebagai klien |
| Aktif LOW | Menyala saat diberi logika LOW |
| Broker | Server perantara pesan MQTT |
| Brownout | Tegangan turun sesaat hingga chip reset |
| Debounce | Menyaring getaran kontak tombol |
| Deep sleep | Mode tidur paling hemat; bangun lewat reset |
| ESP-NOW | Komunikasi langsung antar-ESP tanpa router |
| Heap | RAM yang dibagikan saat program berjalan |
| ISR | Fungsi yang dijalankan interrupt |
| LittleFS | Sistem berkas kecil di flash |
| LWT | *Last Will and Testament*, pesan MQTT saat alat hilang |
| mDNS | Nama lokal seperti `esp-lab.local` |
| NRND | *Not Recommended for New Designs* |
| OTA | Update program lewat jaringan |
| Pull-up / pull-down | Resistor yang memberi logika bawaan HIGH / LOW |
| PWM | Mengatur daya rata-rata dengan pulsa |
| RSSI | Kekuatan sinyal dalam dBm; makin dekat ke 0 makin kuat |
| SoC | Sistem lengkap dalam satu chip |
| Strapping pin | Pin yang menentukan mode saat boot |
| TLS | Enkripsi untuk HTTPS dan MQTTS |
| Watchdog | Penjaga yang me-reset chip bila program macet |

Istilah IoT umum: [glosarium riset IoT](../riset-iot-lengkap/99-glosarium.md).

## Sumber

Diakses 23 Desember 2026.

1. [ESP8266EX Datasheet v7.1, Espressif](https://www.espressif.com/sites/default/files/documentation/0a-esp8266ex_datasheet_en.pdf): spesifikasi, arus, tegangan, status NRND.
2. [Longevity Commitment, Espressif](https://www.espressif.com/en/products/longevity-commitment): komitmen ketersediaan.
3. [Advisories, Espressif](https://www.espressif.com/en/support/documents/advisories): status RTOS SDK V3.x.
4. [Dokumentasi ESP8266 Arduino Core: Boards](https://arduino-esp8266.readthedocs.io/en/latest/boards.html) dan [Reference](https://arduino-esp8266.readthedocs.io/en/latest/reference.html): mode boot, PWM, ADC, interrupt.
5. [Rilis esp8266/Arduino, GitHub](https://github.com/esp8266/Arduino/releases): versi core. Beberapa batas (jumlah koneksi TCP, klien AP bawaan) dibaca dari kode sumber core 3.1.2.
6. [ESP8266](https://en.wikipedia.org/wiki/ESP8266) dan [NodeMCU](https://en.wikipedia.org/wiki/NodeMCU), Wikipedia: sejarah.
7. [New Chip Alert: The ESP8266 WiFi Module, Hackaday, 26 Agustus 2014](https://hackaday.com/2014/08/26/new-chip-alert-the-esp8266-wifi-module-its-5/).
8. Regulator dan baterai: [MCP1700, Microchip](https://ww1.microchip.com/downloads/en/DeviceDoc/MCP1700-Data-Sheet-20001826F.pdf), [HT73xx, Holtek](https://www.holtek.com/page/vg/HT73xx), [LiFePO4 Design Considerations, Texas Instruments](https://www.ti.com/lit/pdf/sluaar1), [TP4056](https://www.toppwr.com/uploadfile/file/20230304/640301eae1260.pdf). Dirujuk oleh pemeriksa.
9. [OTA Updates, ESP8266 Arduino Core](https://arduino-esp8266.readthedocs.io/en/latest/ota_updates/readme.html). Dirujuk oleh pemeriksa.
10. Tanggal pembuatan repositori WLED, Tasmota, ESPHome, dan esp8266/Arduino: API GitHub.

Hal yang tidak bersumber dari daftar di atas (patokan RSSI, perkiraan arus papan, tips praktik, dan kolom pembanding selain ESP8266) adalah pengetahuan umum dan sebaiknya diperiksa ulang pada datasheet sebelum dipakai untuk rancangan serius.

## Penyusun

Disusun oleh tim AI: **Claude** (ketua: penulisan, diagram, keputusan akhir), **Antigravity** (wakil: review teknis dan keselamatan), **Qoder** (review kode), dan tiga **Kimi** (pemeriksaan per bab).

## Kredit gambar

Semua diagram `.svg` dibuat khusus untuk dokumen ini. Foto berasal dari Wikimedia Commons, diperkecil dari ukuran aslinya dan disimpan ulang sebagai JPEG. Foto berlisensi CC BY-SA tetap mengikuti lisensi yang sama bila disebarkan kembali.

| Berkas | Judul asli | Pembuat | Lisensi |
|---|---|---|---|
| `foto-esp01-atas.jpg` | [ESP8266 E-01 (top).jpg](https://commons.wikimedia.org/wiki/File:ESP8266_E-01_(top).jpg) | Zeptomoon | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-die-esp8266.jpg` | [ESP8266-HD.jpg](https://commons.wikimedia.org/wiki/File:ESP8266-HD.jpg) | ZeptoBars | [CC BY 3.0](https://creativecommons.org/licenses/by/3.0) |
| `foto-ic-esp8266.jpg` | [ESP8266 IC.jpg](https://commons.wikimedia.org/wiki/File:ESP8266_IC.jpg) | Laserlicht | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-d1mini-depan.jpg` | [WeMos D1 Mini front.jpg](https://commons.wikimedia.org/wiki/File:WeMos_D1_Mini_front.jpg) | Tpkull | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-d1mini-belakang.jpg` | [WeMos D1 Mini back.jpg](https://commons.wikimedia.org/wiki/File:WeMos_D1_Mini_back.jpg) | Tpkull | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-wroom02.jpg` | [ESP-WROOM-02(ESP8266).jpg](https://commons.wikimedia.org/wiki/File:ESP-WROOM-02(ESP8266).jpg) | 茶家川 | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-modul-a.jpg` | [ESP8266 module 01.jpg](https://commons.wikimedia.org/wiki/File:ESP8266_module_01.jpg) | Suyash Dwivedi | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-dht11.jpg` | [ESP8266 with DHT11.jpg](https://commons.wikimedia.org/wiki/File:ESP8266_with_DHT11.jpg) | Nowforever | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-coincell.jpg` | [ESP8266 coincell.jpg](https://commons.wikimedia.org/wiki/File:ESP8266_coincell.jpg) | Autopilot | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-make.jpg` | [Esp8266.jpg](https://commons.wikimedia.org/wiki/File:Esp8266.jpg) | Make Magazin DE | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-board.jpg` | [Board with ESP8266.jpg](https://commons.wikimedia.org/wiki/File:Board_with_ESP8266.jpg) | Ogidya | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |
| `foto-wemos-d1.jpg` | [Wemos D1.jpg](https://commons.wikimedia.org/wiki/File:Wemos_D1.jpg) | Fernando santos gomes | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0) |

---
[Kembali ke daftar isi](README.md)
