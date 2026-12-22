# Peta Jalan Menjadi Raja IoT Mekatronika

> Disusun oleh Claude (ketua tim AI), Desember 2026, untuk rencana belajar Januari–Desember 2027.

## 1. Apa arti "Raja IoT Mekatronika"?

Gelar "raja" tidak didapat dari jumlah jobsheet yang dibaca. Kamu layak disebut raja kalau bisa melakukan lima hal ini **dan punya bukti untuk masing-masing**:

| Kemampuan | Buktinya |
|---|---|
| **Merancang** sistem IoT untuk mesin nyata: sensor, aktuator, kontroler, jaringan, dan data | Dokumen desain (diagram blok, BOM, daftar I/O) yang dipakai untuk membangun |
| **Membangun** dari ujung ke ujung: sensor di lapangan sampai dashboard dan alarm | Proyek yang jalan, terekam di video, dan kodenya ada di GitHub |
| **Menjamin keamanan dan keselamatan** mesin: e-stop, fail-safe, interlock, jaringan aman | Uji kegagalan yang terdokumentasi (kabel dicabut, Wi-Fi mati, e-stop ditekan) |
| **Memperbaiki** sistem yang rusak dengan cepat | Catatan troubleshooting yang nyata, bukan karangan |
| **Mengajarkan** dan dikenal orang | Jobsheet, konten, lomba, atau murid yang berhasil |

Mekatronika memberi kamu keunggulan yang jarang dimiliki programmer IoT: kamu paham **mesin, motor, PLC, sensor industri, dan keselamatan**. Gelar rajamu ada di sana: **IIoT (Industrial IoT)**, bukan sekadar lampu yang dinyalakan dari HP.

## 2. Lima tingkat penguasaan

Setiap tingkat punya **checklist**, **materi** (sebagian besar sudah ada di repo ini), **proyek bukti**, dan **ujian naik tingkat**. Jangan naik sebelum lulus ujiannya.

### Tingkat 1: Prajurit (fondasi), sekitar bulan 1–2

**Checklist skill**
- [ ] Hukum Ohm, pembagi tegangan, membaca datasheet, dan memakai multimeter dengan benar
- [ ] Level logika 3,3 V vs 5 V vs 24 V, serta kapan perlu level shifter atau optocoupler
- [ ] GPIO input/output, pull-up/pull-down, debounce
- [ ] ADC, PWM, I2C, dan pemakaian dasar UART
- [ ] Menulis kode non-blocking dengan `millis()` (tanpa `delay()` di loop)
- [ ] Menghubungkan ESP ke Wi-Fi dan membuat web server sederhana
- [ ] **Git dasar**: `init`, `add`, `commit`, `push`, dan `.gitignore`. Simpan password Wi-Fi dan token di file terpisah (`secrets.h` atau `.env`) yang **tidak pernah** di-commit. Ini wajib sejak bulan 1 karena kamu akan commit setiap minggu

**Materi**: `jobsheet-esp8266-smk/` JS01–JS12, `riset-iot-lengkap/02-hardware.md`, `riset-iot-lengkap/08-firmware-embedded.md` (§4 non-blocking).

> **ESP8266 atau ESP32?** JS01–JS12 ditulis untuk **NodeMCU ESP8266** (`ESP8266WiFi.h`, pin D1–D8, A0). Kalau kamu sudah punya NodeMCU, pakai itu untuk tingkat 1. Kalau langsung memakai ESP32 DevKit V1, pustaka Wi-Fi/WebServer dan nomor pinnya harus disesuaikan (misalnya `WiFi.h`, `WebServer.h`, dan ADC di GPIO32–36/39, bukan A0). Mulai tingkat 3, semua materi memakai ESP32.

**Proyek bukti**: kerjakan JS01–JS12. Simpan foto rangkaian dan hasil tabel pengamatan masing-masing.

**Ujian naik tingkat**: tanpa melihat jobsheet, buat dari nol perangkat yang membaca DS18B20 dan potensiometer, menampilkannya di web server dan OLED, dengan satu tombol ber-debounce. Waktumu 2 jam.

### Tingkat 2: Ksatria (konektivitas dan data), sekitar bulan 3–4

**Checklist skill**
- [ ] MQTT: topik, QoS 0/1/2, retain, LWT (*Last Will*), dan kenapa *polling* HTTP itu boros
- [ ] Menjalankan Mosquitto sendiri dengan username dan password (bukan anonymous)
- [ ] Node-RED: flow, function node, dan dashboard
- [ ] Format payload JSON yang rapi, plus pola topik yang konsisten. Biasakan sejak awal pola yang dipakai seri M dan capstone: `pabrik/<area>/<perangkat>/<jenis>` (jenis = `telemetry`, `state`, `cmd`, `alarm`, `status`)
- [ ] Menyimpan riwayat data secara sederhana (grafik Node-RED Dashboard plus log CSV atau SQLite dari Node-RED)
- [ ] Akses jarak jauh yang aman lewat VPN (Tailscale), bukan membuka port router

**Materi**: `Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`, `riset-iot-lengkap/04-protokol.md` (MQTT), `riset-iot-lengkap/05-platform-data-analitik.md`.

**Proyek bukti**: stasiun pemantau ruang bengkel (suhu, kelembapan, dan gerak) yang mengirim data ke MQTT ber-password, tampil di Node-RED Dashboard, tercatat ke file log, dan mengirim alarm Telegram. Sistem ini harus jalan 7 hari tanpa henti, dan kamu lampirkan grafik 7 harinya. InfluxDB dan Grafana sengaja ditunda ke tingkat 4, saat kamu sudah memakai Docker.

**Ujian naik tingkat**: cabut router selama 10 menit, lalu nyalakan lagi. Perangkat harus tersambung ulang sendiri, dan *gap* data di grafik harus bisa kamu jelaskan.

### Tingkat 3: Panglima (IoT industri dan mesin), sekitar bulan 5–7

Di tingkat inilah anak mekatronika mulai meninggalkan anak IoT biasa.

**Checklist skill**
- [ ] RS-485 dan **Modbus RTU**: frame, alamat slave, fungsi 03/04/06/16, CRC, terminasi
- [ ] Sinyal industri **4–20 mA** dan 0–10 V, *live zero*, deteksi putus kabel, kalibrasi
- [ ] Motor stepper: driver, microstepping, homing, dan limit switch
- [ ] Motor DC berencoder dan **kontrol PID** (tuning, overshoot, anti-windup)
- [ ] **Keselamatan mesin**: e-stop NC yang memutus daya secara hardware, fail-safe, interlock
- [ ] Mengintegrasikan **PLC** dengan IoT. Untuk CP1E-E20SDR-A kamu, caranya lewat jembatan I/O ESP32, karena PLC ini hanya punya port USB
*Empat butir di bawah ini dipelajari lewat lab sekolah, PKL, atau tempat kerja, karena alat-alatnya (sensor 24 V, pneumatik, VFD 3 fasa) mahal dan belum punya jobsheet seri M. Kamu tidak wajib membelinya sendiri. Yang wajib dikuasai mandiri di tingkat ini adalah JS-M01–M04, jembatan PLC CP1E, dan keselamatan dasar.*

- [ ] **Sensor industri 24 VDC**: proximity induktif/kapasitif dan photoelectric, perbedaan **NPN (sinking)** dan **PNP (sourcing)**, serta cara menyambungkannya ke ESP32 lewat optocoupler
- [ ] **Aktuator pneumatik**: solenoid valve 24 VDC dengan dioda *flyback*, silinder single/double acting, dan relai atau MOSFET penggeraknya
- [ ] **Inverter/VFD** motor 3 fasa: parameter dasar, start/stop dan kecepatan lewat terminal digital/analog, lalu lewat Modbus RTU (lanjutan dari JS-M01)
- [ ] **Wiring panel dan EMI**: kabel *twisted pair shielded* untuk RS-485 dan 4–20 mA, grounding satu titik, pemisahan jalur daya dan sinyal, dan alasan breadboard gagal di dekat motor atau inverter

**Materi** (seri M dibuat khusus untuk tugas ini):

| Jobsheet | Isi |
|---|---|
| [JS-M01](jobsheet/JS-M01-modbus-rtu-rs485.md) | Modbus RTU lewat RS-485 (sensor XY-MD02) |
| [JS-M02](jobsheet/JS-M02-sensor-4-20ma.md) | Sensor industri 4–20 mA untuk level tangki |
| [JS-M03](jobsheet/JS-M03-stepper-mqtt-failsafe.md) | Stepper lewat MQTT dengan homing dan e-stop |
| [JS-M04](jobsheet/JS-M04-pid-motor-dc-encoder.md) | PID kecepatan motor DC berencoder |
| `../iot-cp1e-e20-esp32/` | PLC CP1E ↔ ESP32 ↔ MQTT ↔ Node-RED |

**Proyek bukti**: satu video 3 menit yang memperlihatkan motor dikendalikan dari dashboard, PLC ikut membaca status, dan e-stop ditekan saat motor jalan sampai motor berhenti **walaupun ESP32 sedang di-reset**. Setelah e-stop dilepas, motor **tidak boleh berputar sendiri**; ia baru jalan lagi setelah perintah reset manual (dan homing untuk stepper).

**Ujian naik tingkat**: gambar *wiring* lengkap sistem tingkat 3-mu: daya 220 VAC, 24 VDC, 12 V, dan 3,3 V, lengkap dengan **MCB di sisi 220 VAC**, fuse di sisi DC, **pembumian PE yang terpisah dari 0 V/GND DC**, batas isolasi galvanis (optocoupler atau PSU terisolasi) antara 24 V dan ESP32, serta e-stop hardwired. Minta guru atau teknisi memeriksanya. Lulus kalau tidak ada temuan berbahaya.

### Tingkat 4: Patih (sistem andal dan aman), sekitar bulan 8–10

**Checklist skill**
- [ ] Arsitektur **SCADA mini**: lapis perangkat → broker → basis data → dashboard → alarm
- [ ] Docker dan docker-compose untuk menjalankan seluruh stack dengan satu perintah
- [ ] Basis data *time-series* (InfluxDB) dan dashboard Grafana, dijalankan lewat Docker
- [ ] Firmware kelas produksi: modular, state machine, watchdog, reconnect dengan *backoff*, OTA ber-password, rahasia tidak ikut di-commit
- [ ] **Perawatan prediktif** (*predictive maintenance*): getaran (RMS, FFT), baseline, dan ambang alarm
- [ ] Keamanan: TLS (MQTTS 8883), akun per perangkat, ACL topik, segmentasi jaringan, OWASP IoT Top 10
- [ ] Mengenal protokol industri besar: **OPC UA**, **MQTT Sparkplug B**, Modbus TCP. Pahami cara naik dari topik JSON bebas, ke kontrak topik `pabrik/<area>/<perangkat>/<jenis>` yang dipakai seri M, sampai ke Sparkplug B (birth/death certificate, metrik bertipe) dan *Unified Namespace*

**Materi**: [JS-M05](jobsheet/JS-M05-getaran-predictive-maintenance.md), [`capstone-mini-scada/`](capstone-mini-scada/), `riset-iot-lengkap/06-keamanan-standar-regulasi.md`, `riset-iot-plc-omron/`.

**Proyek bukti**: jalankan **capstone mini-SCADA** (konveyor, sensor benda, penghitung produk, sensor Modbus, dan e-stop). Mulai dengan simulator, lalu pindah ke hardware asli. Tulis laporan uji: apa yang terjadi kalau broker mati, sensor dicabut, atau listrik padam.

**Ujian naik tingkat**: ajak teman menjadi "penyerang". Dia mencoba mengirim perintah MQTT palsu ke konveyormu. Kamu lulus kalau perintahnya ditolak (berkat ACL dan password) dan kejadiannya tercatat. Lakukan uji ini di **jaringan lab milikmu sendiri**, bukan jaringan sekolah atau umum. Pada percobaan pertama, pakai simulator atau LED indikator, bukan konveyor asli, supaya ACL yang masih bocor tidak menggerakkan mesin.

### Tingkat 5: Raja (integrasi, pengaruh, dan reputasi), sekitar bulan 11–12 dan seterusnya

**Checklist skill**
- [ ] Merancang sistem untuk **klien nyata** (bengkel, UMKM, sekolah, atau peternakan), mulai dari survei, daftar kebutuhan, BOM, sampai biaya operasional (TCO)
- [ ] Mendokumentasikan sistem sampai orang lain bisa memasang dan merawatnya tanpa bertanya kepadamu
- [ ] Mengajar: membuat jobsheet sendiri dan membimbing adik kelas
- [ ] Ikut lomba atau sertifikasi, dan membangun portofolio publik

**Materi**: [01-jalan-reputasi-karier.md](01-jalan-reputasi-karier.md), `riset-iot-lengkap/07-aplikasi-tren-karier.md`, `riset-iot-lengkap/09-operasional-ekonomi.md`.

**Proyek bukti**: satu sistem IoT yang **dipakai orang lain** minimal 1 bulan, lengkap dengan testimoni dan data hasilnya (misalnya "pompa air bengkel berhenti otomatis, hemat X kWh per bulan").

**Ujian akhir (penobatan)**: presentasikan portofolio 10 menit di depan guru, juri lomba, atau calon atasan, lalu jawab pertanyaan teknis mereka. Gelar raja datang dari pengakuan orang lain, bukan dari pengakuan sendiri.

## 3. Rencana 12 bulan (2027)

| Bulan | Tingkat | Fokus | Target akhir bulan |
|---|---|---|---|
| Jan | 1 | JS01–JS06, multimeter, datasheet | 6 jobsheet dengan foto dan tabel |
| Feb | 1 | JS07–JS12, ujian tingkat 1 | Lulus ujian 2 jam |
| Mar | 2 | MQTT, Mosquitto, Node-RED | Dashboard ruang bengkel |
| Apr | 2 | Log data, Telegram, Tailscale | Sistem berjalan 7 hari, ujian router |
| Mei | 3 | JS-M01 Modbus, JS-M02 4–20 mA | Data sensor industri masuk Grafana |
| Jun | 3 | JS-M03 stepper, JS-M04 PID | Video kontrol motor |
| Jul | 3 | Jembatan PLC CP1E, *wiring* keselamatan | Video e-stop dan wiring lolos diperiksa |
| Agu | 4 | Docker, InfluxDB, Grafana, capstone versi simulator | Stack mini-SCADA jalan di laptop |
| Sep | 4 | Capstone dengan hardware asli, JS-M05 getaran | Konveyor mini jalan, ada alarm getaran |
| Okt | 4 | Keamanan: TLS, ACL, uji penyerang | Lulus ujian penyerang |
| Nov | 5 | Proyek klien nyata | Sistem terpasang di tempat orang lain |
| Des | 5 | Portofolio, presentasi, lomba/sertifikasi | Penobatan 🎉 |

Tabel ini adalah jadwal **mengerjakan**. Jadwal **memublikasikan** di [bab 01 §8](01-jalan-reputasi-karier.md) sengaja tertinggal sekitar satu periode, karena kamu hanya memamerkan proyek yang sudah selesai diuji.

**Ritme mingguan** (sekitar 8–10 jam per minggu):
- 2 sesi praktik (masing-masing 3 jam): merangkai dan menulis kode.
- 1 sesi dokumentasi (1 jam): foto, tabel, commit ke GitHub, dan catatan "apa yang gagal minggu ini".
- 1 sesi teori (1 jam): satu bagian dari `riset-iot-lengkap/`.
- Setiap akhir bulan: unggah satu video demo, walaupun pendek.

## 4. Daftar belanja bertahap

Harga tidak dicantumkan karena berbeda jauh antartoko dan cepat berubah. Cek marketplace sebelum membeli, dan beli sesuai tingkat supaya tidak boros.

| Tingkat | Barang | Catatan |
|---|---|---|
| 1 | NodeMCU ESP8266 (untuk JS01–JS12) dan ESP32 DevKit V1 (2 buah, untuk tingkat 3 ke atas), breadboard, kabel jumper, resistor/LED/tombol, DHT11/DS18B20, OLED SSD1306, multimeter | Sebagian mungkin sudah kamu punya dari JS01–JS12 |
| 2 | Tidak perlu barang baru; pakai laptop atau mini PC sebagai server | Mini PC bekas atau Raspberry Pi cocok untuk server 24 jam |
| 3 | Modul RS-485 **3,3 V (MAX3485/SP3485)** dan sensor XY-MD02; transmitter 4–20 mA, ADS1115, resistor shunt presisi 150 Ω (1% metal film), resistor seri 1 kΩ, dan dioda Zener/TVS 3,3 V; NEMA17, driver A4988/TMC2208, kapasitor elektrolit ≥100 µF 35–50 V untuk VMOT, limit switch NC, resistor pull-up 4,7 kΩ, dan kapasitor 100 nF; motor DC berencoder dan driver TB6612FNG; tombol e-stop jamur NC; power supply 24 V dan 12 V; optocoupler PC817 atau modul optocoupler; fuse, PTC, dan terminal block | Beli per jobsheet, jangan sekaligus. Kalau terlanjur punya modul MAX485 5 V, jalur RO → RX ESP32 wajib diberi pembagi tegangan |
| 4 | MPU6050/ADXL345, sensor IR, motor konveyor mini atau kit konveyor, box panel kecil, rel DIN | Untuk capstone |
| 5 | Sesuai kebutuhan klien | Masukkan biaya ke BOM dan tagih dengan wajar |

PLC CP1E-E20SDR-A sudah kamu punya. Seri E-type ini hanya punya port USB, jadi untuk sementara pakai jembatan I/O. Kalau suatu saat ingin integrasi PLC langsung lewat jaringan:
- **Ethernet bawaan**: pilih **CP2E-N** (atau CP1L-EL/EM).
- **CP1E-N tidak punya Ethernet bawaan.** Varian N14/N20 dan N30/40/60S hanya punya RS-232C tanpa slot option board. Varian S1 punya RS-232C dan RS-485. Hanya varian N30/40/60 (non-S) dan NA20 yang bisa ditambah option board Ethernet (CP1W-CIF41) atau RS-485 (CIF11/12).

Detailnya ada di `../riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md`.

## 5. Aturan seorang raja (jangan dilanggar)

1. **Keselamatan nomor satu.** Fungsi keselamatan seperti e-stop tidak boleh bergantung pada Wi-Fi, MQTT, atau software. Ia harus memutus daya secara hardware.
2. **Jangan pegang 220 VAC tanpa pendamping** yang kompeten, dan selalu pakai fuse serta MCB. Sebelum menyentuh atau mengubah wiring, matikan MCB lalu pastikan dengan multimeter bahwa tegangannya benar-benar 0 V. Jangan pernah bekerja pada rangkaian bertegangan.
3. **Tidak ada password bawaan** dan tidak ada broker anonymous yang terbuka ke internet.
4. **Commit setiap minggu.** Kerja yang tidak terdokumentasi dianggap tidak pernah terjadi.
5. **Catat kegagalan.** Raja dikenal karena bisa memperbaiki, dan catatan kegagalanmu adalah bahan belajar paling berharga.
6. **Ajarkan apa yang sudah kamu kuasai.** Cara tercepat menguasai sesuatu adalah dengan mengajarkannya.

## 6. Peta materi di repo ini

```
GW/
├── jobsheet-esp8266-smk/          Tingkat 1 (JS01–JS12)
├── Jobsheet_ESP8266_MQTT_...md    Tingkat 2
├── riset-iot-lengkap/             Teori semua tingkat (bab 01–09)
├── iot-cp1e-e20-esp32/            Tingkat 3 (PLC CP1E)
├── riset-iot-plc-omron/           Tingkat 3–4 (opsi PLC Omron)
└── raja-iot-mekatronika/
    ├── 00-roadmap-raja-iot.md     ← kamu di sini
    ├── 01-jalan-reputasi-karier.md Tingkat 1–5 (portofolio, lomba, sertifikasi, karier)
    ├── jobsheet/JS-M01…M05        Tingkat 3–4
    └── capstone-mini-scada/       Tingkat 4
```
