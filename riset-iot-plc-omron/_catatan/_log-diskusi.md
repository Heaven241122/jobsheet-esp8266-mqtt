# Log Diskusi Ketua (Claude) ↔ Wakil (Antigravity) — 20 Desember 2026

Ringkasan kronologis semua yang dicoba, termasuk yang gagal dan klaim yang dikoreksi. Ini bahan bagian "Apa saja yang sudah kami coba" di laporan.

## Ronde 0 — Persiapan (ketua)
- Menulis brief (`_brief.md`) dengan tafsiran awal: zero latency mutlak mustahil → target "latensi end-to-end serendah mungkin dan deterministik, orde milidetik di LAN".
- Mengecek perangkat di laptop user: Node.js, Node-RED, Mosquitto, Python, Docker **tidak terpasang**; hanya PowerShell/.NET dan WSL. Akibatnya percobaan dibuat dengan PowerShell.
- Riset independen ketua sebelum membaca hasil wakil (tabel V1–V11 di `_verifikasi-ketua.md`). Satu dugaan awal ketua terbukti **salah** dan dicatat: "CP1E-N□□S1 punya Ethernet bawaan" → salah, port bawaannya RS-232C + RS-485.

## Ronde 1 — Riset wakil (`_riset-wakil.md`)
- Wakil menyusun matriks seri PLC, gateway, protokol, angka latensi, harga, 3 arsitektur.
- Wakil memberi **3 kritik** atas tafsiran ketua, semuanya **diterima**:
  1. Jebakan CP1E-E (tanpa RS-232C, tanpa slot option board, USB tanpa driver Linux).
  2. Istilah "deterministik" kurang tepat untuk Node-RED/Wi-Fi/TCP → pakai "near-real-time".
  3. Jangan hanya polling → pakai push event-driven.

## Ronde 1 — Verifikasi ketua (tabel W1–W12)
- Terkonfirmasi: CIF41 v2.0+ untuk CP1E N30/40/60/NA20; CIF41 tidak bisa di CP2E; syarat versi SYSMAC-XR020.
- Masalah ditemukan:
  - Hampir semua sumber wakil berupa tautan redirect `vertexaisearch.cloud.google.com` → tidak bisa dicek pembaca → **ditolak, wajib diganti**.
  - Konflik: OPC UA di NX1P2.
  - Klaim MQTT XR020 untuk NJ tidak ada di katalog.
  - Push `@SEND(090)` butuh gateway yang berperan sebagai node FINS.
  - Angka MQTT-over-WebSocket 15–45 ms tidak bersumber.
- Upaya ketua yang gagal: halaman ia.omron.com menolak akses otomatis (HTTP 403); manual W588 berhasil diunduh (4,8 MB) tetapi **PDF terenkripsi** sehingga teksnya tidak bisa dibaca otomatis oleh ketua.

## Ronde 2 — Tindak lanjut wakil (`_riset-wakil-2.md`)
- Semua URL diganti URL asli; ketua mengecek acak 6 URL → semua HTTP 200.
- NX1P2 OPC UA: wakil membaca W588-E1-13 (Okt 2024) → NX1P2 **tidak tercantum**; OPC UA server hanya NX701 (≥1.24), NX502 (≥1.60/1.66), NX102 (≥1.30), NJ501-1□00 (≥1.17). Ketua menerima dengan catatan: dibaca wakil dari PDF, ketua tidak bisa membuka PDF terenkripsi → pembaca disarankan cek di Sysmac Studio saat memilih PLC.
- XR020 MQTT: wakil **mencabut** klaim NJ; hanya NX1P2, NX102, NX502.
- Push SEND(090): tidak ada node Node-RED "FINS server" siap pakai → pakai node `udp in` port 9600 + parser JavaScript; Control Word bit 15 = 1 ("No response required") untuk fire-and-forget; di LAN lokal routing table tidak wajib (node FINS = oktet terakhir IP).
- Angka WebSocket & Tailscale dalam ms diturunkan menjadi [PERKIRAAN]; Nagle 40 ms diberi sumber primer; benchmark EMQX ditandai data vendor.
- CP1E-E□□S (E14S–E60S) juga tanpa RS-232C/slot; **CP1E N30/40/60 S dan S1 juga tanpa slot option board** (tidak bisa CIF41); CP1E-N/NA/S/S1 mendukung Modbus-RTU Easy Master.
- Temuan baru wakil: **input time constant default CP1E 8 ms** → bisa diturunkan agar input fisik lebih cepat terbaca.

## Percobaan nyata ketua (`_percobaan.md`)
- P1: simulasi FINS/UDP loopback (median 0,18 ms; p99 0,97 ms; maks 15 ms).
- P2: ping router LAN kabel (1–6 ms).
- P3: polling vs push (polling 50 ms median 28 ms; polling 10 ms & "1 ms" median ±8 ms karena timer Windows ±15,6 ms; push median 0,15 ms).

## Keputusan ketua
1. Istilah di laporan: "zero latency" diartikan **latensi yang tidak terasa (near-real-time)** dengan anggaran per tahap; tetap jujur bahwa nol mutlak mustahil.
2. Kontrol cepat/keselamatan tetap di dalam PLC; IoT untuk monitoring & perintah non-kritis.
3. Rekomendasi utama: PLC ber-Ethernet + kabel LAN + **push event-driven** (SEND FINS/UDP untuk seri CP ber-Ethernet, MQTT XR020 untuk NX1P2/NX102) ke gateway Linux lokal (STB Armbian/Raspberry Pi) dengan Mosquitto QoS 0; polling hanya cadangan/sinkronisasi berkala.
4. Langkah 0 untuk user: **cek kode model PLC** di badan PLC, karena jalur yang mungkin sangat tergantung model.

## Ronde 3 — Tanggapan wakil atas keputusan ketua (semua DITERIMA ketua)
1. Keputusan 1 & 2: setuju penuh (selaras bukti P1/P3).
2. Keputusan 3: setuju; daftar MQTT XR020 harus lengkap **NX1P2, NX102, NX502**. Jalur **serial 115.200 bps** (ESP32 + MAX3232/MAX485 atau STB + USB-RS232/485) tetap ditonjolkan sebagai alternatif nyata untuk PLC tanpa Ethernet, supaya SMK tidak terpaksa membeli CP1W-CIF41 (±Rp2 juta).
3. QoS 0 + SEND fire-and-forget **hanya untuk telemetri cepat**; perintah tulis dan alarm pakai **QoS 1 / ber-ACK**, ditambah polling berkala untuk sinkronisasi, agar paket UDP yang hilang tidak membuat dashboard tidak sinkron.
4. Langkah 0 diperluas: cek **kode model dan Unit Version** (nameplate atau software), karena menentukan syarat CIF41 v2.0+, XR020 ≥ 1.46, dan RPI NX1P2.
5. Sikap ketua soal W588 terenkripsi (sarankan cek di Sysmac Studio): setuju.