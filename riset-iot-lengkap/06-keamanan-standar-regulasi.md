# 06 · Keamanan, Standar, Privasi, dan Regulasi IoT

## Ringkasan

Keamanan merupakan aspek krusial sekaligus paling sering terabaikan dalam *Internet of Things* (IoT), karena keterbatasan daya, memori, dan biaya sering membuat proteksi ditunda sejak awal desain. Bab ini mengulas lanskap ancaman IoT (termasuk *botnet* Mirai dan serangan fisik), kerangka risiko OWASP IoT Top 10, serta pertahanan berlapis mulai dari perangkat keras hingga segmentasi jaringan. Selain teknis, dibahas pula standar internasional utama (ETSI EN 303 645, IEC 62443, NIST IR 8259, ISO/IEC 30141), prinsip privasi sejak desain (*privacy by design*), dan regulasi Indonesia (sertifikasi perangkat telekomunikasi, TKDN, frekuensi LoRa AS923-2, serta UU PDP No. 27 Tahun 2022). Seluruh konsep dihubungkan ke praktik SMK menggunakan ESP8266/ESP32, MQTT, dan Node-RED.

---

## 1. Lanskap Ancaman Keamanan IoT

Berbeda dengan server *Information Technology* (IT) di ruang terkunci, perangkat IoT tersebar di rumah, ruang publik, lahan, hingga pabrik. Permukaan serangannya (*attack surface*) mencakup fisik perangkat, jaringan nirkabel, dan ekosistem *cloud*/aplikasi:

- ***Botnet* IoT dan Kredensial Bawaan (Kasus Mirai)**: Pada 2016, *malware* **Mirai** membajak ratusan ribu kamera IP, *router*, dan DVR dengan memindai port Telnet terbuka (terutama port 23 dan 2323) lalu mencoba daftar pendek kata sandi bawaan pabrik (*default credentials*). Armada perangkat tersebut dipakai melancarkan serangan *Distributed Denial of Service* (DDoS) besar ke penyedia DNS (Dyn). Turunan Mirai masih aktif hingga kini dengan menyasar perangkat yang tidak pernah diperbarui.
- **Penyadapan dan *Man-in-the-Middle* (MitM)**: Banyak perangkat murah memakai HTTP atau MQTT dalam teks polos (*plaintext*). Penyerang di jaringan yang sama dapat menyadap kredensial, memalsukan data sensor, atau menyuntikkan perintah aktuator.
- **Ekstraksi *Firmware* dan *Physical Tampering***: Akses fisik memungkinkan penyerang membuka selubung perangkat, terhubung ke port *debug* (UART, JTAG, SWD), atau membaca cip *flash* SPI untuk mengambil *firmware* beserta kunci API dan kata sandi *hardcoded*.
- ***Replay Attack* dan *Spoofing* Radio**: Sinyal radio sederhana tanpa mekanisme *rolling code*/*nonce* dapat direkam lalu dipancarkan ulang untuk memicu aksi tanpa mengetahui kunci enkripsi.
- **Ancaman Lingkungan Industri (IIoT/OT)**: Pada sistem *Operational Technology* (OT), peretasan berdampak langsung pada keselamatan jiwa dan kerusakan mesin—sebagaimana diperlihatkan insiden historis Stuxnet dan Triton/Trisis.

---

## 2. OWASP IoT Top 10

*Open Worldwide Application Security Project* (OWASP) merilis **OWASP IoT Top 10** (rujukan utama yang luas dipakai adalah edisi 2018; status pembaruan resmi Top 10 pasca-2018 *[perlu verifikasi]*, sementara OWASP juga menerbitkan *IoT Security Verification Standard* / ISVS):

1. **I1 — Kata Sandi Lemah, Mudah Ditebak, atau *Hardcoded***: Termasuk kredensial bawaan pabrik seragam dan rahasia tertanam dalam *firmware*.
2. **I2 — Layanan Jaringan Tidak Aman**: Port dan layanan yang tidak dibutuhkan (Telnet, FTP, antarmuka *debug*) dibiarkan terbuka.
3. **I3 — Antarmuka Ekosistem Tidak Aman**: Celah autentikasi, enkripsi, atau validasi input pada API *cloud*, web, atau aplikasi seluler.
4. **I4 — Ketiadaan Mekanisme Pembaruan Aman**: Perangkat tak dapat diperbarui atau tidak memverifikasi tanda tangan digital *firmware*.
5. **I5 — Komponen Usang atau Tidak Aman**: Pemakaian pustaka pihak ketiga, *SDK*, atau sistem operasi lama yang sudah memiliki celah publik.
6. **I6 — Perlindungan Privasi Tidak Memadai**: Pengumpulan data pribadi berlebih tanpa persetujuan jelas atau penyimpanan tanpa enkripsi.
7. **I7 — Transfer dan Penyimpanan Data Tidak Aman**: Kurangnya enkripsi dan kontrol akses pada data saat transit (*in transit*) maupun tersimpan (*at rest*).
8. **I8 — Ketiadaan Manajemen Perangkat**: Tidak ada inventarisasi aset, pemantauan keamanan armada, pencabutan akses, atau *decommissioning* aman.
9. **I9 — Pengaturan Bawaan (*Default Settings*) Tidak Aman**: Perangkat dikirim dalam kondisi serba terbuka dan membebankan pengamanan pada pengguna.
10. **I10 — Kurangnya Penguatan Fisik (*Physical Hardening*)**: Port *debug* dibiarkan aktif dan memori lokal tidak dilindungi pada produk akhir.

---

## 3. Arsitektur Pertahanan Berlapis (*Defense-in-Depth*)

Keamanan IoT tidak boleh bergantung pada satu lapis saja (misalnya sekadar kata sandi Wi-Fi), melainkan menerapkan pertahanan berlapis (*defense-in-depth*):

```mermaid
flowchart LR
    subgraph D["1. Lapisan Perangkat"]
        D1["Secure Boot & Root of Trust"]
        D2["Flash Encryption & Secure Element"]
        D3["Signed OTA & Anti-Rollback"]
    end

    subgraph N["2. Lapisan Jaringan & Transport"]
        N1["Segmentasi VLAN / Zona OT-IT"]
        N2["Firewall Default-Deny"]
        N3["TLS 1.2/1.3, mTLS, atau DTLS"]
    end

    subgraph C["3. Lapisan Platform & Tata Kelola"]
        C1["PKI & Identitas Unik Perangkat"]
        C2["ACL Topik & Least Privilege"]
        C3["Audit Log, Monitoring & PDP"]
    end

    D --> N --> C
```

### 3.1 Enkripsi Komunikasi: TLS, mTLS, dan DTLS
- ***Transport Layer Security* (TLS 1.2 / 1.3)**: Mengenkripsi protokol TCP (HTTPS, MQTTS, AMQPS) untuk menjamin kerahasiaan, integritas, dan autentikasi server menggunakan sertifikat *Certificate Authority* (CA).
- ***Mutual TLS* (mTLS)**: Autentikasi dua arah—perangkat memverifikasi server dan server memverifikasi sertifikat X.509 unik milik perangkat. Pola ini menjadi standar utama platform *cloud* dan industri (seperti AWS IoT Core) karena menghilangkan ketergantungan pada kata sandi statis.
- ***Datagram Transport Layer Security* (DTLS)**: Padanan TLS untuk protokol berbasis UDP seperti CoAP dan LwM2M.
- **Catatan sumber daya**: Sesi TLS pada mikrokontroler membutuhkan tambahan memori tipikal 30–50 KB RAM. Kriptografi kurva eliptik (ECDSA/ECDHE P-256) jauh lebih ringan dibanding RSA-2048 bagi perangkat berdaya rendah.

### 3.2 *Secure Boot* dan *Flash Encryption*
- ***Secure Boot***: Memastikan perangkat hanya menjalankan *firmware* bertanda tangan digital resmi. Dimulai dari *Hardware Root of Trust* (ROM permanen dan *hash*/kunci publik pada memori *one-time programmable* / eFuse), ROM memverifikasi *bootloader*, lalu *bootloader* memverifikasi aplikasi sebelum dieksekusi.
- ***Flash Encryption***: Mengenkripsi isi memori *flash* eksternal memakai kunci unik per perangkat yang tersimpan tersembunyi di eFuse. Pada keluarga ESP32 modern (ESP32-S2/S3/C3/C6), pengendali *flash* menerapkan AES-XTS (128/256-bit) secara transparan (ESP32 generasi awal memakai skema AES-256 berbasis alamat). Jika cip *flash* dicabut dan dibaca paksa, isinya hanya berupa data acak.

### 3.3 Identitas Perangkat, Sertifikat, dan *Secure Element*
Setiap perangkat harus memiliki kunci privat dan sertifikat unik—bukan berbagi satu kredensial untuk seluruh armada. Bila satu unit dicuri, aksesnya dapat dicabut (*revoke*) melalui *Certificate Revocation List* (CRL) atau daftar blokir broker tanpa memengaruhi unit lain.

Untuk perlindungan maksimal, kunci privat disimpan di ***Secure Element*** terpisah (seperti ATECC608B atau *Trusted Platform Module* / TPM 2.0) atau *Trusted Execution Environment* (ARM TrustZone). Operasi penandatanganan mTLS berjalan di dalam cip tersebut sehingga kunci privat tidak pernah keluar ke RAM mikrokontroler.

### 3.4 Pembaruan Aman (*Secure OTA*)
Mekanisme distribusi armada dan partisi A/B dibahas di Bab 05; dari sisi keamanan, *Over-the-Air* (OTA) wajib memenuhi empat syarat:
1. **Saluran terenkripsi**: Pengunduhan *firmware* melalui HTTPS/TLS.
2. ***Code Signing***: Verifikasi tanda tangan kriptografis (bukan sekadar *checksum* MD5/CRC32) sebelum aktivasi *firmware* baru.
3. ***Anti-Rollback***: Memakai penghitung versi keamanan (*security version counter*) di eFuse/OTP agar penyerang tidak bisa memaksa *downgrade* ke *firmware* resmi versi lama yang rentan.
4. ***Fail-Safe Fallback***: *Bootloader* otomatis kembali ke partisi sehat sebelumnya bila *firmware* baru gagal lulus uji mandiri pasca-boot.

### 3.5 Segmentasi Jaringan dan *Zero Trust*
Perangkat IoT harus dipisahkan dari jaringan komputer kantor dan server inti:
- **VLAN Khusus IoT**: Terapkan *client isolation* dan *firewall* *default-deny* yang hanya membuka lalu lintas keluar (*egress*) esensial (misalnya port 8883 MQTTS dan port 123 NTP).
- **Zona dan Konduit (*Zones and Conduits*)**: Pada IIoT, pisahkan jaringan OT (sensor/PLC) dari IT melalui *Industrial DMZ* sesuai model Purdue / IEC 62443.
- ***Zero Trust***: Setiap koneksi tetap diautentikasi, dienkripsi, dan dibatasi hak aksesnya (*least privilege*) meski berada di jaringan lokal.

---

## 4. Standar Internasional Keamanan dan Arsitektur IoT

| Standar | Penerbit | Cakupan | Poin Kunci | Target Utama |
|---|---|---|---|---|
| **ETSI EN 303 645** | ETSI (Eropa) | *Consumer IoT* (rumah pintar, kamera ritel, *wearable*) | 13 ketentuan keamanan + privasi; 3 pilar utama: larangan *default password* universal, pelaporan kerentanan, dan *update* berkala | Produsen IoT konsumen & regulator (rujukan UK PSTI dan EU CRA) |
| **IEC 62443** | IEC / ISA | Sistem Otomasi & Kontrol Industri (IACS / OT / IIoT) | 4 seri: Umum, Kebijakan, Sistem (*Zones & Conduits*, *Security Levels* SL 1–4), dan Komponen (62443-4-1 *secure SDL*, 62443-4-2 teknis produk) | Pemilik pabrik, integrator, dan vendor perangkat industri |
| **NIST IR 8259 / 8259A** | NIST (AS) | Aktivitas produsen & kapabilitas dasar perangkat | 6 aktivitas produsen (8259) & 6 kapabilitas inti (8259A): identifikasi, konfigurasi, proteksi data, akses antarmuka, *update*, kesadaran status keamanan | Produsen perangkat IoT & pengadaan sektor publik |
| **ISO/IEC 30141** | ISO / IEC | Arsitektur Referensi IoT | 6 domain arsitektur dengan *trustworthiness* (keamanan, privasi, keselamatan, keandalan, ketangguhan) sebagai sifat lintas-lapisan | Arsitek sistem dan organisasi lintas sektor |

Catatan ekspor: *EU Cyber Resilience Act* (CRA) berlaku bertahap pada 2024–2027 bagi produk berelemen digital (termasuk IoT) yang masuk pasar Uni Eropa *[tenggat rinci tiap pasal CRA: perlu verifikasi]*.

---

## 5. Privasi dalam Ekosistem IoT (*Privacy by Design*)

Sistem yang terenkripsi belum tentu menjaga privasi bila tetap mengumpulkan data berlebihan tanpa izin. Tantangan privasi IoT bersifat khas: perangkat sering tanpa layar antarmuka, merekam pasif terus-menerus, dan metadata sederhana (misalnya pola daya *smart meter*) dapat menyingkap kebiasaan penghuni rumah.

Prinsip ***Privacy by Design*** dan ***Privacy by Default*** mencakup:
- **Minimalisasi Data**: Kumpulkan data seminimal mungkin; proses video/audio di *edge* dan kirim hasil olahan (misalnya jumlah orang), bukan rekaman mentah.
- **Anonimisasi dan Pseudonimisasi**: Pisahkan ID perangkat dari identitas individu dan kurangi presisi lokasi bila tidak diperlukan.
- **Retensi Terbatas & Penghapusan Bersih**: Hapus otomatis data kedaluwarsa dan sediakan *factory reset* yang membersihkan seluruh kredensial sebelum perangkat dijual atau dibuang.

---

## 6. Regulasi IoT di Indonesia

Sejak akhir 2024 terjadi perubahan nomenklatur dari Kementerian Kominfo menjadi **Kementerian Komunikasi dan Digital (Komdigi)** dan Ditjen SDPPI menjadi **Direktorat Jenderal Infrastruktur Digital (DJID)** *[rincian unit layanan teknis DJID per akhir 2026: perlu verifikasi]*. Nama lama tetap dicantumkan untuk memudahkan penelusuran aturan sebelumnya.

### 6.1 Sertifikasi Perangkat Telekomunikasi
Berdasarkan UU No. 36 Tahun 1999 tentang Telekomunikasi (jo. UU Cipta Kerja) dan PP No. 46 Tahun 2021 (Postelsiar), setiap alat/perangkat telekomunikasi yang dibuat, dirakit, atau dimasukkan untuk diperdagangkan/digunakan di Indonesia **wajib memiliki sertifikat perangkat telekomunikasi** dari DJID Komdigi (eks SDPPI Kominfo).

- Berlaku untuk perangkat radio IoT (Wi-Fi, BLE, Zigbee, LoRa, NB-IoT, LTE-M, 4G/5G, satelit), mencakup uji frekuensi radio (RF), kompatibilitas elektromagnetik (EMC), dan keselamatan listrik di balai uji terakreditasi atau melalui skema *Mutual Recognition Arrangement* (MRA).
- Peraturan menteri teknis mengacu pada Permen Kominfo No. 3 Tahun 2024 (menggantikan Permen No. 16 Tahun 2018) *[revisi lanjutan pada 2025–2026: perlu verifikasi]*.
- Memakai modul radio bersertifikat (seperti ESP32) di dalam produk jadi komersial tidak otomatis membebaskan produk akhir dari sertifikasi. Riset/pendidikan non-komersial dalam jumlah sangat terbatas memiliki skema pengecualian *[batas unit dan syarat prosedur terbaru: perlu verifikasi]*.

### 6.2 Tingkat Komponen Dalam Negeri (TKDN)
Kebijakan Peningkatan Penggunaan Produk Dalam Negeri (P3DN) di bawah Kementerian Perindustrian (UU No. 3 Tahun 2014 dan PP No. 29 Tahun 2018) mengatur kewajiban TKDN, terutama pada perangkat berbasis seluler dan pengadaan pemerintah/BUMN.

- Perangkat seluler 4G LTE/5G kategori HKT umumnya dikenai ambang batas minimal 35% *[ketentuan ambang khusus atau pengecualian untuk modul/terminal IoT M2M seperti NB-IoT/LTE-M pada 2025–2026: perlu verifikasi]*.
- Penghitungan TKDN dapat meliputi manufaktur (*hardware*), pengembangan (*software*/*firmware*), atau skema inovasi sesuai aturan Kemenperin *[bobot komponen terbaru: perlu verifikasi]*. Kepatuhan TKDN krusial untuk masuk e-Katalog dan proyek *smart city*/BUMN.

### 6.3 Frekuensi Radio dan LoRa AS923-2
Perangkat IoT non-seluler (*Short Range Devices* / SRD dan LPWAN non-seluler) bekerja dengan skema **Izin Kelas** (*class license*)—tidak perlu izin stasiun radio individual asalkan bersertifikat dan patuh batas teknis.

- **LoRaWAN Indonesia (AS923-2)**: Dialokasikan pada pita **920–923 MHz** sesuai profil **AS923-2** LoRa Alliance (bukan EU868 863–870 MHz atau US915 902–928 MHz). Modul yang disetel ke 868 MHz atau 915 MHz tidak sesuai alokasi di Indonesia. Khususnya 915 MHz berada di dalam pita seluler 900 MHz, sehingga berpotensi mengganggu jaringan operator. Banyak modul SX1276/SX1262 bisa disetel ke 920–923 MHz; periksa varian modul (mis. "868/915" vs "433") sebelum membeli.
- **Dasar hukum Izin Kelas saat ini**: Permenkominfo No. 2 Tahun 2023 tentang Penggunaan Spektrum Frekuensi Radio Berdasarkan Izin Kelas, sebagaimana diubah Permenkomdigi No. 2 Tahun 2025 (lihat JDIH Komdigi; rincian pita teknis di bab 03). Lampirannya memuat pita frekuensi dan batas daya; kutip angka langsung dari lampiran resmi.
- **Batas Daya Pancar**: Sebelumnya diatur dalam Perdirjen SDPPI No. 3 Tahun 2019 (LPWAN non-seluler) dan aturan standar teknis SRD *[aturan pengganti terbaru serta batas EIRP/ERP persis untuk gateway vs end-device pada 2025–2026: perlu verifikasi]*. Secara tipikal, batas daya *end-device* pada pita 920–923 MHz berkisar hingga 20 mW (+13 dBm) sesuai kategori kelas *[perlu verifikasi]*.
- **Pita ISM 2,4 GHz (2400–2483,5 MHz)**: Digunakan Wi-Fi, BLE, Zigbee, dan Thread dengan skema Izin Kelas dan batas EIRP sesuai standar RLAN/SRD.

### 6.4 Perlindungan Data Pribadi (UU PDP No. 27 Tahun 2022)
UU PDP disahkan 17 Oktober 2022 dengan masa transisi dua tahun hingga **17 Oktober 2024**, sehingga per akhir 2026 berlaku penuh secara hukum *[status operasional Lembaga Pengawas PDP dan Peraturan Pemerintah pelaksana per akhir 2026: perlu verifikasi]*.

Sistem IoT wajib mematuhi UU PDP bila memproses **data pribadi umum** (nama, lokasi individu) maupun **data pribadi spesifik** (biometrik sidik jari/wajah pada kunci pintar, data kesehatan dari *wearable*, data anak). Kewajiban utama Pengendali Data Pribadi meliputi:
- Dasar pemrosesan sah (seperti persetujuan eksplisit) dan pemenuhan hak subjek data (akses, koreksi, penghapusan).
- Pengamanan teknis/operasional data serta **notifikasi kegagalan perlindungan data** maksimal **3 x 24 jam** ke subjek data dan lembaga pengawas.
- **Sanksi**: Denda administratif hingga **2% dari pendapatan tahunan** serta sanksi pidana untuk pengumpulan atau pengungkapan data pribadi secara melawan hukum.

Untuk sistem IIoT pada sektor strategis (energi, kesehatan, transportasi), perhatikan pula pedoman keamanan siber dan pelaporan insiden dari **Badan Siber dan Sandi Negara (BSSN)** *[kewajiban teknis terbaru sektor Infrastruktur Informasi Vital: perlu verifikasi]*.

### Ringkasan Regulasi IoT di Indonesia

| Aspek | Instansi & Payung Hukum | Dampak ke Proyek IoT | Catatan Verifikasi |
|---|---|---|---|
| **Sertifikasi Perangkat** | DJID Komdigi (eks SDPPI Kominfo); UU Telekomunikasi jo. UU Cipta Kerja, PP 46/2021 | Wajib sertifikat RF/EMC/keselamatan sebelum produk radio dipasarkan | Revisi Permen pasca-2024 & pengecualian riset *[perlu verifikasi]* |
| **TKDN** | Kemenperin (P3DN); UU 3/2014, PP 29/2018 | Konten lokal untuk perangkat seluler & pengadaan pemerintah/BUMN | Ambang khusus perangkat M2M/NB-IoT *[perlu verifikasi]* |
| **Frekuensi & LoRa** | DJID Komdigi; aturan teknis SRD & LPWAN | Wajib **920–923 MHz (AS923-2)** dan patuh batas daya Izin Kelas | Batas EIRP persis & aturan pengganti terbaru *[perlu verifikasi]* |
| **Data Pribadi** | Pemerintah RI / Lembaga PDP; **UU No. 27 Tahun 2022** | Persetujuan, enkripsi, notifikasi insiden ≤ 3x24 jam, denda maks. 2% | Status Lembaga PDP & PP pelaksana per akhir 2026 *[perlu verifikasi]* |

---

## 7. Kaitan dengan Praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Proyek awal SMK sering memakai MQTT polos (port 1883) tanpa sandi, menanam kredensial Wi-Fi di kode utama, dan membiarkan Node-RED tanpa autentikasi. Berikut penyesuaian keamanan yang dapat langsung diterapkan di bengkel/lab:

| Fitur Keamanan | ESP8266 (Tipikal) | ESP32 / S3 / C3 (Tipikal) | Catatan Praktik SMK |
|---|---|---|---|
| **RAM untuk TLS** | Terbatas (~80 KB DRAM) | Memadai (~400–520 KB SRAM) | ESP32 jauh lebih stabil untuk MQTTS/TLS |
| **Akselerator Kriptografi HW** | Tidak lengkap | Ada (AES, SHA, RSA/ECC) | *Handshake* TLS jauh lebih cepat pada ESP32 |
| ***Secure Boot* & *Flash Encryption*** | Tidak tersedia bawaan | Tersedia (*Secure Boot v2*, AES/AES-XTS) | **Peringatan**: mode *Release* mengunci eFuse permanen; pakai mode *Development* saat latihan lab |

**Empat langkah *hardening* wajib praktikum:**
1. **Pisahkan Rahasia dari Kode**: Simpan SSID Wi-Fi, sandi broker, dan token di berkas terpisah (`secrets.h`) yang dimasukkan ke `.gitignore` agar tidak bocor saat diunggah ke GitHub, atau gunakan *Wi-Fi provisioning* + NVS.
2. **Beralih ke MQTTS (Port 8883) & ACL Broker**: Pada **Mosquitto**, setel `allow_anonymous false`, buat akun via `mosquitto_passwd`, dan terapkan *Access Control List* (ACL) agar tiap perangkat hanya bisa menulis ke topiknya sendiri (misalnya `smk/lab1/esp32_01/#`). Pada `WiFiClientSecure` ESP32, muat sertifikat *Root CA* dan hindari `setInsecure()` selain pada uji coba awal. Untuk tingkat lanjut/LKS, terapkan **mTLS**.
3. **Kunci Node-RED**: Aktifkan `adminAuth` di `settings.js`, gunakan HTTPS, hindari membuka port `1880` langsung ke internet publik (pakai *reverse proxy* TLS atau VPN), dan simpan token memakai fitur kredensial Node-RED atau *environment variables*.
4. **Tertib Regulasi Sejak Tugas Akhir**: Bila memakai modul **LoRa**, pilih frekuensi **920–923 MHz (AS923-2)**; bila membuat proyek kamera, sidik jari, atau pelacak GPS, gunakan data uji fiktif saat demonstrasi dan hapus data uji seusai penilaian sesuai prinsip UU PDP.

---

## Rangkuman Poin

- Permukaan serangan IoT meliputi perangkat fisik, jaringan nirkabel, dan *cloud*; ancaman terbesar tetap berasal dari kredensial bawaan, layanan terbuka, dan ketiadaan *update* aman (OWASP IoT Top 10).
- Terapkan *defense-in-depth*: *Secure Boot* dan *Flash Encryption* di perangkat, TLS/mTLS serta segmentasi VLAN di jaringan, dan identitas unik (PKI/*Secure Element*) plus *Signed OTA* ber-*anti-rollback* di platform.
- Rujuk standar sesuai domain: **ETSI EN 303 645** (IoT konsumen), **IEC 62443** (IIoT/OT), **NIST IR 8259/8259A** (kapabilitas produsen), dan **ISO/IEC 30141** (arsitektur referensi).
- Bangun privasi sejak awal (*Privacy by Design*) lewat minimalisasi data, pemrosesan *edge*, retensi terbatas, dan *factory reset* bersih.
- Patuhi empat pilar regulasi Indonesia: sertifikasi perangkat (DJID Komdigi / eks SDPPI), TKDN (Kemenperin), frekuensi Izin Kelas termasuk **LoRa AS923-2 (920–923 MHz)**, dan **UU PDP No. 27 Tahun 2022**.
- Di praktik SMK, langkah paling berdampak adalah memisahkan berkas rahasia, bermigrasi ke MQTTS (8883) + validasi CA + ACL Mosquitto, dan mengaktifkan `adminAuth` serta HTTPS pada Node-RED.

---

## Sumber Rujukan

1. **OWASP Foundation** — *OWASP IoT Top 10 (2018)* & *OWASP IoT Security Verification Standard (ISVS)*.
2. **ETSI** — *ETSI EN 303 645: Cyber Security for Consumer Internet of Things: Baseline Requirements*.
3. **IEC / ISA** — *IEC 62443 Series: Security for Industrial Automation and Control Systems (IACS)*.
4. **NIST** — *NIST IR 8259* & *NIST IR 8259A (IoT Device Cybersecurity Capability Core Baseline)*.
5. **ISO / IEC** — *ISO/IEC 30141: Internet of Things (IoT) — Reference Architecture*.
6. **Espressif Systems** — *ESP-IDF Programming Guide: Security Guides (Secure Boot v2, Flash Encryption, ESP-TLS)*.
7. **LoRa Alliance** — *RP2 LoRaWAN Regional Parameters (AS923-2)*.
8. **Republik Indonesia** — *UU No. 27 Tahun 2022 tentang Pelindungan Data Pribadi (UU PDP)*.
9. **Republik Indonesia** — *UU No. 36 Tahun 1999 tentang Telekomunikasi* (jo. *UU Cipta Kerja*) dan *PP No. 46 Tahun 2021 tentang Postelsiar*.
10. **Kementerian Komunikasi dan Digital (Komdigi) / DJID** (eks Kominfo / Ditjen SDPPI) — Peraturan sertifikasi alat/perangkat telekomunikasi serta standar teknis SRD dan LPWAN non-seluler.
11. **Kementerian Perindustrian RI** — *UU No. 3 Tahun 2014*, *PP No. 29 Tahun 2018*, dan peraturan teknis TKDN/P3DN.
12. **Eclipse Mosquitto & OpenJS Foundation** — Dokumentasi resmi keamanan *Eclipse Mosquitto* dan *Securing Node-RED*.
