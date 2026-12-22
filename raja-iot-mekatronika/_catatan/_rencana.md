# Rencana Tim: "Jadikan saya RAJA IoT dari bidang mekatronika"

Disusun oleh Claude (ketua), 22 Desember 2026.

## Tafsiran tugas

"Raja IoT mekatronika" = menguasai **IoT industri (IIoT) untuk sistem mekatronika**, yaitu sensor industri, aktuator/motor, protokol lapangan, PLC, SCADA/dashboard, data, perawatan prediktif, dan keamanan, lalu **membuktikannya** lewat portofolio dan reputasi.

Materi yang SUDAH ada di repo GW (jangan diulang, cukup dirujuk):
- `jobsheet-esp8266-smk/` JS01–JS12: dasar ESP8266 (web server, sensor dasar, OLED, PWM, Telegram, deep sleep).
- `Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`: MQTT + Node-RED + VPN.
- `iot-cp1e-e20-esp32/`: PLC CP1E-E20SDR-A lewat jembatan I/O ESP32.
- `riset-iot-plc-omron/` dan `riset-iot-lengkap/` bab 01–09: teori IoT lengkap.

Celah yang diisi tugas ini: level menengah–mahir khas mekatronika (Modbus RS-485, sinyal 4–20 mA, kontrol motor, PID, getaran/perawatan prediktif, stack SCADA), peta jalan bertahap, dan strategi reputasi.

## Batasan perangkat user

- PLC: Omron **CP1E-E20SDR-A** (hanya USB, output relay, tanpa RS-232/Ethernet/option board). Integrasi PLC hanya lewat jembatan I/O ESP32 (lihat `iot-cp1e-e20-esp32/`).
- MCU utama untuk materi baru: **ESP32 DevKit V1 (ESP32-WROOM-32)**.
- Aturan pin ESP32 (wajib dipatuhi semua jobsheet): hindari pin strapping GPIO0, 2, 5, 12, 15 untuk input/beban saat boot; GPIO34–39 hanya input (tanpa pull-up internal); ADC2 tidak bisa dipakai bersama Wi-Fi, jadi pakai ADC1 (GPIO32–39); GPIO6–11 terpakai flash; logika 3,3 V (pakai level shifter/optocoupler untuk 5 V/24 V).
- Keselamatan: tegangan 220 VAC dan 24 VDC industri; e-stop dan fail-safe aktuator harus dibahas.

## Struktur output (`raja-iot-mekatronika/`)

| File | Pengerja |
|---|---|
| `README.md` (indeks) | Claude |
| `00-roadmap-raja-iot.md`: 5 tingkat penguasaan, checklist skill, rencana 12 bulan, daftar belanja, peta ke materi yang ada | Claude |
| `01-jalan-reputasi-karier.md`: portofolio, lomba (LKS dsb.), sertifikasi, komunitas, konten, cara dikenal | Antigravity |
| `jobsheet/JS-M01-modbus-rtu-rs485.md`: ESP32 + MAX485 membaca sensor Modbus RTU (mis. XY-MD02 / PZEM-016) → MQTT | Kimi-1 |
| `jobsheet/JS-M02-sensor-4-20ma.md`: sensor industri 4–20 mA ke ESP32 (resistor shunt + ADS1115), monitoring level tangki | Kimi-2 |
| `jobsheet/JS-M03-stepper-mqtt-failsafe.md`: motor stepper (A4988/TMC2208) dikendalikan MQTT/Node-RED, limit switch, homing, e-stop | Kimi-3 |
| `jobsheet/JS-M04-pid-motor-dc-encoder.md`: kontrol kecepatan motor DC berencoder dengan PID, tuning dari dashboard | Kimi-4 |
| `jobsheet/JS-M05-getaran-predictive-maintenance.md`: getaran motor (MPU6050/ADXL345) → RMS/FFT di ESP32 → alarm MQTT | Kimi-5 |
| `capstone-mini-scada/`: proyek akhir "mini pabrik": stack Docker (Mosquitto, Node-RED, InfluxDB, Grafana), firmware ESP32 PlatformIO modular (Modbus, MQTT, OTA, watchdog), simulator Python agar bisa diuji tanpa hardware | Qoder |
| `_catatan/_penilaian-wakil.md`, `_catatan/_review-wakil.md` | Antigravity |

Tidak ada dua agen yang menulis file yang sama.

## Format jobsheet (samakan dengan `jobsheet-esp8266-smk/JS09-web-server-ds18b20.md`)

1. Identitas · 2. Tujuan · 3. Dasar Teori Singkat · 4. Alat dan Bahan · 5. Skema Rangkaian (+ tabel koneksi pin) · 6. Langkah Kerja · 7. Kode Program Lengkap (+ cara kerja) · 8. Tabel Pengamatan · 9. Pertanyaan · 10. Kesimpulan · 11. Troubleshooting · 12. Sumber. Tambahan untuk seri M: **Catatan Keselamatan** (setelah Alat dan Bahan) dan **Tantangan Level Raja** (sebelum Kesimpulan).

## Kontrak bersama (ditambahkan setelah penilaian wakil)

- **Topik MQTT:** `pabrik/<area>/<perangkat>/<jenis>`, dengan `jenis` = `telemetry` | `state` | `cmd` | `alarm` | `status`. `status` = LWT retained (`online`/`offline`).
- **Payload JSON minimal:** `{"ts_ms": ..., "value": ..., "unit": "...", "quality": "good"|"fault"}`. Telemetry boleh berisi banyak field.
- **Perangkat:** M01 `pabrik/lab/xymd02`, M02 `pabrik/lab/tangki1`, M03 `pabrik/lab/stepper1`, M04 `pabrik/lab/motordc1`, M05 `pabrik/lab/getaran1`, capstone `pabrik/konveyor1/<perangkat>`, PLC `pabrik/plc1/cp1e`.
- **Peta pin standar DevKit V1:** I2C SDA 21 / SCL 22; UART2 RX 16 / TX 17 (DE/RE RS-485 di GPIO4); SPI VSPI MOSI 23 / MISO 19 / SCK 18 / CS 25; I/O aman 4, 13, 25, 26, 27, 32, 33; input saja 34, 35, 36, 39 (pull-up eksternal). Hindari GPIO1/3 (UART0), 5/14/15 (glitch saat boot) untuk motor/relay, 12 (strapping tegangan flash). ADC1 valid: 32–36, 39.
- **Waktu praktikum seri M:** 4–6 × 45 menit.

## Urutan

1. Semua mulai paralel. Wakil menilai rencana ini dulu; koreksi penting diteruskan ke anggota.
2. Claude menulis roadmap sambil menunggu.
3. Claude memeriksa semua hasil → wakil mereview teknis → perbaikan.
4. Claude menulis README, melapor ke user. Commit lokal ya; **push ke GitHub hanya setelah user setuju**.
