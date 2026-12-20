# Penilaian Wakil Ketua terhadap `_rencana.md`

Penilaian ini disusun secara objektif untuk memperkuat cakupan, mencegah duplikasi antar bab, dan menjaga akurasi teknis bagi audiens SMK hingga tingkat lanjut.

## 1. Kekuatan Rencana Saat Ini
- Pembagian 7 bab inti + README/glosarium sudah runtut dari konsep, perangkat keras, jaringan, protokol, platform, keamanan/regulasi, hingga aplikasi dan karier.
- Aturan penulisan jelas dan praktis: target panjang realistis (1.500–3.000 kata/bab), penandaan angka "tipikal", larangan mengarang fakta/URL, serta kaitan wajib dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED).

## 2. Aspek Penting yang Terlewat (Celah Cakupan)
Karena targetnya adalah riset IoT **semua aspek**, beberapa area fundamental belum punya "rumah" yang jelas:

1. **Firmware, RTOS, dan Rekayasa Perangkat Lunak Tertanam (*Embedded Software*)**
   - Ada celah besar antara Bab 02 (hardware) dan Bab 04 (protokol): belum ada pembahasan eksplisit tentang *bare-metal* vs *RTOS* (FreeRTOS — yang secara bawaan dipakai ESP32/ESP-IDF — dan Zephyr), *toolchain* (Arduino IDE, PlatformIO, ESP-IDF, MicroPython), pola firmware andal (*non-blocking* / *state machine*, *watchdog timer*, manajemen memori/heap, *auto-reconnect*), serta alat *debugging* (serial monitor, *logic analyzer*, JTAG/SWD).
2. **Antarmuka Level Papan & Pengkondisian Sinyal (*Board-Level Interfacing*)**
   - Bab 02 menyebut MCU, sensor, dan aktuator, tetapi belum mencantumkan bus lokal (GPIO, ADC/DAC, PWM, I2C, SPI, UART, 1-Wire, CAN bus), *logic level shifter* (3,3 V vs 5 V — penyebab kerusakan paling umum di praktik SMK), isolasi optocoupler/driver relai, dan proteksi ESD/lonjakan arus.
3. **Siklus Hidup Perangkat & Operasional Lapangan (*Fleet Operations*)**
   - Di luar OTA di Bab 05, belum tergambar proses *provisioning* massal, kalibrasi sensor berkala (*sensor drift*), strategi *offline resilience* (*store-and-forward* saat koneksi putus), *monitoring* kesehatan armada, serta *decommissioning* & isu limbah elektronik (*e-waste*/keberlanjutan).
4. **Aspek Ekonomi, TCO, & Kelayakan Proyek IoT**
   - Belum ada pembahasan *Bill of Materials* (BOM) prototipe vs produksi, biaya berulang (*OPEX*: kartu SIM M2M/kuota, biaya broker/cloud, pemeliharaan baterai di lapangan), ROI, dan model bisnis (*hardware* vs *IoT-as-a-Service*). Sangat relevan untuk pembelajaran PKK di SMK maupun praktisi industri.
5. **Simulator & Alat Belajar Tanpa Perangkat Fisik**
   - Bagi sekolah/SMK dengan keterbatasan alat, simulator seperti Wokwi, Tinkercad Circuits, atau Cisco Packet Tracer layak masuk di bagian praktik/jalur belajar.
6. **Keandalan Fisik & Lingkungan (EMI/EMC, IP Rating, Termal)**
   - Baru tersirat tipis di "PCB & enclosure" (Bab 02). Perlu disinggung eksplisit agar siswa paham beda prototipe *breadboard* dengan perangkat siap pasang di lapangan.

## 3. Tumpang Tindih (*Overlap*) yang Perlu Batas Tegas
Beberapa topik muncul di dua bab sekaligus. Jika tidak dibatasi saat tahap *review*, isinya rawan berulang atau justru saling bertentangan angkanya:

| Topik | Bab Terkait | Usulan Pembagian Batas |
|---|---|---|
| **Edge Computing** | Bab 01 & Bab 05 | Bab 01: konsep & posisi arsitektur (edge vs fog vs cloud). Bab 05: implementasi runtime, arsitektur data, dan inferensi TinyML. |
| **Digital Twin** | Bab 01 & Bab 07 | Bab 01: definisi & komponen arsitektur. Bab 07: tren adopsi 2025–2027 & studi kasus industri. |
| **Frekuensi LoRa / ISM Indonesia** | Bab 03 & Bab 06 | Bab 03: karakteristik radio, pita frekuensi teknis, jangkauan/propagasi. Bab 06: dasar regulasi, izin kelas, batas daya pancar, dan sertifikasi perangkat. |
| **OTA & Pembaruan Perangkat** | Bab 05 & Bab 06 | Bab 05: manajemen armada, rollout, partisi A/B. Bab 06: keamanan kriptografis (*signed firmware*, *anti-rollback*, verifikasi integritas). |
| **Matter** | Bab 04 & Bab 07 | Bab 04: arsitektur protokol (IPv6, Thread/Wi-Fi, data model). Bab 07: ekosistem produk & tren adopsi *smart home*. |
| **5G RedCap & Satelit IoT** | Bab 03 & Bab 07 | Bab 03: spesifikasi teknis radio & perbandingan kelas perangkat. Bab 07: proyeksi pasar & skenario penggunaan. |
| **IIoT / Modbus / OPC UA / SCADA** | Bab 01, 04, & 07 | Bab 01: definisi IIoT vs IoT/M2M. Bab 04: cara kerja protokol Modbus & OPC UA. Bab 07: integrasi sistem PLC/SCADA di pabrik. |

## 4. Catatan Struktur & Risiko Eksekusi
1. **Bab 05 terlalu padat (*overloaded*)**: Mencakup 3 broker, 6 platform, 2 TSDB, Grafana, *stream processing*, *edge computing*, AI/TinyML, dan OTA/*device management* dalam 1.500–3.000 kata berisiko membuat semuanya serba dangkal. Bab 02 dan Bab 03 juga cukup padat sehingga tabel perbandingan harus dimanfaatkan maksimal.
2. **Risiko repetisi di bagian "Kaitan dengan praktik SMK"**: Karena semua bab memakai trio yang sama (ESP8266/ESP32, MQTT, Node-RED), perlu diarahkan saat *review* agar setiap bab memberi sudut pandang spesifik babnya (misalnya Bab 06 fokus ke MQTTS/TLS, kredensial, dan *secure boot* pada ESP32; Bab 03 fokus ke pilihan radio/Wi-Fi/LoRa), bukan mengulang resep dasar sensor-ke-dashboard yang sama.
3. **Pembaruan nomenklatur regulasi Indonesia (akhir 2026)**: Di Indonesia, Kementerian Kominfo telah berubah menjadi **Kementerian Komunikasi dan Digital (Komdigi)** dan Ditjen SDPPI menjadi **Direktorat Jenderal Infrastruktur Digital (DJID)** (perlu verifikasi detail masa transisi dokumen teknis). Pastikan Bab 03, 06, dan 07 konsisten menyebut nama baru sekaligus mencantumkan nama lama agar pembaca tidak bingung mencari rujukan.
4. **Rentang audiens sangat lebar (SMK sampai lanjut)**: Disarankan pada tahap penyuntingan akhir menandai bagian pendalaman (misalnya sub-bagian berlabel "Tingkat Lanjut") agar siswa SMK tidak kewalahan sementara pembaca lanjut tetap mendapat kedalaman teknis.

## 5. Rekomendasi Praktis (Tanpa Menghambat 6 Kimi yang Sudah Berjalan)
- **Opsi minimal (tetap 7 bab)**: Saat tahap review/revisi, sisipkan topik yang terlewat ke bab paling dekat:
  - Bus I2C/SPI/UART, *level shifting*, IP rating, dan pengantar singkat firmware/RTOS → **Bab 02**.
  - *Provisioning*, *store-and-forward*, dan manajemen siklus hidup → **Bab 05** (sambil memangkas uraian berulang pada daftar platform).
  - Aspek ekonomi/TCO, *e-waste*, dan simulator SMK (Wokwi/Tinkercad) → **Bab 07** (dan ringkasan jalur belajar di **00-README.md**).
- **Opsi lebih utuh (rekomendasi jika waktu memungkinkan)**: Tambah **1 bab khusus** (misalnya `08-firmware-operasional-ekonomi.md` atau sisipan `02b-firmware-embedded-software.md`) agar *embedded software* dan operasional/bisnis IoT tidak terpinggirkan dan Bab 02/05 tidak sesak.
