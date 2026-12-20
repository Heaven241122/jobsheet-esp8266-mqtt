# Rencana Riset IoT Lengkap (Tim: Claude ketua, Antigravity wakil, Kimi anggota)

Tujuan: satu kumpulan dokumen Markdown berbahasa Indonesia yang membahas IoT dari semua aspek,
rapi, akurat, dan bisa dipahami siswa/guru SMK sampai tingkat lanjut. Akhir 2026.

## Aturan penulisan (berlaku untuk semua bab)
- Bahasa Indonesia baku tapi enak dibaca; istilah teknis Inggris dicetak miring saat pertama muncul.
- Struktur tiap bab: Ringkasan (3-5 kalimat) -> isi bersub-bab -> tabel perbandingan bila relevan
  -> "Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)" -> "Rangkuman poin" -> "Sumber rujukan" (nama dokumen/standar/situs resmi, tanpa mengarang URL).
- Angka teknis (jangkauan, data rate, daya, frekuensi) harus realistis dan diberi catatan "tipikal".
- Diagram pakai blok kode mermaid atau ASCII bila perlu.
- Jangan mengarang fakta; kalau ragu, tulis "perlu verifikasi".
- Panjang target: 1.500-3.000 kata per bab.

## Pembagian
| File | Isi | Penulis |
|---|---|---|
| 01-konsep-sejarah-arsitektur.md | definisi, sejarah, karakteristik, model arsitektur 3/4/5 lapis, edge/fog/cloud, digital twin, M2M vs IoT vs IIoT | kimi-1 |
| 02-hardware.md | MCU & SoC (ESP8266/ESP32 varian, STM32, nRF52, RP2040/2350, Arduino), SBC (Raspberry Pi), sensor, aktuator, catu daya & hemat energi (deep sleep, baterai, energy harvesting), PCB & enclosure | kimi-2 |
| 03-konektivitas.md | Wi-Fi (termasuk Wi-Fi 6/HaLow), BLE, Zigbee, Thread, Z-Wave, LoRa/LoRaWAN, Sigfox, NB-IoT, LTE-M, 5G RedCap, satelit IoT, RS-485/Ethernet; tabel jangkauan/daya/data rate; frekuensi di Indonesia | kimi-3 |
| 04-protokol.md | MQTT (QoS, retain, LWT, MQTT 5, Sparkplug B), CoAP, HTTP/REST, WebSocket, AMQP, LwM2M, Matter, OPC UA, Modbus RTU/TCP, format data JSON/CBOR/Protobuf | kimi-4 |
| 05-platform-data-analitik.md | broker (Mosquitto, EMQX, HiveMQ), platform (AWS IoT Core, Azure IoT Hub, ThingsBoard, Blynk, Home Assistant, Node-RED), database time-series (InfluxDB, TimescaleDB), visualisasi (Grafana), stream processing, edge computing, AI/TinyML, OTA & device management | kimi-5 |
| 06-keamanan-standar-regulasi.md | ancaman (Mirai dll), OWASP IoT Top 10, TLS/mTLS, secure boot, flash encryption, sertifikat, update aman, segmentasi jaringan; standar (ETSI EN 303 645, IEC 62443, NIST IR 8259, ISO/IEC 30141); regulasi Indonesia (sertifikasi perangkat telekomunikasi, TKDN, frekuensi LoRa AS923, UU PDP No.27/2022); privasi | agy (wakil) |
| 07-aplikasi-tren-karier.md | aplikasi: smart home, IIoT/Industri 4.0 (PLC, SCADA), smart agriculture, smart city, kesehatan, logistik, energi; studi kasus Indonesia; tren 2025-2027 (AIoT, Matter, 5G RedCap, satelit, digital twin); karier & jalur belajar SMK -> kerja/kuliah, sertifikasi, roadmap proyek | kimi-6 |
| 00-README.md, 99-glosarium.md | pengantar, peta dokumen, ringkasan eksekutif, glosarium, konsistensi | Claude (ketua) |

## Alur diskusi
1. Wakil menilai rencana ini (kekurangan aspek? pembagian?).
2. Anggota menulis paralel; Claude menyusun README + glosarium.
3. Wakil mereview semua bab (fokus kesalahan teknis), Claude memutuskan & memperbaiki.
