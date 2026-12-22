# 02. Anatomi dan Spesifikasi

![Diagram blok ESP8266EX](gambar/02-blok-diagram.svg)

## Wujud aslinya

| Chip dari luar | Chip dibuka (*die*) |
|---|---|
| ![Chip ESP8266EX](gambar/foto-ic-esp8266.jpg) | ![Die ESP8266 di bawah mikroskop](gambar/foto-die-esp8266.jpg) |

Keping silikonnya hanya sekitar 2,05 × 2,17 mm. Bentuk melingkar di foto kanan adalah induktor untuk radio. Jadi radio, CPU, dan memori memang berada di satu keping.

## Spesifikasi inti

| Bagian | Nilai | Artinya dalam praktik |
|---|---|---|
| CPU | Tensilica L106 32-bit, 80 atau 160 MHz | Jauh lebih cepat dari Arduino Uno (16 MHz, 8-bit) |
| FPU | Tidak ada | Hitungan `float` bisa, tetapi lambat |
| RAM | ±80 KB untuk data; heap bebas umumnya 40–50 KB | **Batas yang paling sering terasa** |
| IRAM | 32 KB + 32 KB cache (bisa diubah jadi 48 + 16) | Tempat kode interrupt |
| RTC memory | 512 byte untuk pengguna | Bertahan saat deep sleep, hilang saat listrik putus |
| Flash | Di luar chip, maks. 16 MB; umumnya 1 atau 4 MB | Tempat program dan berkas |
| WiFi | 802.11 b/g/n, **hanya 2,4 GHz**, kanal 20 MHz | Tidak melihat jaringan 5 GHz |
| Daya pancar | 802.11b +20, g +17, n +14 dBm | |
| Tegangan | 2,5–3,6 V (khas 3,3 V) | **Bukan 5 V** |
| Arus GPIO | Maks. 12 mA per pin | Cukup untuk LED, tidak untuk relay |
| ADC | 1 kanal, 10-bit, 0–1,0 V di chip | Papan NodeMCU menambah pembagi jadi sekitar 0–3,2 V |
| Data + heap | Sekitar 50 KB saat tersambung ke router (datasheet) | Cek `ESP.getFreeHeap()` |
| Suhu kerja chip | −40 sampai 125 °C | Komponen lain di papan biasanya tidak setahan itu |
| Bluetooth | Tidak ada | |

## Konsumsi arus (datasheet)

| Keadaan | Arus khas |
|---|---:|
| Mengirim, 802.11b (+17 dBm) | 170 mA |
| Mengirim, 802.11g (+15 dBm) | 140 mA |
| Mengirim, 802.11n (+13 dBm) | 120 mA |
| Menerima | 50–56 mA |
| Modem-sleep | 15 mA |
| Light-sleep | 0,9 mA |
| Deep-sleep | 20 µA |
| Mati (CHIP_EN = LOW) | 0,5 µA |

Daya pancar di tabel ini adalah kondisi uji arus, jadi wajar berbeda dari nilai pada tabel spesifikasi. Angka mengirim diukur dengan *duty cycle* 50%, sehingga puncak sesaatnya lebih tinggi. Karena itu sediakan catu daya 3,3 V yang mampu **minimal 500 mA**.

## Kenapa WiFi dan program saling mengganggu?

ESP8266 hanya punya **satu inti CPU**. Inti itu mengurus program kamu sekaligus tumpukan WiFi dan TCP/IP. Akibatnya:

- Program yang berputar lama tanpa jeda membuat WiFi putus, lalu *watchdog* me-reset chip.
- WiFi mendapat giliran setiap `loop()` selesai, atau saat `delay()` dan `yield()` dipanggil.
- Pekerjaan lebih dari sekitar 50 ms perlu dipecah atau diberi `yield()`.

ESP32 klasik punya dua inti, sehingga gejala ini jauh berkurang.

## Pembagian flash

![Peta flash dan OTA](gambar/06-peta-flash-ota.svg)

Ukuran flash menentukan apakah perangkat bisa di-update lewat WiFi. Penjelasannya ada di [bab 06](06-wifi-protokol-ota.md).

---
[Daftar isi](README.md) | Lanjut: [03. Keluarga papan dan modul](03-papan-modul.md)
