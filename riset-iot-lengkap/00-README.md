# Riset IoT Lengkap: Semua Aspek *Internet of Things*

Kumpulan dokumen berbahasa Indonesia yang membahas IoT dari ujung ke ujung: konsep, perangkat keras, radio, protokol, platform data, keamanan dan regulasi Indonesia, firmware, operasional dan ekonomi, sampai aplikasi, tren, dan karier.
Sasaran pembaca: siswa dan guru SMK (TKJ, Elektronika, Mekatronika, Otomasi) sampai praktisi pemula–menengah. Disusun Desember 2026.

Disusun lewat diskusi tim AI:
- **Claude**: ketua; perencanaan, bab 08, glosarium, penyuntingan, dan pemeriksaan akhir.
- **Antigravity**: wakil; penilaian rencana, bab 06, dan review teknis.
- **Kimi** (6 anggota): bab 01–05, 07, dan 09.

---

## Peta dokumen

| Bab | File | Isi singkat | ± Kata |
|---|---|---|---|
| 01 | [01-konsep-sejarah-arsitektur.md](01-konsep-sejarah-arsitektur.md) | Definisi (ITU-T Y.4000), sejarah (CMU 1982, Kevin Ashton 1999), karakteristik, arsitektur 3/4/5 lapis, edge–fog–cloud, digital twin, M2M vs IoT vs IIoT | 2.200 |
| 02 | [02-hardware.md](02-hardware.md) | MCU/SoC (ESP8266, keluarga ESP32, STM32, nRF52, RP2040/RP2350), SBC, sensor, aktuator, antarmuka (GPIO, ADC, I2C, SPI, UART, CAN), level 3,3 V/5 V, catu daya & hemat energi, PCB, enclosure, IP rating, EMC | 3.000 |
| 03 | [03-konektivitas.md](03-konektivitas.md) | Wi-Fi (6/HaLow), BLE, Zigbee, Thread, Z-Wave, LoRa/LoRaWAN (AS923-2), Sigfox, NB-IoT, LTE-M, 5G RedCap, satelit, RS-485/Ethernet, tabel perbandingan | 3.000 |
| 04 | [04-protokol.md](04-protokol.md) | MQTT (QoS, retain, LWT, MQTT 5, Sparkplug B), CoAP, HTTP/REST, WebSocket, AMQP, LwM2M, Matter, OPC UA, Modbus, JSON/CBOR/Protobuf | 3.000 |
| 05 | [05-platform-data-analitik.md](05-platform-data-analitik.md) | Broker (Mosquitto, EMQX, HiveMQ), platform cloud & open source, Node-RED, time-series DB, Grafana, stream processing, edge runtime, TinyML, OTA rollout | 3.000 |
| 06 | [06-keamanan-standar-regulasi.md](06-keamanan-standar-regulasi.md) | Ancaman (Mirai), OWASP IoT Top 10, TLS/mTLS, secure boot, flash encryption, secure OTA, segmentasi; ETSI EN 303 645, IEC 62443, NIST IR 8259, ISO/IEC 30141; regulasi Indonesia (sertifikasi Komdigi, TKDN, frekuensi, UU PDP) | 2.900 |
| 07 | [07-aplikasi-tren-karier.md](07-aplikasi-tren-karier.md) | Aplikasi tujuh sektor, studi kasus Indonesia (JAKI, meter pintar LoRa Bali, K-Smart Farm), tren 2025–2027, karier, sertifikasi, simulator, roadmap proyek | 3.000 |
| 08 | [08-firmware-embedded.md](08-firmware-embedded.md) | Toolchain (Arduino, PlatformIO, ESP-IDF, MicroPython, Zephyr), bare-metal vs FreeRTOS, non-blocking, state machine, watchdog, memori, NVS/LittleFS, deep sleep, provisioning, OTA rollback, debugging | 2.500 |
| 09 | [09-operasional-ekonomi.md](09-operasional-ekonomi.md) | Siklus hidup perangkat, provisioning massal, kalibrasi, store-and-forward, fleet monitoring, decommissioning, e-waste, BOM, OPEX, TCO, ROI, model bisnis, kaitan PKK | 2.700 |
| 99 | [99-glosarium.md](99-glosarium.md) | ±60 istilah penting dan rujukan babnya | — |

File pendukung: `_rencana.md` (rencana tim), `_penilaian-wakil.md` (penilaian rencana oleh Antigravity), dan `_review-wakil.md` (review teknis yang semua temuannya sudah diperbaiki).

---

## Ringkasan eksekutif: IoT dalam 10 poin

1. **IoT = benda + data + tindakan.** Nilainya bukan pada "terhubung ke internet", melainkan pada keputusan dan aksi yang lahir dari data sensor (bab 01, 07).
2. **Arsitektur berlapis**: persepsi → jaringan → pemrosesan/middleware → aplikasi → bisnis. Keamanan dan manajemen perangkat melintasi semua lapis (bab 01).
3. **Pemrosesan tersebar**: keputusan cepat dan fungsi keselamatan di *edge*, koordinasi lokal di *fog*, analitik dan skala besar di *cloud* (bab 01, 05).
4. **Perangkat keras**: ESP32 menjadi titik awal paling praktis karena murah, ber-Wi-Fi/BLE, dan punya fitur keamanan. Perhatikan level tegangan 3,3 V, driver relay, dan perlindungan fisik sebelum dipasang di lapangan (bab 02).
5. **Pilih radio sesuai kebutuhan**: Wi-Fi untuk data besar dengan listrik tersedia; BLE/Zigbee/Thread untuk jarak dekat dan hemat daya; LoRaWAN (Indonesia AS923-2, 920–923 MHz) atau NB-IoT/LTE-M untuk jarak jauh dan baterai (bab 03).
6. **MQTT + JSON** adalah kombinasi awal paling praktis. Pahami QoS, *retain*, dan LWT. Di industri, Modbus dan OPC UA tetap dominan, dan Sparkplug B menjembatani keduanya dengan MQTT (bab 04).
7. **Data perlu rumah**: broker, basis data *time-series*, dashboard, serta manajemen perangkat dan OTA. Node-RED cocok untuk menyatukan semuanya di tingkat sekolah (bab 05).
8. **Keamanan sejak awal**: tanpa password bawaan, TLS (MQTTS 8883), identitas unik per perangkat, firmware bertanda tangan, dan segmentasi jaringan. Di Indonesia, perhatikan sertifikasi perangkat (Komdigi), frekuensi yang benar, dan UU PDP No. 27/2022 (bab 06).
9. **Firmware menentukan keandalan**: non-blocking, *auto-reconnect* dengan *backoff*, watchdog, *fail-safe* aktuator, pemantauan heap, dan OTA dengan rollback (bab 08).
10. **Biaya sebenarnya ada di operasional**: kuota/SIM, cloud, ganti baterai, kalibrasi, dan kunjungan lapangan sering melampaui harga perangkat. Hitung TCO dan ROI sebelum skala besar (bab 09).

---

## Jalur membaca yang disarankan

| Pembaca | Urutan bab |
|---|---|
| Siswa SMK pemula | 01 → 02 → 04 (bagian MQTT) → 08 (§4, §12) → 07 (§5–6) |
| Guru / penyusun jobsheet | 00 → 01 → 04 → 05 → 06 (§7) → 08 → 07 |
| Proyek tugas akhir / LKS | 02 → 03 → 04 → 05 → 06 → 08 → 09 |
| Industri / IIoT | 01 (§7) → 04 (Modbus, OPC UA, Sparkplug) → 06 (IEC 62443) → 07 (§2.2) → 09 |
| Wirausaha produk IoT | 02 → 03 → 06 (regulasi) → 09 → 07 |

---

## Catatan keakuratan

- Angka teknis (arus, jangkauan, data rate, harga) adalah nilai **tipikal**. Selalu rujuk *datasheet* dan kondisi nyata.
- Bagian regulasi Indonesia yang berpotensi berubah pada 2025–2026 diberi tanda **[perlu verifikasi]**. Cek peraturan terbaru di situs Komdigi, Kemenperin, dan JDIH sebelum dipakai untuk keputusan bisnis atau hukum.
- Nama lembaga: **Kementerian Komunikasi dan Digital (Komdigi)**, dulu Kementerian Kominfo.
- Beberapa standar sudah punya edisi baru, misalnya ISO/IEC 30141 edisi 2024. Rujuk edisi terbaru bila tersedia.
- Tautan di dokumen sudah dicek pada 21 Desember 2026. Sebagian situs (ISO, CSA, Raspberry Pi) memblokir akses otomatis, tetapi alamatnya valid bila dibuka lewat peramban.
