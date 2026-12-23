# 05 · Kasus Nyata, Pola Gagal, dan Resep Kombinasi

Bagian ini memperlihatkan penerapan pola [`01-pola.md`](01-pola.md) di dunia nyata, 5 pola gagal yang terus berulang, dan 8 resep sistem utuh dari Rp0/bulan sampai kelas pabrik. Untuk teori protokol, konektivitas, dan keamanan, rujuk [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md)–[`06-keamanan-standar-regulasi.md`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md).

## Intinya

1. **Proyek IoT yang awet biasanya sederhana dan langsung terpakai**—seperti NodeMCU ESP8266 di Sensor.Community atau catatan SD card Safecast—bukan yang paling canggih.
2. **Lima sebab gagal yang terus berulang:** vendor tutup, cloud mati, baterai tekor, WiFi tumbang, dan keamanan asal-asalan.
3. **Utamakan *local-first* (jalan lokal dulu):** pengaman dan tombol fisik harus tetap hidup saat internet mati; cloud cukup untuk pantau dan laporan.
4. **Rp0/bulan sudah cukup untuk mayoritas proyek SMK dan UMKM kecil** memakai Mosquitto, Node-RED, dan Grafana lokal atau kuota gratis cloud.
5. **Delapan resep di bawah melengkapi 5 topologi jaringan di [`03-jaringan-akses.md`](03-jaringan-akses.md)** dengan paket lengkap: perangkat, broker, jaringan, simpan, tampilan, dan perkiraan biaya bulanan.

---

## 1. Sepuluh Kasus IoT Nyata (Indonesia dan Dunia)

Kode pola mengacu ke [`01-pola.md`](01-pola.md). Semua situs proyek dicek **Desember 2026**.

| # | Proyek (Wilayah / Sifat) | Masalah | Pola | Pelajaran untuk Bengkel SMK |
|---:|---|---|---|---|
| 1 | **[JALA Tech — Baruno/Baruni](https://jala.tech)** (Indonesia, komersial) | Kualitas air tambak udang (DO, pH, suhu, salinitas) cepat berubah dan memicu gagal panen. | P1, P5, P6, P12 | Nilai IoT ada di keputusan cepat (kincir/ganti air), bukan grafik indah. |
| 2 | **[Nafas Indonesia](https://nafas.co.id)** (Indonesia, publik/komersial) | Data polusi kota terlalu jarang; warga butuh angka PM2.5 di lingkungan sekitar (*hyperlocal*). | P1, P4, P5 | Sensor luar ruang wajib dirawat dan dikalibrasi rutin agar angkanya dipercaya. |
| 3 | **[Pantau Banjir Jakarta](https://pantaubanjir.jakarta.go.id)** (Indonesia, Pemprov DKI) | Warga dan petugas butuh status tinggi muka air pintu air, waduk, dan pompa saat hujan deras. | P1, P4, P5, P12 | Status berjenjang (Siaga 1–4) jauh lebih berguna daripada angka mentah saja. |
| 4 | **[Sensor.Community](https://sensor.community)** — eks Luftdaten (Global, *open source*) | Warga ingin memantau debu PM2.5/PM10 murah tanpa stasiun mahal. | P1, P4 | **NodeMCU ESP8266 + SDS011** (lihat proyek #25 di [`13-ide-proyek.md`](../ensiklopedia-esp8266/13-ide-proyek.md)) bisa mendunia bila firmware dan panduannya terbuka. |
| 5 | **[AirGradient](https://www.airgradient.com/)** (Global, *open source*) | CO₂ kelas dan polusi luar jarang terukur dengan alat terbuka. | P1, P4, P5, P7 | Desain ESP32-C3 terbuka + dukungan MQTT/lokal mencegah sekolah terkunci vendor. |
| 6 | **[Home Assistant](https://www.home-assistant.io/) + [ESPHome](https://esphome.io/)** (Global, *open source*) | Alat rumah pintar komersial lambat dan mati saat internet putus. | P1, P2, P3, P4, P5 | Prinsip **lokal dulu**: saklar dan aturan tetap jalan di LAN tanpa cloud. |
| 7 | **[Safecast bGeigie Nano](https://safecast.org/devices/bgeigie-nano/)** (Jepang/Global, *open source*) | Pasca-Fukushima 2011, publik butuh peta radiasi rinci per jalan. | P1, P6, P9 | IoT tidak wajib *real-time*: simpan ke SD card + GPS lalu unggah belakangan (P6) paling tangguh. |
| 8 | **[Meshtastic](https://meshtastic.org/)** (Global, *open source*) | Komunikasi teks/telemetri di area tanpa sinyal seluler. | P1, P6, P9, P11 | ESP32 + LoRa bisa membentuk *mesh* tanpa pulsa—patuhi pita lokal Indonesia (920–923 MHz). |
| 9 | **[OpenEnergyMonitor](https://openenergymonitor.org)** (UK/Global, *open source*) | Pantau beban listrik dan panel surya rumah/bengkel secara aman. | P1, P4, P5, P7 | Sensor arus jepit (*CT clamp*) + MQTT ke Emoncms lokal lebih aman daripada memutus kabel 220 VAC. |
| 10 | **[United Manufacturing Hub](https://www.umh.app/)** (Jerman/Global, *open source*) | Data PLC lintas merek di pabrik terpecah di silo masing-masing. | P1, P4, P6, P7 | Satu struktur topik MQTT (*Unified Namespace*) memudahkan tambah dasbor tanpa mengubah ladder PLC. |

---

## 2. Lima Pola Gagal yang Berulang

| Pola Gagal | Contoh Nyata Bersumber | Akar Masalah | Cara Mencegah |
|---|---|---|---|
| **1. Vendor tutup** | **Revolv** (2016) dimatikan Nest; **Insteon** (Apr 2022) mati mendadak sebelum diambil alih pemilik baru; **Google Cloud IoT Core** dipensiunkan **16 Agu 2023**. | Perangkat terkunci ke satu server tertutup. | Pakai **MQTT** standar, simpan logika inti lokal, dan buat alamat broker mudah diganti. |
| **2. Cloud mati (*outage*)** | **Gangguan AWS US-East-1 (19–20 Okt 2025)** akibat bug DNS DynamoDB melumpuhkan **Ring** dan mengunci suhu/posisi **kasur pintar Eight Sleep** karena tak ada kendali lokal saat itu. | *Fail-unsafe*: fungsi dasar 100% bergantung server jauh. | Taruh batas pengaman di ESP/PLC (P5) dan sediakan **tombol fisik manual** (STOP lokal wajib menang). |
| **3. Baterai tekor** | **Nest Thermostat (Jan 2016)**: bug firmware v5.1.3/5.1.5 menguras baterai ~2 minggu setelah update hingga alat mati di musim dingin dan harus diisi USB manual. | *Sleep* terganggu atau *retry* sinyal tanpa henti; tidak diuji jangka panjang. | Uji baterai beberapa hari; hindari papan dev utuh (lihat P9 [`01-pola.md`](01-pola.md)); batasi *retry* WiFi. |
| **4. WiFi tumbang** | **Google Home / Chromecast (Jan 2018)**: bug Android Cast membanjiri WiFi >100.000 paket mDNS saat bangun tidur hingga banyak router rumahan (TP-Link, Netgear, Asus, Linksys) hang. | Banyak klien kirim/sambung ulang serentak tanpa jeda. | Pakai *backoff* + jeda acak (*jitter*) saat *reconnect*; SSID 2,4 GHz khusus bengkel; 2 AP untuk 36 siswa ([`03-jaringan-akses.md`](03-jaringan-akses.md)). |
| **5. Keamanan lemah** | **Termometer akuarium kasino (menurut laporan Darktrace, 2017)**: sensor WiFi lemah dibobol untuk melompat ke jaringan sama dan mencuri ~10 GB data VIP (lihat juga **Mirai 2016** di [`06-keamanan`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md)). | Sandi bawaan, port terbuka, jaringan IoT bercampur server inti. | Ganti sandi, wajib TLS + ACL broker, pisahkan VLAN IoT, dan **jangan pernah buka PLC ke internet**. |

---

## 3. Delapan Resep Kombinasi Lengkap (Rp0 s.d. Kelas Pabrik)

Lima resep di [`03-jaringan-akses.md`](03-jaringan-akses.md) fokus pada **jalur jaringan**. Delapan resep berikut merakit **paket utuh** dari perangkat sampai tampilan. Pilih broker di [`02-broker.md`](02-broker.md) atau coba [`pemilih.html`](pemilih.html).

| # | Skenario | Perangkat | Broker & Jaringan | Simpan & Tampilan | Pola | Biaya Bulanan |
|---:|---|---|---|---|---|---|
| **R1** | **Alarm 1 Hari** (kulkas, pintu, bel) | NodeMCU / ESP32 + 1–2 sensor | Tanpa broker (HTTPS Telegram) atau Mosquitto LAN | Log CSV opsional + **Bot Telegram** / Node-RED | P1, P4, P5, P12 | **Rp0** |
| **R2** | **Rumah Pintar *Local-First*** (anti cloud mati) | ESP32/ESP8266 (ESPHome/MQTT) + relay | **Home Assistant** + Mosquitto LAN; luar rumah via Tailscale Personal | SQLite lokal + **Home Assistant** | P1, P2, P3, P4, P5 | **Rp0** layanan (listrik mini PC ~5–15 W: *perkiraan* Rp10rb–Rp25rb) |
| **R3** | **Lab SMK 36 Siswa + Arsip 1 Semester** | 15–36 NodeMCU/ESP32 + sensor | Mosquitto + Node-RED di PC guru, 2 AP 2,4 GHz LAN | **InfluxDB** / **TimescaleDB** lokal + **Grafana** lokal | P1, P2, P4, P5 | **Rp0** |
| **R4** | **Tugas Akhir / UMKM Tanpa PC 24 Jam** | ESP32 (TLS) + sensor + aktuator berbatas lokal | Broker cloud gratis via MQTTS keluar ([`02-broker.md`](02-broker.md)) + WiFi/MiFi 4G | **InfluxDB Cloud Free** (retensi 30 hari) + **Grafana Cloud Free** (14 hari) | P1, P2, P3, P4, P5 | **Rp0** cloud + kuota MiFi bila terpisah (*perkiraan* Rp30rb–Rp75rb) |
| **R5** | **Lahan Jauh Tanpa WiFi/PLN** (kebun, tambak) | ESP32 baterai + LoRa AS923-2 + surya + SD + RTC | LoRa P2P atau **TTN Sandbox** gratis (FUP 30 dtk uplink/hari) → gateway 4G | Buffer SD + InfluxDB + **Grafana** / Telegram | P1, P4, P5, P6, P9 | **Rp0** TTN + kuota SIM gateway (*perkiraan* Rp30rb–Rp100rb) |
| **R6** | **PLC Omron CP1E + OEE Ringan** | CP1E-E20SDR-A + jembatan optocoupler PC817 + ESP32 ([panduan](../iot-cp1e-e20-esp32/README.md)) | Mosquitto di VLAN bengkel; luar hanya **MQTT Bridge 1 arah (`out`)** atau dasbor baca-saja via Tailscale/Cloudflare Access | **TimescaleDB** lokal + **Grafana** lokal | P1, P4, P5, P7, P10 | **Rp0** lokal, atau mulai **Rp50.000** bila pakai VPS mirror baca-saja |
| **R7** | **Armada UMKM Multi-Cabang** (10–50 titik) | ESP32 MQTTS atau Mosquitto per cabang | Broker *self-hosted* di **VPS sendiri** + MQTTS 8883 keluar; admin via WireGuard/Tailscale | **TimescaleDB** / InfluxDB + **Grafana** + Node-RED di VPS | P1, P2, P3, P4, P5, P6 | Mulai **Rp50.000** (Biznet NEO Lite XS 1.1) / **$4** (DigitalOcean); paket 2 GB RAM *perkiraan* **Rp100rb–Rp200rb** + domain (*perkiraan*) |
| **R8** | **Kelas Pabrik / Lini Produksi** | PLC industri / edge IPC + Modbus/OPC UA + sensor getaran | **UMH** / klaster broker *on-premise* atau **AWS IoT Core** ($0,08/jt menit + $1/jt pesan 5 KB); zona OT–IT terpisah (IEC 62443) | TimescaleDB/InfluxDB klaster + **Grafana** / SCADA + tiket alarm | P1, P2, P4, P5, P6, P7, P8, P10 | Mulai *perkiraan* **puluhan dolar** (contoh AWS IoT Core: 50 mesin × 1 pesan/10 dtk ≈ 13 jt pesan ≈ ~$13 + koneksi ~$0,18, belum DB) s.d. **jutaan rupiah** (*perkiraan*) |

> **Aturan keselamatan R6 & R8:** Jangan pernah membuka PLC atau kendali mesin ke internet. Tombol **STOP lokal (NC)** di rangkaian keras PLC harus selalu menang.

---

## Sumber

### Proyek nyata & kasus gagal (dicek 2026-12)
- **JALA Tech:** https://jala.tech | **Nafas Indonesia:** https://nafas.co.id | **Pantau Banjir Jakarta:** https://pantaubanjir.jakarta.go.id — *dicek 2026-12*
- **Sensor.Community:** https://sensor.community | **AirGradient:** https://www.airgradient.com/ | **Home Assistant & ESPHome:** https://www.home-assistant.io/ & https://esphome.io/ — *dicek 2026-12*
- **Safecast bGeigie Nano:** https://safecast.org/devices/bgeigie-nano/ | **Meshtastic:** https://meshtastic.org/ | **OpenEnergyMonitor:** https://openenergymonitor.org | **United Manufacturing Hub:** https://www.umh.app/ — *dicek 2026-12*
- **Insteon (mati Apr 2022):** https://www.cepro.com/news/insteon-down/99350/ — *dicek 2026-12*
- **Google Cloud IoT Core (dipensiunkan 16 Agu 2023):** https://docs.cloud.google.com/dotnet/docs/reference/Google.Cloud.Iot.V1/latest — *dicek 2026-12*
- **Revolv (2016):** https://www.i-programmer.info/news/91-hardware/9611-nest-shutting-down-smart-home-hub-servers-the-danger-of-the-cloud.html
- **AWS Okt 2025, kasur Eight Sleep:** https://www.techradar.com/home/smart-home/smart-bed-owners-experience-aws-nightmare-as-outage-leaves-them-sweating-and-stuck-in-upright-position
- **Baterai Nest (Jan 2016):** https://www.theregister.com/2016/01/14/nest_foul_up/
- **Google Cast dan router (Jan 2018):** https://www.engadget.com/2018/01/16/google-chromecast-messing-wifi-connections/
- **Akuarium kasino (2017):** https://www.dailyherald.com/business/20170722/how-hackers-used-a-fish-tank-to-breach-a-casino/ (asalnya satu laporan Darktrace; nama kasino tidak pernah dibuka dan belum ada konfirmasi independen)

### Harga & batas gratis (dicek 2026-12)
- **Grafana Cloud Free** (10.000 seri aktif, retensi 14 hari): https://grafana.com/pricing — *dicek 2026-12*
- **InfluxDB Cloud Serverless Free** (retensi 30 hari, 2 bucket, 5 MB/5 mnt): https://www.influxdata.com/influxdb-pricing/ — *dicek 2026-12*
- **AWS IoT Core** ($0,08/juta menit koneksi; $1,00/juta pesan 5 KB s.d. 1 miliar pesan): https://aws.amazon.com/iot-core/pricing/ — *dicek 2026-12*
- **The Things Network FUP** (30 dtk uplink/hari, 10 downlink/hari): https://www.thethingsnetwork.org/docs/lorawan/limitations/ — *dicek 2026-12*
- **VPS rujukan:** Biznet GIO NEO Lite Rp50.000/bln (https://biznetgio.com/pricelist) & DigitalOcean $4/bln (https://www.digitalocean.com/pricing/droplets) — *dicek 2026-12*. Tarif kuota SIM, listrik rumah, domain, dan total biaya pabrik ditandai *perkiraan* (*belum terverifikasi* per paket).

### Tautan internal
- [`01-pola.md`](01-pola.md) | [`02-broker.md`](02-broker.md) | [`03-jaringan-akses.md`](03-jaringan-akses.md) | [`04-ide-kreatif.md`](04-ide-kreatif.md) | [`pemilih.html`](pemilih.html) | [`../ensiklopedia-esp8266/13-ide-proyek.md`](../ensiklopedia-esp8266/13-ide-proyek.md) | [`../iot-cp1e-e20-esp32/README.md`](../iot-cp1e-e20-esp32/README.md)
