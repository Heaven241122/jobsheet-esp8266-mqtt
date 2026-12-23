![Animasi ESP8266 mengirim data ke dashboard IoT](docs/banner.svg)

# Jobsheet ESP8266 untuk SMK

Bahan ajar berbahasa Indonesia untuk belajar ESP8266 melalui 12 praktikum bertahap, ensiklopedia, pola dan ide IoT, riset, dan penerapan IoT industri berbasis PLC Omron.

**[Buka portal belajar](https://heaven241122.github.io/jobsheet-esp8266-mqtt/)** · **[Repositori GitHub](https://github.com/Heaven241122/jobsheet-esp8266-mqtt)**

## Mulai dari mana?

- **Siswa pemula:** buka [panduan dan urutan belajar](jobsheet-esp8266-smk/README.md), lalu mulai dari **JS05 — Tombol dan LED**.
- **Guru:** unduh [daftar isi PDF](jobsheet-esp8266-smk/pdf/00-Daftar-Isi.pdf), pilih jobsheet, dan gunakan [ensiklopedia ESP8266](ensiklopedia-esp8266/README.md) sebagai referensi.
- **Cari ide proyek:** buka [pola dan ide kreatif IoT](pola-ide-iot/README.md), atau jawab 6 pertanyaan di [pemilih racikan](https://heaven241122.github.io/jobsheet-esp8266-mqtt/pola-ide-iot/pemilih.html).
- **IoT industri PLC:** pelajari [jembatan I/O CP1E–ESP32](iot-cp1e-e20-esp32/README.md) dan [riset IoT PLC Omron](riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md) dengan pendampingan guru atau teknisi.

## Peta repositori

| Folder / berkas | Isi |
|---|---|
| [`jobsheet-esp8266-smk/`](jobsheet-esp8266-smk/) | 12 jobsheet dengan tujuan, teori, rangkaian, kode, langkah kerja, pengamatan, pertanyaan, troubleshooting, gambar, dan PDF |
| [`ensiklopedia-esp8266/`](ensiklopedia-esp8266/README.md) | 14 bab tentang sejarah, perangkat keras, pemrograman, jaringan, daya, troubleshooting, 40 ide proyek, dan 12 contoh kode; tersedia sebagai [PDF](ensiklopedia-esp8266/pdf/Ensiklopedia-ESP8266.pdf) |
| [`pola-ide-iot/`](pola-ide-iot/README.md) | 12 pola IoT bergambar, perbandingan broker gratis dan berbayar, pilihan jaringan (perlu VPN atau tidak), 30 ide, dan 8 resep; tersedia sebagai [PDF](pola-ide-iot/pdf/Pola-Ide-IoT.pdf) |
| [`riset-iot-lengkap/`](riset-iot-lengkap/00-README.md) | Sembilan bab riset IoT dan glosarium: arsitektur, hardware, konektivitas, protokol, data, keamanan, karier, firmware, serta operasional |
| [`iot-cp1e-e20-esp32/`](iot-cp1e-e20-esp32/) | IoT untuk PLC **CP1E-E20SDR-A** melalui jembatan I/O ESP32: [jobsheet](iot-cp1e-e20-esp32/JS-IOT-CP1E-jembatan-io.md), skema, ladder, firmware, flow Node-RED, dan uji latensi |
| [`riset-iot-plc-omron/`](riset-iot-plc-omron/) | Riset komunikasi dan latensi PLC Omron: [laporan](riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md) beserta catatan diskusi dan percobaan di `_catatan/` |
| [`Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`](Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md) | Praktikum lanjutan ESP8266 + DHT11 → MQTT (Mosquitto) → Node-RED Dashboard dengan akses melalui Tailscale |
| [`LEMBAR-UJI.md`](LEMBAR-UJI.md) | Lembar centang untuk menguji 12 jobsheet dan jembatan PLC di papan asli |
| [`docs/`](docs/) | Aset tampilan repositori, termasuk banner SVG |

## 12 jobsheet ESP8266

Daftar lengkap juga tersedia di [`jobsheet-esp8266-smk/README.md`](jobsheet-esp8266-smk/README.md) dan [PDF daftar isi](jobsheet-esp8266-smk/pdf/00-Daftar-Isi.pdf).

| No | Praktikum | Komponen khusus | Baca | PDF |
|---|---|---|---|---|
| JS01 | Web Server Kontrol 2 LED | 2 LED, 2 resistor 220 Ω | [Markdown](jobsheet-esp8266-smk/JS01-web-server-led.md) | [PDF](jobsheet-esp8266-smk/pdf/JS01-web-server-led.pdf) |
| JS02 | Web Server Suhu & Kelembapan DHT11 | Modul DHT11 3 pin, atau DHT11 4 pin + resistor 10 kΩ | [Markdown](jobsheet-esp8266-smk/JS02-web-server-dht11.md) | [PDF](jobsheet-esp8266-smk/pdf/JS02-web-server-dht11.pdf) |
| JS03 | Teks di OLED SSD1306 | OLED 0,96 inci 128 × 64 I2C SSD1306 | [Markdown](jobsheet-esp8266-smk/JS03-oled-ssd1306.md) | [PDF](jobsheet-esp8266-smk/pdf/JS03-oled-ssd1306.pdf) |
| JS04 | Sensor Gerak Radar RCWL-0516 | RCWL-0516, LED, resistor 220 Ω | [Markdown](jobsheet-esp8266-smk/JS04-sensor-gerak-rcwl0516.md) | [PDF](jobsheet-esp8266-smk/pdf/JS04-sensor-gerak-rcwl0516.pdf) |
| JS05 | Input Digital: Tombol dan LED | Push button, LED, resistor 220 Ω | [Markdown](jobsheet-esp8266-smk/JS05-tombol-led.md) | [PDF](jobsheet-esp8266-smk/pdf/JS05-tombol-led.pdf) |
| JS06 | Input Analog: Potensiometer pada A0 | Potensiometer 10 kΩ, LED, resistor 220 Ω | [Markdown](jobsheet-esp8266-smk/JS06-potensiometer-adc.md) | [PDF](jobsheet-esp8266-smk/pdf/JS06-potensiometer-adc.pdf) |
| JS07 | PWM: Kecerahan LED lewat Slider Web | LED, resistor 220 Ω | [Markdown](jobsheet-esp8266-smk/JS07-pwm-slider-web.md) | [PDF](jobsheet-esp8266-smk/pdf/JS07-pwm-slider-web.pdf) |
| JS08 | Sensor Jarak Ultrasonik HC-SR04 | HC-SR04, resistor 1 kΩ dan 2 kΩ, penggaris, benda datar | [Markdown](jobsheet-esp8266-smk/JS08-ultrasonik-hcsr04.md) | [PDF](jobsheet-esp8266-smk/pdf/JS08-ultrasonik-hcsr04.pdf) |
| JS09 | Web Server Suhu DS18B20 | DS18B20, resistor 4,7 kΩ | [Markdown](jobsheet-esp8266-smk/JS09-web-server-ds18b20.md) | [PDF](jobsheet-esp8266-smk/pdf/JS09-web-server-ds18b20.pdf) |
| JS10 | Jam Digital NTP di OLED | OLED 0,96 inci SSD1306, WiFi dengan internet | [Markdown](jobsheet-esp8266-smk/JS10-jam-ntp-oled.md) | [PDF](jobsheet-esp8266-smk/pdf/JS10-jam-ntp-oled.pdf) |
| JS11 | Kontrol LED lewat Bot Telegram | LED, resistor 220 Ω, HP dengan Telegram, WiFi dengan internet | [Markdown](jobsheet-esp8266-smk/JS11-bot-telegram-led.md) | [PDF](jobsheet-esp8266-smk/pdf/JS11-bot-telegram-led.pdf) |
| JS12 | Hemat Daya dengan Deep Sleep | LED, resistor 220 Ω, kabel jumper D0–RST | [Markdown](jobsheet-esp8266-smk/JS12-deep-sleep.md) | [PDF](jobsheet-esp8266-smk/pdf/JS12-deep-sleep.pdf) |

## Cara pakai

1. Pilih jobsheet sesuai urutan belajar, lalu baca tujuan, alat, dan skema rangkaiannya.
2. Siapkan Arduino IDE dan paket **esp8266 by ESP8266 Community**; pasang pustaka tambahan yang disebutkan pada jobsheet.
3. Rangkai tanpa daya, cocokkan tabel koneksi, lalu salin kode dan isi konfigurasi seperti WiFi bila diperlukan.
4. Pilih board **NodeMCU 1.0 (ESP-12E Module)**, verifikasi, unggah, dan amati hasilnya.
5. Isi tabel pengamatan, pertanyaan, dan kesimpulan berdasarkan hasil praktikum; gunakan bagian troubleshooting jika menemui kendala.

## Alat yang dibutuhkan

**Alat bersama:** NodeMCU ESP8266, kabel micro-USB data, breadboard, kabel jumper, serta komputer dengan Arduino IDE. Praktikum web memerlukan WiFi **2,4 GHz** dan HP/laptop dengan browser pada jaringan yang sesuai. Komponen khusus tercantum pada tabel jobsheet di atas.

**Perangkat lunak tambahan sesuai praktikum:** driver USB CH340/CP2102, DHT sensor library dan Adafruit Unified Sensor, Adafruit SSD1306 beserta GFX/BusIO, OneWire dan DallasTemperature, atau UniversalTelegramBot dan ArduinoJson 6.x. Rincian versi dan cara pemasangan tersedia di masing-masing jobsheet.

## Catatan keselamatan

- Lepaskan USB sebelum merangkai atau mengubah kabel; periksa polaritas, label pin, dan sambungan GND sebelum memberi daya.
- GPIO ESP8266 memakai logika **3,3 V**, tidak tahan 5 V, dan arus maksimumnya sekitar 12 mA per pin; selalu pasang resistor pembatas arus pada LED.
- Pada JS08, sinyal **ECHO HC-SR04 versi 5 V wajib melalui pembagi tegangan** sebelum masuk ke GPIO.
- Pada JS12, lepaskan jumper **D0–RST** saat mengunggah program, lalu pasang kembali setelah unggahan selesai.
- Jangan memublikasikan kata sandi WiFi, token bot, atau Chat ID; minta bantuan guru untuk menyolder modul.
- Praktikum PLC hanya dilakukan dengan pendampingan guru/teknisi: matikan catu AC sebelum merakit dan jangan gunakan IoT untuk fungsi keselamatan atau kontrol kritis.
- **GND ESP32 tidak boleh tersambung ke 0 V/24 V atau rangkaian PLC** (merusak isolasi optocoupler), dan **COM3 hanya untuk jembatan**, bukan beban 220 VAC.

## Status pengujian

Dua belas contoh kode di ensiklopedia **sudah dikompilasi** untuk NodeMCU 1.0 dengan ESP8266 Arduino Core 3.1.2, tetapi **belum diuji pada papan fisik**; catatan ini tercantum pada [bab pemrograman](ensiklopedia-esp8266/07-pemrograman.md).

Firmware ESP32 dan flow Node-RED untuk [jembatan PLC](iot-cp1e-e20-esp32/README.md) **belum dikompilasi maupun diuji di perangkat asli**. Ukur dan isi tabel pengamatannya sendiri.

Ide dan resep di [`pola-ide-iot/`](pola-ide-iot/README.md) masih **rancangan** dan belum dirakit. Harga serta kuota layanannya dibaca Desember 2026.

Hasil uji di papan asli dicatat di [lembar uji](LEMBAR-UJI.md).

## Unduh paket

PDF siap cetak tersedia sebagai ZIP di halaman [Releases](https://github.com/Heaven241122/jobsheet-esp8266-mqtt/releases/latest).

## Lisensi

- Kode sumber: [MIT License](LICENSE).
- Dokumen dan aset buatan sendiri: [Creative Commons Attribution-ShareAlike 4.0](LICENSE-docs).
- Foto dari Wikimedia Commons mengikuti lisensi masing-masing; atribusi dan tautan sumber tersedia di [glosarium, sumber, dan kredit gambar](ensiklopedia-esp8266/14-glosarium-sumber.md).
