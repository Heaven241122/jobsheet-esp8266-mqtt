# 01 · Konsep, Sejarah, dan Arsitektur IoT

## Ringkasan

*Internet of Things* (IoT) menghubungkan benda fisik atau entitas virtual dengan sistem informasi agar keadaan dunia nyata dapat diidentifikasi, diukur, dikirim, diolah, dan ditindaklanjuti. Perkembangannya berakar pada telemetri, komunikasi mesin, RFID, internet, serta komputasi yang semakin murah dan hemat daya. Arsitektur tiga, empat, dan lima lapis membantu menjelaskan pembagian fungsi sistem, sedangkan *edge*, *fog*, dan *cloud computing* menjelaskan tempat pemrosesan data. Pemahaman konsep ini menjadi dasar untuk merancang proyek SMK yang aman, terukur, dan tetap berfungsi ketika koneksi internet terputus.

## 1. Definisi dan ruang lingkup IoT

Rekomendasi ITU-T Y.4000/Y.2060 mendefinisikan IoT sebagai infrastruktur global bagi masyarakat informasi yang memungkinkan layanan lanjutan melalui interkoneksi benda fisik dan virtual, berdasarkan teknologi informasi serta komunikasi yang interoperabel dan terus berkembang. Kata kuncinya bukan hanya “terhubung”, melainkan adanya benda atau entitas yang dapat dikenali, dipertukarkan datanya, dan digunakan untuk memberikan layanan.

Dalam praktik, suatu sistem IoT umumnya memiliki enam unsur berikut.

1. **Identitas**, misalnya nomor seri perangkat, alamat perangkat, atau identitas logis untuk setiap sensor.
2. **Penginderaan**, yaitu pengukuran suhu, kelembapan, arus, posisi, getaran, cahaya, atau besaran lain.
3. **Konektivitas**, baik melalui kabel maupun nirkabel, untuk memindahkan data antarperangkat dan sistem.
4. **Pemrosesan**, mulai dari penyaringan sederhana di mikrokontroler sampai analitik di server.
5. **Penyajian dan pengambilan keputusan**, misalnya dasbor, alarm, laporan, otomatisasi, atau rekomendasi perawatan.
6. **Aksi**, seperti menyalakan pompa melalui aktuator, mengubah jadwal, atau meminta petugas memeriksa peralatan.

Aliran informasi tersebut dapat digambarkan sebagai berikut.

```mermaid
flowchart LR
    A[Dunia fisik] --> B[Sensor dan identitas]
    B --> C[Perangkat atau pengendali]
    C --> D[Jaringan]
    D --> E[Pemrosesan dan penyimpanan]
    E --> F[Aplikasi dan pengguna]
    F --> G[Keputusan atau perintah]
    G --> H[Aktuator]
    H --> A
```

Istilah benda dalam IoT juga dapat mencakup entitas virtual, misalnya layanan atau representasi digital suatu aset. Namun, proyek SMK biasanya berpusat pada benda fisik. Sistem dapat memakai internet publik, jaringan lokal, atau kombinasi keduanya; yang menentukan rancangannya adalah kebutuhan layanan, interoperabilitas, keamanan, dan tata kelola data.

## 2. Sejarah dan perkembangan IoT

IoT tidak lahir dari satu penemuan. Telemetri, kendali jarak jauh, jaringan komputer, sistem tertanam, dan otomasi industri telah menyediakan fondasinya selama beberapa dekade. Contoh awal yang sering didokumentasikan adalah mesin minuman Carnegie Mellon University sekitar 1982: status persediaan dan kedinginan minuman dapat diperiksa melalui jaringan komputer. Pada 1991, Mark Weiser mempopulerkan visi *ubiquitous computing*, yaitu komputasi yang menyatu dengan lingkungan dan aktivitas sehari-hari.

Istilah “Internet of Things” diperkenalkan Kevin Ashton pada 1999 dalam konteks penggunaan *radio-frequency identification* (RFID) untuk menghubungkan informasi benda fisik dengan sistem rantai pasok. Setelah itu, sensor nirkabel, identifikasi otomatis, IPv6, telepon pintar, komputasi awan, dan perangkat elektronik berbiaya rendah memperluas penerapan gagasan tersebut.

| Periode | Perkembangan penting | Dampak terhadap IoT |
|---|---|---|
| Sebelum 1980-an | Telemetri, komunikasi data mesin, kendali dan pengawasan jarak jauh | Fondasi pengambilan data dan kendali peralatan |
| Sekitar 1982 | Mesin minuman terhubung di Carnegie Mellon University | Contoh awal benda sehari-hari yang statusnya dapat diakses melalui jaringan |
| 1990-an | Komputasi di mana-mana, RFID, jaringan sensor, pertumbuhan internet | Benda memperoleh identitas dan kemampuan pelaporan yang lebih luas |
| 1999 | Kevin Ashton memperkenalkan istilah IoT | Gagasan benda terhubung memperoleh nama dan fokus rantai pasok |
| 2000-an | IPv6, sensor mini, komunikasi nirkabel, layanan web | Lebih banyak perangkat dapat dialamati dan diintegrasikan |
| 2010-an | Papan pengembangan murah, komputasi awan, MQTT, jaringan berdaya rendah | Prototipe dan penerapan berskala besar menjadi lebih mudah |
| 2020-an | Pemrosesan edge, kecerdasan buatan, kembaran digital, integrasi teknologi operasi dan informasi | Keputusan semakin dekat ke sumber data dan model aset semakin kaya |

Standarisasi turut mematangkan ekosistem. ITU-T Y.2060 memberikan gambaran umum dan model acuan IoT pada 2012. MQTT 3.1.1 menjadi standar OASIS pada 2014, sedangkan ISO/IEC 30141:2018 menyediakan arsitektur acuan dengan kosakata dan rancangan yang dapat digunakan kembali. Perkembangan ini menunjukkan pergeseran dari eksperimen perangkat individual menuju sistem yang perlu dikelola sepanjang umur pakainya.

## 3. Karakteristik utama sistem IoT

### 3.1 Heterogen dan berskala luas

Perangkat IoT dapat berupa sensor pasif, mikrokontroler kecil, gerbang industri, kendaraan, atau server. Perangkat tersebut berbeda dalam daya komputasi, media komunikasi, protokol, satuan data, dan kemampuan keamanan. Karena itu, arsitektur perlu menetapkan format pesan, penamaan perangkat, zona waktu, satuan, dan cara menangani perangkat lama agar integrasi tidak bergantung pada satu produk.

### 3.2 Sumber daya sering terbatas

RFC 7228 menggunakan istilah *constrained node* untuk perangkat dengan keterbatasan daya, memori, atau pemrosesan. Keterbatasan ini memengaruhi ukuran pesan, frekuensi pengiriman, pilihan algoritma, dan strategi tidur. Perangkat berbaterai dapat mengirim data setiap beberapa menit sebagai interval tipikal, sedangkan pengendali motor mungkin harus merespons jauh lebih cepat; kebutuhan aplikasi menentukan pilihan tersebut.

### 3.3 Koneksi dapat berubah atau terputus

Jaringan nirkabel mengalami gangguan, perangkat bergerak, dan sumber daya dapat habis. Sistem yang baik menggunakan penyangga data lokal, pengiriman ulang secara terkendali, penanda waktu, serta perilaku aman saat luring. Perancang juga perlu membedakan data yang boleh hilang dari data yang wajib tersimpan.

### 3.4 Data berkaitan dengan waktu dan konteks

Nilai suhu tanpa identitas sensor, satuan, lokasi, atau waktu pengukuran sulit ditafsirkan. Metadata dan kualitas data sama pentingnya dengan nilai pengukuran. Sistem perlu menangani data duplikat, data terlambat, sensor miring, dan penyimpangan akibat kesalahan kalibrasi.

### 3.5 Keamanan dan privasi melekat di semua lapis

Perangkat dapat berada di tempat yang mudah dijangkau orang, berumur panjang, dan memengaruhi keselamatan. Karena itu, identitas perangkat, autentikasi, enkripsi, pembaruan perangkat lunak, hak akses, pencatatan, dan penghapusan data harus direncanakan sejak awal. Data lokasi, kesehatan, atau kebiasaan penghuni juga memerlukan pembatasan pengumpulan dan penggunaan.

### 3.6 Siklus hidup panjang

Penerapan IoT mencakup pemasangan, pendaftaran, konfigurasi, operasi, kalibrasi, pembaruan, perbaikan, dan penonaktifan. Biaya pemeliharaan serta penggantian baterai sering lebih menentukan keberhasilan daripada biaya prototipe awal.

## 4. Model arsitektur tiga, empat, dan lima lapis

Model berlapis adalah cara menyederhanakan fungsi, bukan kewajiban membuat server terpisah untuk setiap lapisan. Nama dan jumlah lapisan dapat berbeda antarreferensi. Model berikut dipilih agar mudah dipetakan ke proyek praktik; ISO/IEC 30141 dapat digunakan ketika diperlukan arsitektur acuan yang lebih lengkap.

### 4.1 Arsitektur tiga lapis

- **Lapisan persepsi** berinteraksi dengan dunia fisik melalui sensor, aktuator, RFID, dan pengendali.
- **Lapisan jaringan** meneruskan data melalui Wi-Fi, Ethernet, seluler, LoRaWAN, atau teknologi lain serta menyediakan fungsi gerbang.
- **Lapisan aplikasi** menyimpan dan mengolah data, menampilkan dasbor, mengirim alarm, serta menyediakan layanan kepada pengguna.

Model ini cocok untuk pengenalan karena langsung memperlihatkan perjalanan dari pengukuran ke layanan.

### 4.2 Arsitektur empat lapis

Model empat lapis memisahkan **pemrosesan dan middleware** dari aplikasi. Lapisan ini menangani penerimaan pesan, validasi, normalisasi satuan, penyimpanan, manajemen perangkat, serta integrasi antarprotokol. Pemisahan tersebut membantu ketika jumlah perangkat bertambah atau aplikasi tidak boleh bergantung langsung pada detail jaringan.

### 4.3 Arsitektur lima lapis

Model lima lapis menambahkan **lapisan bisnis** di atas aplikasi. Lapisan ini mengatur tujuan organisasi, alur kerja, kebijakan, biaya, indikator kinerja, dan keputusan berbasis layanan. Contohnya, aplikasi menampilkan konsumsi listrik, sedangkan lapisan bisnis menentukan target efisiensi dan pihak yang berwenang mengubah jadwal operasi.

| Lapisan | Tiga lapis | Empat lapis | Lima lapis | Contoh fungsi |
|---|---|---|---|---|
| Persepsi | Ada | Ada | Ada | Sensor, aktuator, RFID, ESP32 |
| Jaringan/transportasi | Ada | Ada | Ada | Wi-Fi, Ethernet, gerbang, MQTT |
| Pemrosesan/middleware | Menyatu dengan aplikasi | Ada | Ada | Validasi, basis data, aturan, manajemen perangkat |
| Aplikasi | Ada | Ada | Ada | Dasbor, alarm, laporan, kendali |
| Bisnis | Menyatu dengan aplikasi | Menyatu dengan aplikasi | Ada | Kebijakan, biaya, target layanan, alur kerja |

Keamanan, privasi, dan manajemen merupakan fungsi lintas lapisan. Dalam perangkat kecil, beberapa lapisan dapat berjalan pada satu mesin; pada pabrik, fungsi-fungsi itu dapat tersebar di pengendali, gerbang, server lokal, dan pusat data.

## 5. Edge, fog, dan cloud computing

*Edge computing* menempatkan pemrosesan dekat dengan sumber data, misalnya pada perangkat atau gerbang. *Fog computing* menurut NIST SP 500-325 merupakan model terdistribusi yang menyediakan komputasi, penyimpanan, kendali, dan jaringan di sepanjang lingkungan antara cloud dan benda. *Cloud computing* menyediakan sumber daya terpusat yang elastis untuk penyimpanan, integrasi, dan layanan berskala luas.

| Aspek | Edge | Fog | Cloud |
|---|---|---|---|
| Posisi arsitektur | Perangkat atau gerbang dekat aset | Simpul terdistribusi antara perangkat dan cloud | Pusat data atau wilayah layanan awan |
| Peran utama | Pemrosesan dan respons lokal | Agregasi serta koordinasi beberapa perangkat atau lokasi | Penyimpanan, integrasi, dan analitik skala besar |
| Sumber daya | Terbatas sampai sedang | Sedang, bergantung pada simpul | Besar dan elastis |
| Ketergantungan internet | Rendah untuk fungsi lokal | Dapat mendukung layanan area lokal | Tinggi untuk akses dari lokasi perangkat |

Ketiganya membentuk kesinambungan tempat pemrosesan, bukan pilihan yang selalu terpisah. Pembagian tugas dipengaruhi oleh kebutuhan respons, biaya komunikasi, privasi, kapasitas analitik, dan konsekuensi kegagalan.

## 6. Digital twin dalam IoT

*Digital twin* atau kembaran digital adalah representasi digital dari benda, aset, atau proses fisik yang dikaitkan dengannya melalui data selama siklus hidup. Representasi tersebut dapat mencakup keadaan terkini, konfigurasi, riwayat, aturan, dan model perilaku. ISO 23247 menyediakan kerangka kembaran digital khusus manufaktur, sedangkan konsep umumnya dapat digunakan pada berbagai bidang.

Dalam arsitektur IoT, data dari lapisan persepsi dan jaringan memperbarui model pada lapisan pemrosesan atau aplikasi. Model ini dapat mendukung pemantauan, simulasi, dan analisis dengan tetap memperhatikan identitas aset, sinkronisasi, serta kesesuaian model dengan kondisi nyata. Hubungan balik berupa perintah ke aset memerlukan otorisasi dan batas keselamatan yang jelas.

## 7. Perbandingan M2M, IoT, dan IIoT

*Machine-to-machine* (M2M) adalah komunikasi langsung antarmesin atau antara mesin dan sistem untuk menjalankan fungsi tertentu. IoT mencakup ekosistem yang lebih luas: identitas, konektivitas, data, aplikasi, interoperabilitas, dan pengelolaan banyak perangkat. *Industrial Internet of Things* (IIoT) menerapkan konsep IoT pada lingkungan industri dengan perhatian kuat pada keandalan, determinisme, keselamatan, umur aset, serta integrasi teknologi operasi dan teknologi informasi.

| Aspek | M2M | IoT | IIoT |
|---|---|---|---|
| Fokus | Pertukaran data untuk fungsi mesin tertentu | Layanan berbasis benda, data, dan aplikasi yang saling terhubung | Optimasi dan kendali aset serta proses industri |
| Ruang lingkup | Sering berupa hubungan titik ke titik atau sistem tertutup | Dapat melibatkan banyak perangkat, platform, dan layanan | Mencakup perangkat lapangan, pengendali, sistem produksi, dan analitik |
| Jaringan | Kabel, seluler, radio, atau jaringan khusus | Jaringan lokal, IP, internet, atau campuran | Jaringan industri dan IT dengan segmentasi yang ketat |
| Contoh | Modem mesin mengirim status ke server | Sensor lingkungan masuk ke dasbor dan layanan alarm | Sensor getaran mendukung perawatan prediktif mesin produksi |
| Tuntutan khas | Fungsi komunikasi yang jelas | Interoperabilitas, skala, privasi, dan manajemen perangkat | Ketersediaan, keselamatan, waktu respons, dan integrasi OT/IT |

M2M dapat menjadi mekanisme di dalam IoT, sedangkan IIoT merupakan penerapan IoT dalam konteks industri. Batasnya tidak selalu tegas karena satu instalasi dapat memuat ketiganya sekaligus.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Contoh proyek pemantauan suhu dan kendali kipas dapat memetakan seluruh konsep bab ini. ESP8266 atau ESP32 membaca sensor dan berada di lapisan persepsi. Wi-Fi serta MQTT menyediakan transportasi, broker MQTT meneruskan pesan, dan Node-RED melakukan validasi, logika, penyajian dasbor, serta integrasi basis data. Lapisan bisnis muncul ketika sekolah menetapkan jadwal operasi, target penghematan, atau prosedur tindak lanjut alarm.

```mermaid
flowchart LR
    S[Sensor suhu] --> E[ESP32]
    E -->|MQTT: smk/lab1/suhu| B[Broker MQTT]
    B --> N[Node-RED]
    N --> D[Dasbor dan penyimpanan]
    N -->|MQTT: smk/lab1/kipas/set| E
    E --> K[Driver dan kipas]
```

Payload suhu dapat dibuat sederhana, misalnya:

```json
{"device":"esp32-lab1","temperature_c":29.8,"ts":"2026-12-21T09:00:00+07:00"}
```

Interval pengiriman lima detik dapat dipakai sebagai nilai awal **tipikal** untuk latihan, lalu disesuaikan dengan kebutuhan dan kapasitas jaringan. Siswa dapat menguji apa yang terjadi ketika Wi-Fi mati, pesan terlambat, sensor menghasilkan nilai tidak masuk akal, atau dua pengguna mengirim perintah berbeda. Latihan tersebut menghubungkan model berlapis dengan reliabilitas sistem nyata.

## Rangkuman poin

- IoT menggabungkan identitas, penginderaan, konektivitas, pemrosesan, aplikasi, dan aksi.
- Sejarah IoT bertumpu pada telemetri, M2M, RFID, internet, sensor murah, dan komputasi awan.
- Keterbatasan perangkat, koneksi yang tidak selalu stabil, konteks data, keamanan, dan siklus hidup harus masuk rancangan.
- Model tiga, empat, dan lima lapis berbeda terutama pada pemisahan middleware serta fungsi bisnis.
- Edge mengutamakan keputusan dekat aset, fog mengoordinasikan simpul terdistribusi, dan cloud menyediakan skala besar.
- Kembaran digital menghubungkan model aset dengan data sepanjang siklus hidup dan memerlukan validasi.
- M2M menyediakan komunikasi mesin, IoT membangun layanan yang lebih luas, dan IIoT menambahkan tuntutan industri.
- Proyek ESP8266/ESP32, MQTT, dan Node-RED dapat digunakan untuk mempraktikkan seluruh lapisan tersebut.

## Sumber rujukan

- [ITU-T Y.4000/Y.2060 (06/2012), *Overview of the Internet of things*](https://www.itu.int/en/ITU-T/gsi/iot/pages/default.aspx).
- [ISO/IEC 30141:2018, *Internet of Things (IoT) — Reference architecture*](https://www.iso.org/standard/65695.html).
- [NIST SP 500-325, *Fog Computing Conceptual Model*](https://www.nist.gov/publications/fog-computing-conceptual-model-0).
- [ISO 23247-2:2021, *Automation systems and integration — Digital twin framework for manufacturing — Part 2: Reference architecture*](https://www.iso.org/obp/ui#iso:std:iso:23247:-2:ed-1:v1:en).
- [IETF RFC 7228, *Terminology for Constrained-Node Networks*](https://www.rfc-editor.org/rfc/rfc7228).
- [Kevin Ashton, *Biography*](https://www.kevinjashton.com/biography/), untuk asal-usul istilah IoT pada 1999.
- [IBM, *The History of the First IoT Device*](https://www.ibm.com/think/topics/iot-first-device), untuk dokumentasi mesin minuman Carnegie Mellon University.
- Mark Weiser, “The Computer for the 21st Century”, *Scientific American*, 1991.
- OASIS, *MQTT Version 3.1.1*, standar OASIS, 2014.
