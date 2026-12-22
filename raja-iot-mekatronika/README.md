# Raja IoT Mekatronika

Paket belajar untuk menjadi **ahli IoT industri (IIoT) dari bidang mekatronika**: peta jalan 12 bulan, strategi reputasi dan karier, lima jobsheet tingkat menengah–mahir (seri M), dan proyek akhir *mini-SCADA*. Disusun Desember 2026 untuk tahun belajar 2027.

Mulai dari **[00-roadmap-raja-iot.md](00-roadmap-raja-iot.md)**. Dokumen itu menjelaskan arti "raja", lima tingkat penguasaan beserta ujian naik tingkatnya, jadwal per bulan, daftar belanja, dan cara semua materi di repo ini saling terhubung.

## Isi

| File / folder | Isi |
|---|---|
| [00-roadmap-raja-iot.md](00-roadmap-raja-iot.md) | Peta jalan: 5 tingkat (Prajurit → Ksatria → Panglima → Patih → Raja), checklist skill, proyek bukti, ujian naik tingkat, rencana 12 bulan, daftar belanja, aturan keselamatan |
| [01-jalan-reputasi-karier.md](01-jalan-reputasi-karier.md) | Portofolio GitHub, lomba (LKS, Technocorner, dll.), sertifikasi otomasi/IIoT, komunitas, konten dan mengajar, tiga jalur karier, target 12 bulan |
| [jobsheet/JS-M01-modbus-rtu-rs485.md](jobsheet/JS-M01-modbus-rtu-rs485.md) | Modbus RTU lewat RS-485: ESP32 + MAX3485 membaca sensor XY-MD02 (fungsi 04), kirim JSON ke MQTT |
| [jobsheet/JS-M02-sensor-4-20ma.md](jobsheet/JS-M02-sensor-4-20ma.md) | Sensor industri 4–20 mA: shunt 150 Ω + ADS1115, level tangki, diagnosis NAMUR NE43, proteksi input |
| [jobsheet/JS-M03-stepper-mqtt-failsafe.md](jobsheet/JS-M03-stepper-mqtt-failsafe.md) | Stepper lewat MQTT: homing 3 tahap, limit switch NC, e-stop hardwired yang terkunci, reset manual |
| [jobsheet/JS-M04-pid-motor-dc-encoder.md](jobsheet/JS-M04-pid-motor-dc-encoder.md) | PID kecepatan motor DC berencoder: anti-windup, proteksi stall, tuning dari dashboard |
| [jobsheet/JS-M05-getaran-predictive-maintenance.md](jobsheet/JS-M05-getaran-predictive-maintenance.md) | Getaran motor: sampling blok 1 kHz, RMS + FFT, alarm berbasis baseline |
| [capstone-mini-scada/](capstone-mini-scada/) | Proyek akhir "mini pabrik": Docker (Mosquitto, Node-RED, InfluxDB, Telegraf, Grafana), firmware ESP32 PlatformIO modular, simulator Python |
| `_catatan/` | Rencana tim, penilaian dan review teknis oleh wakil |

## Kontrak bersama

Semua jobsheet seri M dan capstone memakai aturan yang sama, sehingga bisa digabung menjadi satu sistem:

- **Topik MQTT:** `pabrik/<area>/<perangkat>/<jenis>`, dengan `jenis` = `telemetry`, `state`, `cmd`, `alarm`, atau `status`. `status` adalah LWT *retained* (`online`/`offline`).
- **Payload JSON** minimal berisi `ts_ms` dan `quality` (`good`/`fault`).
- **Broker** selalu memakai akun dan kata sandi (`allow_anonymous false`).
- **Board:** ESP32 DevKit V1, Arduino core 3.x (juga lolos kompilasi di 4.0.0). Peta pin standar: I2C 21/22, UART2 16/17 (DE/RE di 4), SPI 23/19/18/25. GPIO 1, 3, 5, 12, 14 dan 15 tidak dipakai untuk motor atau relai.

Rinciannya ada di [`_catatan/_rencana.md`](_catatan/_rencana.md) bagian "Kontrak bersama".

## Status pengujian (baca ini dulu)

Hasil uji di komputer penyusun (22 Desember 2026):

| Yang diuji | Hasil |
|---|---|
| Kode lengkap JS-M01–M05, dikompilasi dengan Arduino CLI pada **core esp32 3.3.13** | 5/5 lolos, **0 error, 0 warning** (flash 70–72 %) |
| Kode yang sama pada **core esp32 4.0.0** (versi terbaru di Boards Manager) | 5/5 lolos, **0 error, 0 warning** (flash 74–76 %) |
| Firmware capstone, `pio run` | `[SUCCESS]`, RAM 16,0 %, flash 76,0 % |
| Simulator capstone, `pytest -q` | **19 passed** |
| Stack Docker capstone (`docker compose up`) | **Belum diuji**: Docker belum terpasang |
| Semua kode di papan ESP32 dan sensor asli | **Belum diuji** |

Lolos kompilasi berarti kodenya benar secara bahasa dan pustaka, **bukan** berarti alatnya pasti bekerja. Sebelum dipakai mengajar:

1. Flash ke papan ESP32 asli dan coba setiap jobsheet dengan alatnya.
2. Jalankan `docker compose up` untuk stack capstone.
3. Cocokkan alamat register XY-MD02 dan parameter sensor dengan datasheet unit yang kamu beli.
4. Uji semua fungsi keselamatan (e-stop, limit, stall, putus kabel) **tanpa beban berbahaya** dulu.

Di Windows, `pio run` pertama bisa gagal karena batas panjang path. Solusinya ada di [`capstone-mini-scada/README.md`](capstone-mini-scada/README.md) bagian "Keterbatasan & catatan uji".

Catat hasilnya. Ini sekaligus menjadi bukti portofolio pertamamu.

## Disusun oleh tim AI

- **Claude:** ketua; rencana, kontrak bersama, roadmap, penyuntingan, pemeriksaan akhir, perbaikan JS-M01/M03/M05.
- **Antigravity:** wakil; penilaian rencana, bab 01, review teknis semua materi, migrasi JS-M03.
- **Qoder:** anggota senior; capstone mini-SCADA dan penyelesaian JS-M02/M04.
- **Kimi** (5 anggota): draf JS-M01–M05. Kuota 5 jam Kimi PRO habis sebelum revisi terakhir selesai, sehingga sisa pekerjaannya diambil alih anggota lain.
