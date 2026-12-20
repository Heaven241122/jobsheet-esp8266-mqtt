# Laporan Riset IoT PLC Omron dengan Target “Zero Latency”

**Untuk:** guru dan teknisi SMK  
**Tanggal bahan riset dan percobaan:** 20 Desember 2026  
**Ruang lingkup:** CP1E, CP1L, CP1H, CP2E, NX1P2, dan NJ; gateway murah; MQTT; Node-RED; Tailscale

> **Kesimpulan utama:** latensi nol mutlak mustahil. Target yang masuk akal adalah data terasa langsung sampai (*near-real-time*), dengan latensi serendah dan sestabil mungkin. Kontrol cepat dan keselamatan tetap di dalam PLC; IoT dipakai untuk monitoring, pencatatan, dan perintah non-kritis.

**Cara membaca laporan:**

- **Terkonfirmasi** berarti ada manual resmi, katalog resmi, dokumentasi resmi, atau hasil percobaan yang disebutkan.
- **[PERKIRAAN]** berarti angka atau rancangan belum diukur dengan PLC asli.
- Angka harga adalah **[PERKIRAAN HARGA PASAR INDONESIA, Desember 2026]**, bukan penawaran toko yang tetap.
- Kode sumber seperti **[S1]** merujuk ke Daftar Sumber di bagian akhir.

---

## 1. Ringkasan singkat

### Jawaban langsung

**“Zero latency” dalam arti 0 ms tidak mungkin dicapai.** Sensor, filter input, waktu scan PLC, komunikasi, sistem operasi gateway, broker MQTT, dan jaringan semuanya membutuhkan waktu.

Yang dapat dicapai adalah:

- **Sekitar 3–10 ms [PERKIRAAN]** untuk jalur Ethernet berbasis event pada NX/NJ di LAN.
- **Sekitar 5–15 ms [PERKIRAAN]** untuk CP1L-EL/EM atau CP2E-N dengan push FINS/UDP di LAN.
- **Sekitar 12–38 ms [PERKIRAAN]** untuk gateway serial berkecepatan 115.200 bps, bergantung penggunaan Ethernet atau Wi-Fi.
- **Di bawah 50 ms p95 di LAN [target praktis, bukan jaminan]** sudah layak disebut terasa instan untuk dashboard SMK.
- Akses internet atau VPN menambah waktu tempuh jaringan; angka LAN di atas tidak termasuk perjalanan internet.

Rekomendasi utama adalah **PLC ber-Ethernet + kabel LAN + push event-driven + gateway Linux lokal + MQTT QoS 0 untuk telemetri**. Perintah tulis dan alarm memakai **QoS 1 atau jalur ber-ACK**, disertai polling berkala untuk sinkronisasi.

Untuk PLC tanpa Ethernet, **serial 115.200 bps adalah alternatif nyata** melalui ESP32 + MAX3232/MAX485 atau STB + USB-RS-232/485. Jalur ini mencegah SMK terpaksa membeli CIF41 seharga sekitar Rp2 juta hanya untuk mengejar latensi lebih rendah.

### Rekomendasi per jenis PLC

| PLC yang ditemukan | Rekomendasi singkat |
|---|---|
| **CP1E-E atau CP1E-E……S** | Hanya ada USB programming; tidak ada serial atau slot option board. Pilihan praktis: bridge PC Windows yang sudah memiliki driver Omron, atau pembacaan beberapa status lewat I/O tambahan. Keduanya perlu diuji; jangan membeli CIF41 karena tidak dapat dipasang. |
| **CP1E-N14/N20** | Gunakan RS-232C bawaan ke ESP32/MAX3232 atau USB-RS-232 ke gateway Linux. Tidak ada slot option board. |
| **CP1E-N30/40/60 non-S dan NA20** | RS-232C adalah jalur termurah. Untuk Ethernet, CIF41 versi 2.0 atau lebih baru dapat dipasang; cek versi software pemrograman. |
| **CP1E-N30/40/60S/S1** | Gunakan serial bawaan. S1 memiliki RS-232C dan RS-485, **bukan Ethernet bawaan**. Tipe S/S1 tidak memiliki slot option board. |
| **CP1L-L/M dan CP1H** | Serial paling hemat bila board sudah tersedia; Ethernet lewat CIF41 lebih baik untuk latensi rendah. |
| **CP1L-EL/EM** | Gunakan Ethernet bawaan, FINS/UDP, dan push `SEND(090)` untuk perubahan penting. |
| **CP2E-S** | Gunakan serial bawaan dengan Host Link atau Modbus RTU melalui gateway. |
| **CP2E-N** | Gunakan dua port Ethernet bawaan, FINS/UDP, dan push `SEND(090)`; Modbus TCP tersedia lewat Function Block resmi. |
| **NX1P2** | Pilihan terbaik: MQTT langsung dengan `SYSMAC-XR020` bila versi unit memenuhi syarat, atau FINS/UDP ke gateway. NX1P2 tidak memiliki OPC UA Server bawaan menurut W588-E1-13. |
| **NX102/NX502** | MQTT langsung dengan `SYSMAC-XR020` tersedia pada versi unit yang memenuhi syarat. Daftar lengkap pendukung XR020 adalah NX1P2, NX102, dan NX502. |
| **NJ** | Gunakan FINS/UDP atau EtherNet/IP ke gateway. OPC UA hanya pada model NJ501-1□00 yang memenuhi versi unit. `SYSMAC-XR020` tidak mendukung NJ. |

**Jika model belum diketahui, berhenti di Langkah 0 terlebih dahulu.** Kode kecil seperti E, N, S, S1, EL, EM, atau N pada CP2E menentukan apakah kabel serial, option board, atau Ethernet dapat digunakan.

---

## 2. Arti zero latency dan anggaran latensi per tahap

### Definisi yang dipakai

Dalam laporan ini, “zero latency” diartikan secara praktis sebagai **latensi yang tidak terasa oleh pengguna**, bukan 0 ms secara fisik.

Istilah yang lebih tepat untuk Node-RED, MQTT/TCP, Windows, dan Wi-Fi adalah **near-real-time best-effort**, bukan deterministik keras. Rata-rata yang kecil belum cukup; lonjakan sesekali harus diukur dengan p95, p99, dan nilai maksimum.

### Rantai waktu dari sensor sampai dashboard

```text
Sensor berubah
  → filter/input PLC
  → scan program PLC
  → menunggu polling atau langsung push
  → layanan komunikasi PLC
  → kabel/Wi-Fi
  → parsing gateway
  → broker MQTT
  → Node-RED/dashboard
  → VPN/internet bila diakses dari luar
```

### Anggaran per tahap

| Tahap | Angka atau perilaku | Status |
|---|---|---|
| Filter input CP1E | Default Normal Input Time Constant **8 ms**; pilihan 0, 1, 2, 4, 8, 16, atau 32 ms | **Terkonfirmasi**, W479 [S1] |
| Overhead CP1E | Sekitar **0,4 ms**; instruksi LD minimum **1,19 µs** | **Terkonfirmasi**, W479 [S1] |
| Scan program kecil | CP1E sekitar **2–8 ms**; seri lain sekitar **0,5–5 ms** | **[PERKIRAAN]**, program nyata menentukan hasil |
| Waktu tunggu polling | Rata-rata sekitar **½ interval**, terburuk sekitar **1 interval** | **[PERKIRAAN]** yang juga terlihat pada P3 |
| FINS/UDP per request | NX1P2/NJ **2–8 ms**; CP1L-EL/EM **5–20 ms**; CP2E-N/CIF41 **10–30 ms** | **[PERKIRAAN]**, bukan angka jaminan Omron |
| Host Link sekitar 40 byte request+response pada 9.600 bps | Waktu kabel sekitar **46 ms**; dengan scan sekitar **50–65 ms/request** | **[PERKIRAAN]** dari perhitungan 11 bit/byte |
| Host Link pada 115.200 bps | Waktu kabel sekitar **3,8 ms**; dengan scan sekitar **6–12 ms/request** | **[PERKIRAAN]** |
| LAN kabel satu hop | Umumnya **di bawah 1 ms** pada switch khusus | **[PERKIRAAN]**; ping router P2 bukan pengukuran PLC |
| Wi-Fi 2,4 GHz | Sekitar **2–10 ms**, dapat melonjak **30–100+ ms** | **[PERKIRAAN]** |
| Broker MQTT QoS 0 | Sekitar **0,25 ms** untuk Mosquitto/NanoMQ dan **0,27 ms** untuk EMQX pada benchmark terkait | Data vendor EMQX, bukan uji independen [S32–S35] |
| Tailscale direct | Tambahan **0,2–0,85 ms** di atas RTT internet | **[PERKIRAAN]**; mekanisme direct terkonfirmasi [S36] |
| Tailscale DERP | Tambahan **10–150+ ms** | **[PERKIRAAN]**; mekanisme relay terkonfirmasi [S36] |

Anggaran dijumlahkan sesuai jalur yang benar-benar dipakai. Contoh: push menghilangkan waktu tunggu polling, tetapi tidak menghilangkan filter input, scan PLC, dan layanan komunikasi.

Manual FINS memberi rumus waktu respons yang melibatkan cycle time, layanan komunikasi, dan transmisi; tidak ada satu angka yang berlaku untuk semua PLC. Karena itu, pengukuran pada unit asli tetap wajib.

---

## 3. Langkah 0: cek kode model PLC

Lihat label pada badan PLC, bukan hanya tulisan besar “CP1E” atau “CP1L”. Catat **kode lengkap dan Unit Version** dari nameplate atau software, serta port fisik dan option board yang sudah terpasang. Unit Version menentukan dukungan XR020 dan batas RPI NX1P2; versi CIF41 diperiksa tersendiri.

### Cara membaca model dan port yang tersedia

| Kode/keluarga | Arti yang penting dan port | Konsekuensi |
|---|---|---|
| **CP1E-E10–E60** | USB programming; tanpa RS-232C/RS-485; tanpa slot option board | Tidak dapat menambah CIF01/CIF11/CIF41 |
| **CP1E-E14S/E20S/E30S/E40S/E60S** | Sama: USB programming saja untuk komunikasi; tanpa serial dan slot | Tidak ada model E10S dalam daftar yang diverifikasi |
| **CP1E-N14/N20** | USB + 1 RS-232C; tanpa slot option board | Gateway serial langsung; Ethernet CIF41 tidak dapat ditambah |
| **CP1E-N30/N40/N60 non-S** | USB + RS-232C; 1 slot option board | Dapat memakai CIF01/CIF11/CIF12 atau CIF41 yang sesuai |
| **CP1E-NA20** | USB + RS-232C; 1 slot option board | Termasuk model CP1E yang dapat memakai CIF41 versi sesuai |
| **CP1E-N30/N40/N60S** | USB + RS-232C; tanpa slot option board | Huruf S tidak berarti Ethernet; gunakan serial |
| **CP1E-N30/N40/N60S1** | USB + RS-232C + RS-485; tanpa slot option board | S1 menambah RS-485, bukan Ethernet; CIF41 tidak dapat dipasang |
| **CP1L-L/M** | USB; 1–2 slot option board | Serial/Ethernet bergantung board yang dipasang |
| **CP1L-EL** | USB + Ethernet bawaan; 1 slot option board serial | FINS/UDP, FINS/TCP, dan Socket Services tersedia |
| **CP1L-EM** | USB + Ethernet bawaan; 2 slot option board serial | Ethernet bawaan menjadi jalur utama |
| **CP1H-X/XA/Y** | USB; 2 slot option board | CIF41 dapat menjadi jalur Ethernet; serial lewat CIF01/CIF11/CIF12 |
| **CP2E-E/S/N** | USB; tipe S memiliki serial; tipe N memiliki serial + 2 Ethernet | Semua CP2E tidak kompatibel dengan CIF41 |
| **NX1P2** | EtherNet/IP + EtherCAT; option serial seri NX | Ethernet bawaan siap untuk FINS/EtherNet/IP/MQTT library |
| **NJ101/301/501** | EtherNet/IP + EtherCAT; ekspansi unit komunikasi CJ | Fitur OPC UA tidak otomatis ada pada semua model |

Sumber utama tabel: W479, katalog CP1E, W462, W450, W613, katalog CP2E, W578, dan W506 [S1–S13].

### Pemeriksaan sebelum membeli alat

1. Foto label model dan susunan port.
2. Catat **Unit Version** dari nameplate atau CX-Programmer/Sysmac Studio; jangan hanya mencatat nama seri.
3. Cocokkan akhiran model dengan tabel di atas, lalu cek syarat XR020 dan RPI NX1P2 berdasarkan Unit Version.
4. Untuk CIF41 pada CP1E, pastikan **CIF41 versi 2.0+** dan CX-Programmer **≥9.12**.
5. Untuk CP1E-N60/NA20, gunakan CX-Programmer **≥9.42** agar aman sesuai catatan verifikasi.
6. Jangan membeli CIF41 untuk CP2E; katalog CP2E secara tegas menyatakan tidak dapat digunakan.
7. Untuk NX/NJ, gunakan Unit Version yang sudah dicatat karena dukungan MQTT atau OPC UA bergantung versi dan model.

---

## 4. Jalur komunikasi per seri PLC

| Seri | Jalur yang dapat dipakai | Label dan catatan |
|---|---|---|
| **CP1E-E/E……S** | USB programming ke lingkungan Windows; bridging beberapa I/O sebagai alternatif terbatas | USB **Terkonfirmasi**; rancangan bridge/I/O **[PERKIRAAN]** dan harus diuji |
| **CP1E-N14/N20** | Host Link C-mode, No-Protocol TXD/RXD, Serial PLC Link, Modbus-RTU Easy Master | **Terkonfirmasi**, W479/W480/W342 [S1, S2, S7] |
| **CP1E-N30/40/60 non-S, NA20** | Jalur serial di atas; FINS/UDP dan FINS/TCP melalui CIF41 v2.0+ | **Terkonfirmasi**; Modbus Slave bukan fitur native Easy Master dan perlu ladder No-Protocol |
| **CP1E-N30/40/60S/S1** | Host Link/No-Protocol/Modbus-RTU Easy Master lewat serial bawaan | **Terkonfirmasi**; tidak ada slot untuk menambah Ethernet |
| **CP1L-L/M** | Host Link, Serial Gateway FINS-ke-Modbus RTU, Easy Master; FINS/UDP/TCP lewat CIF41 | **Terkonfirmasi** dengan W462 [S4] |
| **CP1L-EL/EM** | FINS/UDP, FINS/TCP, UDP/TCP Socket Services; serial melalui option board | **Terkonfirmasi**; UDP lebih cepat daripada TCP pada halaman kinerja Omron, tetapi tabel aslinya perlu dibaca saat implementasi [S15] |
| **CP1H-X/XA/Y** | Host Link, NT Link, Serial Gateway, Easy Master; FINS/UDP/TCP lewat CIF41 | **Terkonfirmasi**, W450 [S3] |
| **CP2E-S** | Host Link dan Modbus RTU lewat serial bawaan | **Terkonfirmasi**, W613/W614 [S5, S6] |
| **CP2E-N** | FINS/UDP, FINS/TCP, Socket Services, Modbus TCP Client/Server melalui Function Block resmi | **Terkonfirmasi**; maksimum 3 koneksi TCP + 3 UDP untuk Socket Services menurut W614 |
| **NX1P2** | EtherNet/IP Tag Data Link, FINS/UDP/TCP, Socket Services, MQTT 3.1.1/TLS dengan `SYSMAC-XR020` | **Terkonfirmasi**; MQTT membutuhkan unit ≥1.46; RPI minimum 2 ms untuk unit >1.02 dan 10 ms untuk ≤1.02 |
| **NX102/NX502** | OPC UA pada versi yang memenuhi; MQTT `SYSMAC-XR020` pada versi yang memenuhi | **Terkonfirmasi** sebagai rujukan pembanding, bukan berarti NX1P2 memiliki OPC UA |
| **NJ101/301** | EtherNet/IP, FINS/UDP/TCP, Socket Services melalui gateway | **Terkonfirmasi**; tidak tercantum sebagai pendukung `SYSMAC-XR020` |
| **NJ501-1300/1400/1500** | Jalur NJ di atas + OPC UA Server untuk unit version ≥1.17 | **Terkonfirmasi**, W588-E1-13 [S10] |

### Batas fitur yang sering terlewat

- `SYSMAC-XR020` hanya terverifikasi untuk **NX1P2, NX102, dan NX502**, bukan NJ dan bukan seri CP.
- NX102-□□00 membutuhkan versi ≥1.46, NX102-□□20 ≥1.37, dan NX502 ≥1.60 untuk library tersebut; Sysmac Studio ≥1.46 tercantum dalam verifikasi katalog.
- OPC UA bawaan tercantum pada NX102 versi ≥1.30, NX701 versi ≥1.24, serta NX502 versi ≥1.60 atau ≥1.66 bergantung model.
- NX1P2 tidak tercantum dalam tabel CPU pendukung W588-E1-13. Advisori keamanan yang menyebut NX1P2 bukan bukti adanya OPC UA.
- Pada NJ/NX berbasis variabel, akses FINS ke CIO/DM/EM dapat memerlukan variabel dengan atribut **AT** ke memori tersebut; dokumentasi paket FINS menandai kebutuhan ini dan harus dicek saat konfigurasi.
- `node-red-contrib-omron-fins` dan library Python `aphyt/omron_fins` adalah **FINS client**, bukan server siap pakai untuk menerima push 0102.
- Untuk push `SEND(090)`, gateway dapat memakai node bawaan Node-RED **`udp in` port 9600**, output Buffer, lalu parser JavaScript untuk header FINS dan payload.
- Pada mode tanpa respons, bit 15 Control Word `C+3 = 1` membuat `SEND(090)` menjadi *No Response Required*; gateway cukup menjadi UDP listener.
- Dalam satu subnet LAN lokal, routing table tidak diperlukan bila Destination Network Address `00`. Mode Auto memetakan node FINS ke oktet terakhir IP, misalnya gateway `192.168.1.50` menjadi node 50.

---

## 5. Tiga arsitektur rekomendasi

Semua total latensi di bagian ini adalah **[PERKIRAAN]** untuk LAN yang stabil. Harga tidak memasukkan PLC yang sudah dimiliki dan dapat berubah menurut toko, kondisi barang, serta ongkir.

Pada ketiga arsitektur, **QoS 0 dan SEND fire-and-forget hanya untuk telemetri cepat**. Perintah tulis dan alarm memakai QoS 1 atau komunikasi ber-ACK, dengan polling sinkronisasi berkala agar paket UDP yang hilang tidak membuat dashboard tetap berbeda dari kondisi PLC.

### A. Paling murah: serial ke ESP32

**Cocok untuk:** CP1E-N, CP2E-S/N, atau CP1/CP1H dengan port serial yang sudah tersedia.

```text
[PLC Omron]
    │ RS-232C/RS-485, 115.200 bps, block read
    ▼
[MAX3232/MAX485 + ESP32]
    │ MQTT Raw TCP, QoS 0, TCP_NODELAY
    │ Wi-Fi atau W5500 Ethernet
    ▼
[Mosquitto + Node-RED di PC/laptop/STB]
    ▼
[Dashboard lokal; akses remote opsional]
```

| Tahap | Anggaran latensi [PERKIRAAN] |
|---|---:|
| Scan PLC | 1–5 ms |
| Polling 20 ms, rata-rata setengah interval | ±10 ms |
| Satu block read serial 115.200 bps | 5–10 ms |
| Parsing ESP32 + MQTT lewat Wi-Fi | 3–10 ms |
| Broker lokal + Node-RED | 1–3 ms |
| **Total dengan Wi-Fi** | **±20–38 ms** |
| **Total bila ESP32 memakai W5500** | **±12–25 ms** |

Jika serial tetap 9.600 bps, transaksi dapat menjadi sekitar 50–65 ms sebelum tahap berikutnya. Push serial dengan TXD No-Protocol dapat menghilangkan polling wait, tetapi implementasinya perlu diuji.

**Perkiraan biaya:**

- ESP32 DevKit: **Rp35.000–Rp85.000**.
- MAX3232: **Rp3.000–Rp15.000**, atau MAX485: **Rp7.000–Rp15.000**.
- Paket awal dengan serial bawaan: sekitar **Rp50.000–Rp100.000**.
- W5500 opsional: **Rp35.000–Rp125.000**.
- Jika perlu CIF01/CIF11: masing-masing sekitar **Rp340.000–Rp450.000** atau **Rp340.000–Rp550.000**.

### B. Paling cepat: Ethernet kabel dan event push

**Cocok untuk:** CP1L-EL/EM, CP2E-N, NX1P2, NX102, NX502, NJ; juga CP1/CP1H/CP1E yang sudah memiliki CIF41 yang kompatibel.

```text
[Sensor] → [PLC Omron]
              │ event berubah
              │ CP: SEND(090) FINS/UDP
              │ NX1P2/NX102/NX502: MQTT SYSMAC-XR020
              ▼
         [Switch LAN kabel]
              ▼
[Linux edge: UDP listener/Node-RED + Mosquitto/NanoMQ]
              │ QoS 0, TCP_NODELAY
              ▼
       [Dashboard lokal]
              │ Tailscale direct, opsional
              ▼
       [Monitoring remote]
```

Untuk NJ, gunakan FINS/UDP atau OPC UA pada model yang mendukung menuju gateway; jangan merancang MQTT langsung NJ dengan XR020.

| Tahap | NX/NJ [PERKIRAAN] | CP1L-EL/EM atau CP2E-N [PERKIRAAN] |
|---|---:|---:|
| Scan PLC | 0,5–3 ms | 0,5–3 ms |
| Polling wait | 0 ms karena push | 0 ms karena push |
| Kirim dan layanan komunikasi Ethernet | 1–5 ms | 3–10 ms |
| Broker lokal QoS 0 | <1 ms | <1 ms |
| **Total LAN** | **±3–10 ms** | **±5–15 ms** |

**Perkiraan biaya tambahan:** sekitar **Rp150.000–Rp300.000** untuk STB Armbian, atau mendekati Rp0 bila server Linux sudah tersedia. CIF41 bila harus dibeli justru mahal: sekitar **Rp1.900.000–Rp2.600.000**.

Akses remote menambah RTT internet. Angka overhead Tailscale direct/DERP hanya perkiraan dan harus diukur pada lokasi pemasangan.

### C. Paling seimbang: satu gateway Linux untuk belajar dan produksi kecil

**Cocok untuk:** melanjutkan jobsheet ESP8266 + MQTT + Node-RED + Tailscale dengan software yang sudah dikenal siswa.

```text
                 ┌─ Ethernet FINS/UDP ───────────────┐
[PLC Omron] ─────┤                                   ├─→ [STB Armbian/Orange Pi]
                 └─ USB-RS-232/485 Host Link/Modbus ─┘    │ Node-RED + Mosquitto
                                                          │ + Tailscale
                                                          ▼
                                               [Dashboard lokal & remote]
```

| Mode | Anggaran total LAN [PERKIRAAN] |
|---|---:|
| Ethernet, block read, polling 20–50 ms + RBE | ±15–40 ms rata-rata |
| Ethernet dengan tambahan push FINS/UDP | ±5–15 ms |
| Serial 115.200 bps, polling 30–50 ms | ±25–55 ms |

**Perkiraan biaya:** sekitar **Rp170.000–Rp350.000** untuk STB Armbian HG680P dan kabel/konverter serial sederhana.

Komponen pasar yang menjadi dasar kisaran: STB HG680P **Rp135.000–Rp300.000**, USB-RS-485 CH340 **Rp15.000–Rp50.000**, atau versi industrial **Rp60.000–Rp250.000**.

Alternatif Orange Pi Zero 3 1 GB tercatat **Rp650.000–Rp850.000**, Raspberry Pi Zero 2 W **Rp350.000–Rp750.000+**, sehingga STB Armbian lebih menarik untuk anggaran ketat selama dukungan perangkatnya memadai.

**Pilihan praktis:** gunakan arsitektur C untuk pembelajaran dan kemudahan debugging, lalu tambahkan push dari arsitektur B untuk sinyal yang paling membutuhkan respons cepat.

---

## 6. Checklist teknik menekan latensi

1. **Turunkan filter input bila memang menjadi penghambat.** Pada CP1E, Normal Input Time Constant default 8 ms dapat disetel ke 0/1/2/4/8/16/32 ms. Ukur ulang setelah perubahan; pengaturan serupa perlu dicek pada CP1L/CP1H/CP2E.
2. **Pisahkan kontrol dari IoT.** Interlock, keselamatan, dan loop cepat tetap dieksekusi lokal oleh PLC. Jangan menunggu MQTT, cloud, atau VPN untuk mematikan mesin.
3. **Utamakan push event-driven.** Pada CP ber-Ethernet, picu `@SEND(090)` saat rising/falling edge. Pada NX1P2/NX102/NX502 yang memenuhi versi, publish dengan XR020 saat nilai berubah.
4. **Konfigurasikan SEND dengan benar.** Data kirim dapat berupa 1–1.000 word; untuk fire-and-forget set bit 15 `C+3`. Mode ini hanya untuk telemetri cepat. Untuk data yang membutuhkan kepastian, gunakan respons/ACK; gateway harus mengembalikan respons FINS yang benar.
5. **Gunakan UDP listener untuk menerima push.** Node `udp in` port 9600 menghasilkan Buffer; parser memeriksa command `0102`, lalu mengambil payload setelah header dan parameter Memory Area Write.
6. **Gunakan block read.** Kumpulkan data ke alamat berurutan, misalnya D100–D120, dan baca satu blok. Hindari banyak request kecil yang masing-masing menunggu scan/layanan PLC.
7. **Kirim MQTT hanya saat berubah.** Gunakan Report-by-Exception di Node-RED atau bandingkan nilai baru dengan nilai sebelumnya di ESP32. Simpan polling lambat untuk sinkronisasi menyeluruh.
8. **Pilih FINS/UDP untuk telemetri cepat.** UDP menghindari handshake TCP, tetapi mode tanpa respons tidak memberi jaminan penyampaian. Jalankan polling sinkronisasi berkala agar dashboard kembali sesuai kondisi PLC setelah ada paket yang hilang.
9. **Pisahkan telemetri dari perintah dan alarm.** MQTT Raw TCP QoS 0 tidak menunggu PUBACK dan hanya dipakai untuk telemetri. Perintah tulis dan alarm memakai QoS 1 atau jalur ber-ACK, ditambah polling sinkronisasi berkala.
10. **Aktifkan `TCP_NODELAY`.** Pada ESP32 gunakan `client.setNoDelay(true)` dan aktifkan opsi setara pada klien/broker yang mendukung. Ini mencegah interaksi Nagle + Delayed ACK yang dapat menahan paket sekitar 40 ms pada kondisi tertentu [S26, S27, S29, S30].
11. **Jangan memakai WebSocket untuk jalur PLC/gateway ke broker.** WebSocket menambah HTTP Upgrade, framing 2–14 byte, dan masking client-to-server. Gunakan terutama untuk dashboard browser [S28, S31].
12. **Pasang broker di edge.** Mosquitto atau NanoMQ berjalan di perangkat LAN yang sama. Data lokal tidak perlu pergi ke cloud lalu kembali ke dashboard lokal.
13. **Gunakan kabel Ethernet untuk jalur utama.** Hindari Wi-Fi 2,4 GHz untuk sinyal yang sensitif terhadap jitter; Wi-Fi masih layak untuk dashboard biasa.
14. **Gunakan Linux untuk gateway, bukan Windows biasa.** P1 menunjukkan median loopback sangat kecil tetapi maksimum 15,261 ms; P3 menunjukkan Sleep(1) justru tidur sekitar 15,6 ms. Linux STB/Raspberry Pi/Orange Pi atau mikrokontroler lebih layak diuji untuk kestabilan.
15. **Naikkan baud rate serial.** Gunakan 38.400 atau 115.200 bps bila PLC, konverter, panjang kabel, dan lingkungan mendukung. Jangan terus memakai default 9.600 bps tanpa mengukur biayanya.
16. **Perhatikan pemetaan FINS.** Di LAN satu subnet, node address dapat mengikuti oktet terakhir IP. Routing/IP table diperlukan bila pemetaan berbeda atau komunikasi melintasi subnet.
17. **Pastikan Tailscale berjalan direct.** Periksa dengan `tailscale status`; koneksi relay DERP dapat jauh lebih lambat. VPN hanya untuk monitoring/perintah non-kritis.
18. **Catat p95, p99, dan maksimum.** Jangan melaporkan rata-rata saja. Pisahkan latensi PLC-to-gateway, gateway-to-broker, LAN, dan remote agar sumber lonjakan mudah dicari.

---

## 7. Apa saja yang sudah kami coba

Bagian ini mencatat proses, termasuk kesalahan dan jalan buntu, agar pembaca tidak mengulang pekerjaan yang sama.

### 7.1 Ronde 0: brief dan pemeriksaan lingkungan

- Ketua menulis brief: zero latency mutlak mustahil, target awal latensi rendah dan deterministik dalam orde milidetik di LAN.
- Brief meminta riset jalur komunikasi CP1E/CP1L/CP1H/CP2E/NX1P2/NJ, gateway murah, MQTT/VPN, angka latensi, harga, dan tiga arsitektur.
- Laptop pengguna diperiksa: Node.js, Node-RED, Mosquitto, Python, dan Docker tidak terpasang; PowerShell/.NET dan WSL tersedia.
- Karena lingkungan tersebut, percobaan P1–P3 dibuat dengan PowerShell/.NET, bukan Node-RED.
- Ketua melakukan riset independen V1–V11 sebelum membaca hasil wakil agar verifikasi tidak hanya mengulang satu sumber.

### 7.2 Ronde 1: riset wakil

- Wakil menyusun matriks port/protokol, pilihan ESP32/SBC/gateway industri, perbandingan MQTT, perkiraan latensi, harga pasar, dan tiga arsitektur.
- Tiga kritik wakil diterima: bahaya salah membaca model CP1E-E, istilah deterministik yang terlalu kuat untuk stack IoT biasa, dan perlunya push selain polling.
- Ketua kemudian memeriksa klaim wakil dalam tabel W1–W12.
- CIF41 v2.0+ untuk CP1E-N30/40/60/NA20, ketidakcocokan CIF41 dengan CP2E, dan syarat versi XR020 terkonfirmasi.
- Modbus-RTU Easy Master pada CP1E awalnya belum pasti karena sumber pihak ketiga bertentangan.

### 7.3 Klaim yang salah, dicabut, atau dikoreksi

| Klaim awal/bermasalah | Keputusan akhir |
|---|---|
| **Ketua menduga CP1E-N□□S1 memiliki Ethernet bawaan** | **Salah dan dikoreksi.** S1 memiliki RS-232C + RS-485 pada N30/40/60S1; tidak ada Ethernet bawaan dan tidak ada slot option board. |
| Semua CP1E-E mungkin dapat ditambah board serial/Ethernet | **Dikoreksi.** CP1E-E dan E……S tidak memiliki serial maupun slot option board. |
| Mungkin ada CP1E-E10S | **Dikoreksi.** Daftar terverifikasi berisi E14S/E20S/E30S/E40S/E60S. |
| CP1E-N30/40/60S/S1 dapat memakai CIF41 | **Dikoreksi.** Tipe S/S1 tersebut tidak memiliki slot option board. Slot hanya pada N30/40/60 non-S dan NA20. |
| NX1P2 memiliki OPC UA bawaan | **Konflik diselesaikan ronde 2.** W588-E1-13 tidak mencantumkan NX1P2 dalam daftar CPU pendukung (dibaca langsung oleh wakil; ketua tidak bisa membuka PDF terenkripsi, jadi cek ulang di Sysmac Studio sebelum membeli). |
| NX1P2 pasti tidak memiliki OPC UA berdasarkan klaim awal yang belum diperiksa | **Diverifikasi ulang, bukan diterima mentah.** Kesimpulan akhir memang tidak ada, tetapi dasar akhirnya adalah tabel W588-E1-13. |
| `SYSMAC-XR020` mendukung MQTT langsung pada NJ101/301/501 | **Salah dan dicabut wakil.** W625-E1-03 hanya mendukung NX1P2, NX102, dan NX502. |
| Karena NJ bisa XR020, gateway dapat selalu dihilangkan | **Dikoreksi.** NJ tetap memerlukan gateway FINS/UDP atau OPC UA untuk MQTT. |
| MQTT WebSocket 15–45 ms vs raw TCP 2–10 ms adalah fakta terukur | **Dicabut sebagai fakta.** Selisih LAN kini hanya diperkirakan sub-ms sampai beberapa ms dan harus diuji. |
| Overhead Tailscale direct 0,2–0,85 ms dan DERP 10–150+ ms adalah fakta baku | **Diturunkan menjadi [PERKIRAAN].** Yang terkonfirmasi adalah mekanisme direct dan DERP. |
| Benchmark broker sekitar 0,25–0,27 ms adalah pengukuran independen | **Dikoreksi labelnya.** Angka berasal dari benchmark vendor EMQX. |
| Stall Nagle + Delayed ACK sekitar 40 ms tanpa sumber asli | **Diberi sumber primer:** RFC 896, RFC 1122, kode Linux, dan analisis Marc Brooker. |
| Push SEND dapat diterima oleh node FINS client biasa | **Dikoreksi.** Perlu UDP listener/parser atau responder FINS; bit No Response Required menyederhanakan listener. |
| Push selalu membutuhkan routing table | **Dikoreksi.** Dalam satu LAN/subnet dengan pemetaan Auto, routing table tidak diperlukan. |
| CP1E Easy Master belum pasti | **Terkonfirmasi ronde 2.** N/NA/N……S/N……S1 mendukung Modbus-RTU Easy Master hingga 115,2 kbps. |
| Target deterministik untuk Node-RED/Wi-Fi/Windows | **Diperhalus menjadi near-real-time.** Hasil P1/P3 memperlihatkan lonjakan dan batas timer OS. |
| Klaim kekurangan driver USB Linux dari sumber redirect | **Tidak dijadikan fakta bersumber.** Jalur Windows/USB atau I/O bridging ditandai perlu pengujian. |

### 7.4 Upaya yang gagal atau tidak layak dipakai

- Halaman `ia.omron.com` menolak akses otomatis dengan **HTTP 403** saat ketua mencoba memeriksa konflik OPC UA.
- Manual W588 berhasil diunduh sekitar **4,8 MB**, tetapi **PDF terenkripsi** sehingga ketua tidak dapat mengekstrak teksnya secara otomatis.
- Banyak URL ronde 1 berupa **redirect Vertex AI Search** yang sementara dan tidak dapat diperiksa pembaca; seluruhnya ditolak sebagai sumber laporan.
- Ronde 2 menggantinya dengan URL asli; ketua mengecek acak enam URL dan semuanya memberi **HTTP 200**.
- URL PDF langsung W516 di domain file Omron menghasilkan **404**, sehingga detail routing CP1L tidak diklaim dari halaman W516 yang tidak berhasil dibuka.
- Domain katalog Omron Jepang juga menolak unduhan otomatis CLI dengan **HTTP 403**; katalog yang sudah diverifikasi ketua tetap dicatat dengan URL aslinya.
- Tautan marketplace dinamis tidak dipakai sebagai sumber permanen; seluruh harga diturunkan menjadi perkiraan pasar Desember 2026.

### 7.5 Ronde 2: verifikasi primer dan keputusan akhir

- Wakil memeriksa langsung PDF W588-E1-13, W625-E1-03, W479, dan W614.
- W588 dipakai untuk menetapkan dukungan OPC UA berdasarkan model dan versi unit, bukan berdasarkan halaman keluarga produk atau advisori keamanan.
- W625 dipakai untuk mencabut dukungan NJ pada XR020.
- W479 memastikan port CP1E-E/S/N/S/S1, Easy Master, dan default input time constant 8 ms.
- W614 memastikan Control Data SEND, mode tanpa respons, Socket Services CP2E-N, dan aturan routing LAN.
- Ketua menerima pembacaan W588 oleh wakil dengan catatan keterbatasan: ketua tidak dapat membuka PDF terenkripsi, sehingga pengguna tetap disarankan mengecek unit di Sysmac Studio saat memilih PLC.

### 7.6 Ronde 3: tanggapan wakil dan penerimaan ketua

- Wakil setuju penuh bahwa targetnya near-real-time dan kontrol/keselamatan tetap lokal; sikap ini selaras dengan bukti P1/P3.
- Wakil setuju dengan arsitektur utama, tetapi meminta daftar MQTT XR020 ditulis lengkap: **NX1P2, NX102, dan NX502**.
- Jalur **serial 115.200 bps** melalui ESP32 + MAX3232/MAX485 atau STB + USB-RS-232/485 ditegaskan sebagai alternatif nyata untuk PLC tanpa Ethernet, agar SMK tidak terpaksa membeli CIF41 sekitar Rp2 juta.
- QoS 0 dan SEND fire-and-forget dibatasi untuk **telemetri cepat**. Perintah tulis dan alarm harus memakai **QoS 1 atau jalur ber-ACK**, ditambah polling sinkronisasi berkala untuk memulihkan kesesuaian dashboard bila paket UDP hilang.
- Langkah 0 diperluas dari sekadar kode model menjadi **kode model + Unit Version** dari nameplate atau software. Versi ini diperlukan untuk memeriksa XR020 ≥1.46 dan RPI NX1P2; versi CIF41 v2.0+ tetap diperiksa sebagai persyaratan perangkatnya.
- Wakil juga menyetujui saran ketua untuk mengecek W588/fitur OPC UA melalui Sysmac Studio karena kendala PDF terenkripsi.
- **Seluruh tanggapan Ronde 3 diterima ketua** dan diterapkan pada rekomendasi laporan ini.

### 7.7 P1: simulasi FINS/UDP loopback Windows

**Tujuan:** mengukur overhead stack jaringan dan software gateway tanpa PLC.

**Cara:** PowerShell/.NET `UdpClient` mengirim frame FINS 0101 Memory Area Read, area DM `0x82`, alamat 0, 10 word, header 10 byte, ICF `0x80`, dan SID yang berubah. PLC tiruan di port 19600 membalas ICF `0xC0`, end code `0000`, dan 20 byte data. Ada 2.000 siklus; 100 pertama dibuang untuk pemanasan.

| n | Min | Median | p99 | Maks |
|---:|---:|---:|---:|---:|
| 1.900 | 0,149 ms | 0,177 ms | 0,972 ms | 15,261 ms |

**Makna:** overhead software + UDP sekitar 0,2 ms pada kondisi umum, tetapi ada lonjakan sampai sekitar 15 ms dari penjadwalan Windows/garbage collector .NET.

**Batasan:** hanya `127.0.0.1`; tanpa kabel fisik, PLC asli, scan PLC, atau layanan komunikasi PLC. Hasil ini bukan latensi end-to-end sistem IoT.

### 7.8 P2: ping router LAN kabel

**Cara:** laptop dengan Ethernet 1 Gbps mengirim 30 ping ke router. Resolusi ping Windows 1 ms.

| n | Min | Median | Maks |
|---:|---:|---:|---:|
| 30 | 1 ms | 3 ms | 6 ms |

**Makna:** ini batas atas kasar satu hop ke router rumahan yang dapat memprioritaskan ICMP secara rendah; switch LAN khusus biasanya lebih cepat.

**Batasan:** ping bukan FINS, bukan MQTT, dan bukan latensi PLC. Tidak ada perangkat Omron dalam pengujian.

### 7.9 P3: polling versus push event-driven

**Tujuan:** membandingkan waktu dari perubahan bit sampai diketahui gateway.

**Cara:** PLC tiruan dan gateway berada di loopback satu laptop. Perubahan terjadi acak pada 20–220 ms. Polling memakai `Thread.Sleep(interval)` lalu FINS 0101 membaca 1 word. Push langsung mengirim FINS 0102 saat bit berubah. Setiap skenario memiliki 60 kejadian.

| Skenario | Min | Median | p95 | Maks |
|---|---:|---:|---:|---:|
| Polling 50 ms | 1,39 ms | 28,44 ms | 60,17 ms | 63,74 ms |
| Polling 10 ms | 0,21 ms | 8,37 ms | 15,24 ms | 16,53 ms |
| Polling 1 ms | 0,19 ms | 8,12 ms | 14,78 ms | 40,15 ms |
| **Push event FINS 0102** | **0,09 ms** | **0,15 ms** | **0,30 ms** | **0,54 ms** |

**Makna:**

- Polling 50 ms menghasilkan median sekitar setengah interval dan maksimum sekitar satu interval ditambah overhead.
- Polling “1 ms” tidak lebih baik daripada 10 ms karena `Sleep(1)` di Windows tidur sekitar 15,6 ms.
- Push memiliki median 0,15 ms pada simulasi dan jauh lebih stabil daripada polling.
- Klaim “100× lebih cepat” adalah perbandingan kasar pada simulasi ini, bukan janji kelipatan yang sama pada PLC asli.

**Batasan:** tanpa PLC, kabel, waktu scan, dan layanan Ethernet nyata. Pada PLC asli, SEND baru dieksekusi saat scan sehingga total pasti lebih besar.

### 7.10 Hal yang sudah dan belum dibuktikan oleh percobaan

- **Sudah terbukti dalam lingkungan simulasi:** overhead UDP loopback kecil, Windows memiliki tail latency, polling menambah waktu tunggu, dan push simulator jauh lebih cepat.
- **Belum terbukti:** angka 3–10 ms atau 5–15 ms pada PLC asli, kinerja Node-RED/Mosquitto, kompatibilitas program parser dengan unit tertentu, dan overhead Tailscale di jaringan pengguna.

---

## 8. Yang belum dicoba dan langkah uji berikutnya dengan PLC asli

### Yang belum dicoba

- Semua pengukuran dengan PLC Omron fisik.
- Scan time dan layanan komunikasi model yang benar-benar akan digunakan.
- Transaksi serial Host Link/Modbus RTU pada kabel dan konverter nyata.
- Push `SEND(090)` dari CP1L/CP2E/CP+CIF41 ke listener Node-RED.
- MQTT langsung XR020 dari NX yang memenuhi versi.
- OPC UA dari NJ501/NX yang memenuhi versi.
- Broker Mosquitto/Node-RED; keduanya belum terpasang pada laptop saat percobaan.
- Perbandingan QoS 0/QoS 1, Raw TCP/WebSocket, dan TCP_NODELAY pada perangkat target.
- Overhead Tailscale direct dan DERP ke klien jarak jauh.
- Perbandingan gateway Windows, Linux, dan ESP32 pada beban yang sama.

### Urutan uji yang disarankan

1. **Identifikasi unit.** Catat kode model, versi unit/firmware, port, option board, IP, dan versi CX-Programmer/Sysmac Studio.
2. **Amankan program awal.** Cadangkan program PLC dan gunakan keluaran uji non-kritis; kontrol mesin tetap lokal.
3. **Ukur baseline input dan scan.** Catat input time constant serta cycle time sebelum mengubah apa pun, lalu ulangi setelah penyetelan.
4. **Bangun jalur minimum.** Untuk Ethernet, gunakan satu switch kabel, IP statis, dan gateway Linux. Untuk serial, mulai dari satu block read dengan parameter yang sama di PLC dan gateway.
5. **Ulangi P1 dengan PLC asli.** Kirim 2.000 request FINS yang sama, buang 100 pemanasan, lalu catat min/median/p95/p99/maks. Kali ini hasil mencakup scan dan layanan komunikasi.
6. **Ulangi P3 dengan PLC asli.** Bandingkan polling 50/10/1 ms dan push pada 60 kejadian per skenario; catat bila timer gateway menjadi pembatas.
7. **Uji SEND dua mode.** Mulai dengan response required untuk memeriksa frame dan parser, kemudian uji bit 15 `C+3 = 1` untuk fire-and-forget.
8. **Uji aturan node.** Gunakan satu subnet dan pemetaan Auto terlebih dahulu; tambahkan IP/routing table hanya bila topologi memang memerlukannya.
9. **Pasang Mosquitto dan Node-RED di Linux.** Ukur PLC→gateway, publish telemetri QoS 0, dan broker→dashboard. Uji perintah/alarm melalui QoS 1 atau jalur ber-ACK, bandingkan TCP_NODELAY, lalu uji polling sinkronisasi setelah paket UDP sengaja dihilangkan.
10. **Bandingkan sistem operasi.** Jalankan beban yang sama di Windows dan Linux agar keputusan gateway didukung data lokal.
11. **Uji remote terakhir.** Cek `tailscale status`, catat direct/relay, dan ukur RTT serta latensi end-to-end. Jangan mencampur angka remote dengan baseline LAN.
12. **Dokumentasikan hasil.** Simpan model, firmware, program, konfigurasi jaringan, beban, jumlah sampel, p95/p99/maks, paket yang hilang, dan kondisi Wi-Fi/kabel.

Target awal yang wajar untuk praktikum adalah dashboard LAN di bawah 50 ms p95. Setelah data asli tersedia, target dapat diperketat berdasarkan kemampuan model PLC, bukan berdasarkan angka simulasi.

---

## 9. Daftar sumber

Semua tautan berikut adalah URL asli. Tautan redirect sementara dan tautan marketplace dinamis tidak digunakan.

### Manual dan katalog Omron

- **[S1]** Omron W479 — CP1E Hardware: https://files.omron.eu/downloads/latest/manual/en/w479_cp1e_cpu_unit_hardware_users_manual_en.pdf
- **[S2]** Omron W480 — CP1E Software: https://files.omron.eu/downloads/latest/manual/en/w480_cp1e_cpu_unit_software_users_manual_en.pdf
- **[S3]** Omron W450 — CP1H Operation: https://files.omron.eu/downloads/latest/manual/en/w450_cp1h_cpu_unit_operation_manual_en.pdf
- **[S4]** Omron W462 — CP1L Operation: https://files.omron.eu/downloads/latest/manual/en/w462_cp1l_cpu_unit_operation_manual_en.pdf
- **[S5]** Omron W613 — CP2E Hardware: https://files.omron.eu/downloads/latest/manual/en/w613_cp2e_hardware_users_manual_en.pdf
- **[S6]** Omron W614 — CP2E Software dan SEND/Socket Services: https://files.omron.eu/downloads/latest/manual/en/w614_cp2e_software_users_manual_en.pdf
- **[S7]** Omron W342 — FINS dan Host Link Commands: https://files.omron.eu/downloads/latest/manual/en/w342_cs_cj_cp_nsj_communications_commands_reference_manual_en.pdf
- **[S8]** Omron W578 — NX1P2 Hardware: https://files.omron.eu/downloads/latest/manual/en/w578_nx-series_nx1p2_cpu_unit_hardware_users_manual_en.pdf
- **[S9]** Omron W506 — NJ/NX Built-in EtherNet/IP: https://files.omron.eu/downloads/latest/manual/en/w506_nj_nx-series_cpu_unit_built-in_ethernet_ip_port_users_manual_en.pdf
- **[S10]** Omron W588-E1-13 — NJ/NX OPC UA: https://files.omron.eu/downloads/latest/manual/en/w588_nj_nx-series_opc_ua_cpu_units_users_manual_en.pdf
- **[S11]** Omron W625-E1-03 — MQTT Communications Library: https://files.omron.eu/downloads/latest/manual/en/w625_sysmac_library_for_mqtt_communications_library_users_manual_en.pdf
- **[S12]** Katalog CP1E P061: https://www.fa.omron.co.jp/data_pdf/cat/cp1e_p061-e1_17_6_csm2118.pdf
- **[S13]** Katalog CP2E P145: https://www.fa.omron.co.jp/data_pdf/cat/cp2e_p145-e1_2_5_csm1074605.pdf
- **[S14]** Katalog SYSMAC-XR020 P153: https://www.fa.omron.co.jp/data_pdf/cat/sysmac-xr020_p153-e1_2_1_csm1112092.pdf
- **[S15]** Omron KB — CP1L-EL/EM Built-in Ethernet Performance: https://automation-knowledge-base.omron.eu/support/solutions/articles/103000352729-cp1l-el-em-built-in-ethernet-performance
- **[S16]** Omron — CP2E Modbus TCP Server Function Block: https://www.ia.omron.com/product/special/automation-systems/cp2e/fb/modbus-tcp-server.html
- **[S17]** Omron KB — pengaturan CP1W-CIF41: https://omron.helpjuice.com/programmable-logic-controllers-plc/1308369-how-to-setup-a-cp1w-cif41-option-board
- **[S18]** Advisori OMSR-2025-004, sebagai penjelasan sumber yang bukan bukti OPC UA NX1P2: https://www.fa.omron.co.jp/product/security/assets/pdf/en/OMSR-2025-004_en.pdf

### Node-RED dan library

- **[S19]** `node-red-contrib-omron-fins`: https://github.com/Steve-Mcl/node-red-contrib-omron-fins
- **[S20]** Library dasar `node-omron-fins`: https://github.com/Steve-Mcl/node-omron-fins
- **[S21]** `node-red-contrib-modbus`: https://github.com/BiancoRoyal/node-red-contrib-modbus
- **[S22]** `node-red-contrib-opcua`: https://github.com/mikakaraila/node-red-contrib-opcua
- **[S23]** `node-red-node-serialport`: https://github.com/node-red/node-red-nodes/tree/master/io/serialport
- **[S24]** Python `aphyt/omron_fins`: https://github.com/aphyt/omron_fins
- **[S25]** `OMRON-FINS-TCP-Arduino`: https://github.com/mendozaphd/OMRON-FINS-TCP-Arduino

### Protokol, sistem operasi, dan broker

- **[S26]** RFC 896 — Nagle: https://www.rfc-editor.org/rfc/rfc896
- **[S27]** RFC 1122 — Delayed ACK: https://www.rfc-editor.org/rfc/rfc1122
- **[S28]** RFC 6455 — WebSocket framing dan masking: https://www.rfc-editor.org/rfc/rfc6455
- **[S29]** Linux `include/net/tcp.h` — `TCP_DELACK_MIN`: https://github.com/torvalds/linux/blob/master/include/net/tcp.h
- **[S30]** Marc Brooker — Nagle dan Delayed ACK: https://brooker.co.za/blog/2024/05/09/nagle.html
- **[S31]** EMQX — MQTT over WebSocket: https://www.emqx.com/en/blog/connect-to-mqtt-broker-with-websocket
- **[S32]** EMQX Open MQTT Benchmark 2023: https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023
- **[S33]** EMQX — Mosquitto vs NanoMQ: https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mosquitto-vs-nanomq
- **[S34]** EMQX — EMQX vs Mosquitto: https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-mosquitto
- **[S35]** EMQX — EMQX vs NanoMQ: https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-nanomq
- **[S36]** Tailscale — Direct vs DERP: https://tailscale.com/kb/1257/connection-types

### Gateway industri

- **[S37]** Waveshare RS485 TO ETH (B): https://www.waveshare.com/rs485-to-eth-b.htm
- **[S38]** PUSR USR-TCP232-304: https://www.pusr.com/products/1-port-rs485-to-ethernet-converters-usr-tcp232-304.html
- **[S39]** High-Flying Elfin-EW11: http://www.hi-flying.com/elfin-ew10-elfin-ew11

---

**Penutup:** keputusan paling penting bukan memilih broker atau dashboard terlebih dahulu, melainkan membaca kode PLC dengan benar. Setelah itu, gunakan jalur tercepat yang memang tersedia, ukur setiap tahap, dan optimalkan berdasarkan p95/p99 pada perangkat asli.
