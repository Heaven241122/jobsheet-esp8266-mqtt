# 05 · Platform Data dan Analitik IoT

## Ringkasan

Platform IoT menghubungkan perangkat, aplikasi, penyimpanan data, dan proses pengambilan keputusan. *Broker* MQTT meneruskan pesan, sedangkan platform yang lebih lengkap juga dapat mengelola identitas perangkat, aturan, dasbor, dan pembaruan perangkat lunak. Data deret waktu kemudian dapat disimpan, divisualisasikan, diproses sebagai aliran, atau dianalisis dengan AI sesuai kebutuhan. Sistem yang baik memisahkan fungsi-fungsi tersebut secara jelas serta menempatkan pemrosesan di tepi atau awan berdasarkan latensi, konektivitas, biaya, dan kebutuhan operasional.

## 1. Dari pesan perangkat menjadi informasi

Dalam arsitektur IoT, sensor tidak selalu terhubung langsung ke basis data atau aplikasi. Perangkat mengirim telemetri ke broker atau gerbang platform, lalu layanan lain mengolah pesan tersebut. Pola ini memisahkan produsen dan konsumen data sehingga aplikasi dapat ditambahkan tanpa mengubah program pada setiap sensor.

```mermaid
flowchart LR
    A[ESP32 dan sensor] -->|MQTT/HTTPS| B[Broker atau platform IoT]
    B --> C[Node-RED atau stream processor]
    C --> D[InfluxDB atau TimescaleDB]
    D --> E[Grafana dan aplikasi]
    C -->|Perintah melalui broker| A
    B --> F[Device management dan OTA]
    C --> G[Model analitik atau AI]
```

Telemetri adalah data pengukuran atau status yang dikirim perangkat, misalnya suhu, tegangan, dan waktu pengukuran. Perintah mengalir ke arah sebaliknya, misalnya mengubah ambang alarm. Sistem juga perlu membedakan **waktu kejadian pada perangkat** dan **waktu penerimaan di server** karena pesan dapat tertunda ketika jaringan terputus.

Setiap pesan sebaiknya memiliki identitas perangkat, satuan, stempel waktu, dan skema yang disepakati. Contoh muatan JSON berikut cukup sederhana untuk proyek pembelajaran:

```json
{
  "device_id": "esp32-01",
  "temperature_c": 29.4,
  "humidity_pct": 68.0,
  "measured_at": "2026-12-21T08:30:00+07:00"
}
```

Validasi perlu menolak nilai yang tidak masuk akal, satuan yang salah, atau struktur pesan yang tidak dikenal. Topik seperti `sekolah/lab/esp32-01/telemetry` membantu pengelompokan, tetapi nama topik tidak menggantikan validasi muatan dan pengendalian akses.

## 2. Broker MQTT: Mosquitto, EMQX, dan HiveMQ

Broker MQTT mengatur komunikasi *publish-subscribe*. Klien menerbitkan pesan ke topik, sedangkan broker meneruskannya kepada pelanggan yang sesuai. Broker dapat menyimpan pesan antrean untuk sesi persisten sesuai pengaturan MQTT, tetapi fungsi tersebut bukan pengganti arsip telemetri jangka panjang.

| Broker | Karakteristik utama | Kecocokan penggunaan | Hal yang perlu diperhatikan |
|---|---|---|---|
| Eclipse Mosquitto | Ringan, mendukung MQTT, mudah dipasang pada komputer atau server kecil | Praktikum, prototipe, gateway lokal, dan instalasi berskala kecil | Klaster dan fungsi operasi besar memerlukan rancangan atau komponen tambahan |
| EMQX | Broker terdistribusi dengan dukungan klaster, integrasi data, dan fitur yang berbeda menurut edisi | Sistem dengan banyak koneksi dan kebutuhan ketersediaan tinggi | Kapasitas tetap harus diuji; konfigurasi klaster dan integrasi menambah kompleksitas |
| HiveMQ | Broker MQTT untuk penggunaan produksi, dengan klaster, ekstensi, serta dukungan MQTT 5 | Sistem komersial yang memerlukan skalabilitas dan dukungan enterprise | Fitur dan lisensi perlu diperiksa pada edisi yang dipilih |

Pemilihan broker harus diuji terhadap beban puncak: koneksi serentak, pesan per detik, ukuran muatan, jumlah langganan, dan pola QoS. Uji juga perlu memutus salah satu node atau koneksi klien. Pada klaster, keberhasilan pengiriman setelah *failover* bergantung pada replikasi langganan dan sesi, penyeimbang beban, serta perilaku sambung-ulang klien; klaster tidak otomatis menghilangkan kehilangan pesan.

QoS 1 memberi jaminan pengiriman setidaknya sekali sehingga konsumen harus siap menerima duplikat. `PUBACK` hanya menyatakan broker telah menerima publikasi, bukan bahwa Node-RED telah menulisnya ke basis data. Karena itu, penulisan dapat memakai kunci seperti gabungan `device_id` dan stempel waktu atau nomor urut. Pesan *retained* menyimpan nilai terakhir pada suatu topik, sedangkan *Last Will and Testament* membantu melaporkan koneksi yang terputus; keduanya bukan pengganti antrean telemetri atau pemeriksaan kesehatan aplikasi.

Untuk praktikum, Mosquitto sering kali cukup. EMQX atau HiveMQ layak dipertimbangkan untuk klaster dan operasi berskala besar sesuai edisinya. Metrik operasi yang perlu diamati mencakup koneksi aktif, laju pesan masuk dan keluar, kedalaman antrean, pesan yang dibuang, serta kegagalan pengiriman.

## 3. Platform dan perangkat integrasi

Istilah *platform IoT* mencakup produk dengan cakupan yang sangat berbeda. Ada layanan awan untuk konektivitas perangkat, platform aplikasi dengan dasbor, perangkat otomasi rumah, dan perangkat integrasi visual. Karena itu, daftar fitur harus dibandingkan dengan kebutuhan sistem, bukan hanya popularitas produk.

| Produk | Peran utama | Kekuatan | Batas atau pertimbangan |
|---|---|---|---|
| AWS IoT Core | Layanan terkelola untuk konektivitas dan integrasi perangkat dengan layanan AWS | Aturan pesan, *Device Shadow*, integrasi layanan awan, serta pekerjaan pengelolaan perangkat | Perlu memahami model identitas AWS, kuota, biaya layanan, dan aliran data lintas layanan |
| Azure IoT Hub | Gerbang komunikasi dua arah antara perangkat dan solusi Azure | *Device twin*, metode langsung, pesan perangkat-ke-awan, dan integrasi ekosistem Azure | Rute pesan, identitas, kuota, serta layanan analitik lanjutan perlu dirancang terpisah |
| ThingsBoard | Platform telemetri, visualisasi, aturan, dan pengelolaan perangkat | Dasbor, *rule chain*, RPC, serta pilihan pemasangan sendiri menurut edisi | Sumber daya server dan administrasi menjadi tanggung jawab operator pada pemasangan sendiri |
| Blynk | Pembuatan aplikasi dan dasbor IoT dengan konfigurasi yang relatif cepat | Prototipe, aplikasi seluler, dan proyek pembelajaran | Ketergantungan pada model layanan, batas edisi, dan kesesuaian template perangkat perlu diperiksa |
| Home Assistant | Pusat otomasi rumah yang berorientasi pada kendali lokal | Integrasi perangkat rumah, otomasi, MQTT, dan dasbor lokal | Fokusnya otomasi rumah, bukan pengelolaan armada industri atau analitik data besar |
| Node-RED | Pemrograman visual berbasis aliran untuk integrasi | Menghubungkan MQTT, HTTP, basis data, logika, dan dasbor sederhana dengan cepat | Aliran yang besar memerlukan penataan, kontrol versi, penanganan galat, dan pembatasan akses editor |

*Device twin* atau *device shadow* menyimpan representasi status perangkat. Properti *desired* menyatakan konfigurasi yang diinginkan, sedangkan *reported* melaporkan kondisi aktual. Firmware harus membawa nomor versi atau pembaruan terakhir agar perubahan lama tidak menimpa konfigurasi baru. Status digital juga bukan bukti bahwa aktuator benar-benar bergerak; diperlukan umpan balik sensor atau status hasil eksekusi.

Aturan platform dan Node-RED dapat sama-sama mengolah pesan, tetapi batas tugasnya harus tegas. Misalnya, aturan platform meneruskan telemetri ke penyimpanan, sedangkan Node-RED menjalankan logika lokal. Dua layanan tidak sebaiknya menjadi penulis perintah untuk aktuator yang sama tanpa koordinasi. Perintah perlu memuat identitas, waktu kedaluwarsa, dan hasil eksekusi agar perintah lama tidak dijalankan setelah perangkat kembali daring.

Layanan terkelola mengurangi administrasi server, sedangkan pemasangan sendiri memberi kendali lebih besar atas lokasi data dan jaringan. Penilaian *total cost of ownership* (TCO) dan *provisioning* identitas awal dibahas pada bab 09; bab ini memetakan fungsi dan dependensi produk.

## 4. Penyimpanan data deret waktu

Basis data *time-series* dioptimalkan untuk data yang berubah menurut waktu. Catatan telemetri umumnya mengandung stempel waktu, nama pengukuran, nilai, serta metadata seperti perangkat, lokasi, atau satuan. Rancangan metadata penting karena kombinasi label yang terlalu banyak dan selalu berubah dapat menimbulkan *high cardinality*, yang membebani indeks dan kueri.

### InfluxDB

InfluxDB menyimpan dan meminta data deret waktu serta menyediakan mekanisme retensi dan agregasi sesuai versi atau edisinya. Bahasa kueri dan model penyimpanannya dapat berbeda antarversi, sehingga contoh kueri harus disesuaikan dengan produk yang benar-benar dipasang. InfluxDB cocok ketika telemetri, pemantauan, dan agregasi berbasis waktu menjadi beban utama.

### TimescaleDB

TimescaleDB merupakan ekstensi PostgreSQL untuk beban deret waktu. *Hypertable* mempartisi data berdasarkan waktu sambil tetap menghadirkan antarmuka SQL. Hubungan dengan tabel PostgreSQL lain memudahkan penggabungan telemetri dengan data perangkat, pengguna, atau lokasi. Fitur seperti agregat kontinu, kompresi, dan kebijakan retensi perlu diperiksa berdasarkan versi yang digunakan.

| Kebutuhan | InfluxDB | TimescaleDB |
|---|---|---|
| Fokus utama | Telemetri dan pemantauan deret waktu | Deret waktu dalam ekosistem PostgreSQL |
| Model kueri | Bergantung versi/edisi; periksa dukungan SQL, InfluxQL, atau Flux | SQL PostgreSQL |
| Relasi dengan data operasional | Dapat memerlukan kueri atau integrasi tambahan | Alami melalui tabel dan relasi PostgreSQL |
| Pertimbangan utama | Kesesuaian versi, kardinalitas, retensi | Administrasi PostgreSQL, partisi, indeks, dan retensi |

Strategi penyimpanan dapat dibagi menjadi data panas untuk kueri terbaru, data hangat berupa agregat per menit atau jam, dan arsip dingin untuk kebutuhan jangka panjang. Contohnya, tabel `environment` dapat memakai `device_id` dan `room` sebagai metadata dengan kardinalitas terkendali, serta kolom waktu, suhu, dan kelembapan. `request_id` atau nilai acak per pesan tidak cocok dijadikan label indeks karena terus menghasilkan kombinasi baru.

Penurunan resolusi satu menit merupakan contoh tipikal untuk pemantauan lingkungan. Simpan rata-rata bersama minimum, maksimum, dan jumlah sampel agar lonjakan serta kualitas agregat tetap terlihat. Pada TimescaleDB, agregat kontinu dapat menyegarkan ringkasan ketika data terlambat tiba; pada InfluxDB, tugas agregasi dan kebijakan retensi disusun sesuai versi. Kueri dasbor sebaiknya membaca agregat untuk rentang panjang, bukan memindai seluruh sampel mentah. Retensi mengikuti tujuan penggunaan dan kewajiban penyimpanan.

## 5. Visualisasi dengan Grafana

Grafana membaca berbagai sumber data dan menyajikannya sebagai panel, grafik, tabel, serta alarm menurut fitur dan konfigurasi yang tersedia. Grafana bukan basis data utama: jika InfluxDB atau TimescaleDB berhenti, dasbor tidak memiliki telemetri baru untuk ditampilkan.

Dasbor operasional sebaiknya menjawab pertanyaan tertentu. Untuk ruang server, misalnya, tampilan dapat memuat suhu terkini, tren satu jam, status koneksi perangkat, dan waktu data terakhir diterima. Pilih satuan yang konsisten dan rentang waktu yang sesuai; grafik yang terlalu rapat dapat menyembunyikan perubahan, sedangkan grafik terlalu panjang dapat menutupi gangguan singkat.

Alarm memerlukan ambang, durasi, dan penanganan kondisi tanpa data. Suhu yang melampaui ambang selama beberapa sampel biasanya lebih berguna daripada alarm pada setiap lonjakan tunggal. Kondisi perangkat luring perlu dideteksi melalui waktu data terakhir atau status koneksi, bukan dianggap sebagai suhu nol.

## 6. Pemrosesan aliran dan analitik

*Stream processing* mengolah peristiwa ketika tiba atau dalam jendela waktu kecil. Node-RED memadai untuk penyaringan dan integrasi sederhana, sedangkan Kafka Streams, Apache Flink, atau Spark Structured Streaming dapat dipertimbangkan untuk aliran terdistribusi dengan kebutuhan state, toleransi kegagalan, dan skala yang lebih besar.

Konsep penting dalam pemrosesan aliran meliputi:

- **Transformasi**, misalnya mengubah nilai mentah sensor menjadi satuan fisik.
- **Filter**, untuk membuang pembacaan tidak valid sebelum disimpan.
- **Jendela waktu**, seperti rata-rata setiap menit; interval satu menit merupakan contoh tipikal untuk pemantauan lingkungan, bukan aturan umum.
- **Penggabungan**, misalnya memadukan telemetri dengan batas ambang milik perangkat.
- **Penanganan keterlambatan**, karena pesan lama dapat tiba setelah jendela ditutup.
- **Idempotensi**, agar pesan yang diproses ulang tidak menggandakan efek atau hasil perhitungan.

Analitik dapat berlangsung dalam beberapa tingkat. Analitik deskriptif menjelaskan apa yang terjadi, diagnostik mencari penyebab, prediktif memperkirakan kejadian berikutnya, dan preskriptif menyarankan tindakan. Pada proyek SMK, rata-rata bergerak, deteksi ambang, dan perbandingan antarhari sudah merupakan analitik yang berguna tanpa harus langsung memakai AI.

## 7. Edge computing: runtime dan implementasi

*Edge computing* menjalankan perangkat lunak dekat dengan perangkat, misalnya pada gateway atau Raspberry Pi. Sasaran implementasinya adalah menjaga fungsi lokal tetap berjalan ketika awan tidak dapat dihubungi, sementara deployment dan pemantauan tetap dapat dikendalikan secara terpusat.

| Runtime | Model implementasi | Cocok untuk | Pertimbangan teknis |
|---|---|---|---|
| Node-RED sebagai layanan atau kontainer | Aliran visual, node MQTT, fungsi, dan integrasi basis data | Gateway laboratorium dan otomasi lokal | Atur dependensi node, kontrol versi flow, restart otomatis, dan batas memori |
| AWS IoT Greengrass | Komponen yang diterapkan dan dikelola pada perangkat edge | Sistem yang memakai integrasi AWS serta pemrosesan lokal | Perlu merancang dependensi komponen, izin, deployment, dan perilaku saat luring |
| Azure IoT Edge | Modul kontainer dengan runtime dan rute pesan lokal | Solusi modular yang terintegrasi dengan Azure | Perlu mengelola citra kontainer, modul, ruang disk, dan pembaruan runtime |

Gateway minimal menjalankan broker lokal, runtime aturan, penulis basis data, dan agen pemantauan. Layanan perlu dimulai setelah boot, dipulihkan oleh *service manager* ketika berhenti, serta dibatasi penggunaan CPU, memori, dan diska. Log harus dirotasi agar tidak memenuhi penyimpanan. Endpoint kesehatan dapat memeriksa lebih dari proses hidup: broker menerima publikasi, antrean bergerak, dan waktu data terakhir masih masuk akal.

Kontainer memudahkan dependensi dan pembaruan modul, sedangkan proses biasa lebih sederhana untuk gateway kecil. Pada kedua model, uji pemutusan internet dan listrik diperlukan untuk membuktikan bahwa aturan lokal tetap berjalan dan berkas tidak rusak. Penyimpanan sementara atau *store-and-forward* hanya disebut di sini sebagai salah satu dependensi; rancangan antrean, kapasitas, dan urutan pengirimannya dibahas pada bab 09.

## 8. AI dan implementasi TinyML

AI pada IoT dapat digunakan untuk deteksi anomali, klasifikasi getaran, pengenalan suara, dan prakiraan. *TinyML* menjalankan inferensi model pada mikrokontroler atau perangkat kecil. Pelatihan biasanya dilakukan di komputer, lalu model dikonversi dan diterapkan melalui runtime seperti TensorFlow Lite for Microcontrollers atau ESP-DL, sesuai dukungan perangkat keras dan operator model.

Implementasi TinyML harus menyamakan pipeline data latih dan firmware:

1. Sensor dibaca dengan frekuensi dan jendela sampel yang tetap; frekuensi dipilih berdasarkan karakter sinyal, bukan kapasitas maksimum sensor.
2. Penyaringan, ekstraksi fitur, dan normalisasi memakai rumus serta konstanta yang sama seperti saat pelatihan.
3. Model dikonversi, misalnya dengan kuantisasi INT8 yang merupakan pilihan tipikal untuk mengurangi ukuran dan mempercepat inferensi, lalu dievaluasi ulang karena akurasinya dapat berubah.
4. Runtime menyediakan memori tensor dan buffer masukan. Kebutuhan flash, RAM puncak, serta latensi diukur pada perangkat target, bukan diperkirakan dari ukuran berkas model saja.
5. Hasil inferensi dapat dihaluskan dengan ambang atau beberapa keputusan berturut-turut agar satu keluaran tidak langsung memicu aktuator.

Pembacaan sensor dan inferensi sebaiknya tidak saling memblokir. Buffer melingkar dapat menampung sampel sementara model memproses jendela sebelumnya. Jika durasi inferensi melebihi periode jendela, sampel akan tertinggal sehingga model, frekuensi sampel, atau perangkat keras harus disesuaikan.

Evaluasi mencakup *false alarm*, kejadian terlewat, latensi, memori, dan konsumsi daya. Data uji dipisahkan berdasarkan waktu atau perangkat untuk mengurangi kebocoran data. Setelah deployment, catat versi model dan firmware, pantau perubahan pola sensor, serta sediakan aturan ambang sederhana sebagai pembanding. TinyML dipilih ketika pola sulit dinyatakan sebagai aturan dan manfaatnya terbukti pada data nyata.

## 9. OTA: partisi A/B dan rollout

*Over-the-air* (OTA) memperbarui firmware atau perangkat lunak melalui jaringan. Pengelolaan perangkat juga mencatat inventaris, konfigurasi, kesehatan, dan hasil pekerjaan pembaruan.

Pada ESP32 dengan ESP-IDF, skema A/B tipikal memakai partisi aplikasi `ota_0` dan `ota_1`, serta partisi `otadata` untuk menyimpan pilihan boot. Ukuran setiap slot harus menampung citra terbesar yang akan didukung, sementara ruang untuk sistem berkas dan data aplikasi tetap diperhitungkan.

Alur pembaruan A/B adalah:

1. Perangkat menentukan slot aktif dan menulis citra baru ke slot yang tidak aktif. Slot aktif tetap dapat dijalankan selama pengunduhan.
2. Setelah penulisan selesai, bootloader diarahkan untuk mencoba slot baru, kemudian perangkat mulai ulang.
3. Firmware baru menjalankan pemeriksaan mandiri, misalnya inisialisasi sensor, koneksi broker, dan fungsi kritis aplikasi.
4. Setelah pemeriksaan lulus, firmware menandai dirinya valid. Pada ESP-IDF, fungsi `esp_ota_mark_app_valid_cancel_rollback()` dipakai setelah aplikasi yakin berjalan dengan baik.
5. Jika firmware gagal boot atau tidak menandai dirinya valid, mekanisme bootloader dapat kembali ke slot lama sesuai konfigurasi rollback ESP-IDF.

Pemeriksaan mandiri harus mempunyai batas waktu dan tidak bergantung pada layanan yang sedang sama-sama diperbarui. Skema satu partisi aplikasi tidak menyediakan fallback A/B. Verifikasi kriptografis citra, *secure boot*, dan *anti-rollback* untuk mencegah downgrade berbahaya merupakan bagian keamanan pada bab 06.

Rollout mengendalikan siapa menerima versi baru dan kapan pembaruan dihentikan. Tahapan yang dapat dipakai adalah perangkat laboratorium, kelompok kecil (*canary*), lalu gelombang berdasarkan lokasi atau model perangkat keras. Setiap pekerjaan memiliki status seperti `queued`, `downloading`, `verifying`, `succeeded`, dan `failed`. Perangkat yang sudah memakai versi tujuan harus melaporkan berhasil tanpa mengulang penulisan.

Kriteria jeda perlu ditentukan sebelum rollout, misalnya kenaikan kegagalan boot, perangkat yang tidak kembali daring, atau penurunan kualitas telemetri. Operator harus dapat menghentikan gelombang berikutnya, menargetkan ulang perangkat gagal, dan membaca alasan kegagalan. Pembaruan juga perlu menjaga kompatibilitas format konfigurasi serta skema data antara firmware lama dan baru.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Proyek terpadu dapat dimulai dengan ESP32 atau ESP8266 yang membaca sensor lingkungan dan mengirim data melalui MQTT. Interval pengiriman lima detik adalah contoh tipikal untuk praktikum, sedangkan proyek baterai perlu interval yang lebih panjang. Broker Mosquitto, Node-RED, InfluxDB, dan Grafana dapat dijalankan pada satu komputer lokal untuk mengurangi kebutuhan internet.

Tahapan praktik yang disarankan:

1. Buat topik telemetri dan status untuk setiap perangkat; gunakan identitas berbeda bila broker mendukungnya.
2. Kirim JSON berisi nilai, satuan, identitas perangkat, dan waktu pengukuran.
3. Di Node-RED, periksa struktur pesan, tolak nilai tidak valid, lalu simpan data ke InfluxDB.
4. Tampilkan nilai terkini, tren, dan usia data terakhir pada Grafana.
5. Tambahkan alarm suhu dan alarm perangkat luring sebagai dua kondisi berbeda.
6. Matikan Wi-Fi sesaat untuk mengamati pesan terlambat, data hilang, dan perilaku dasbor.
7. Terapkan OTA A/B pada ESP32: tulis slot tidak aktif, tandai firmware valid setelah pemeriksaan mandiri, lalu uji rollback dengan firmware yang sengaja dibuat gagal.
8. Simulasikan rollout pada kelompok kecil, catat status setiap pekerjaan, dan hentikan gelombang berikutnya ketika ditemukan kegagalan boot.

Sebagai latihan edge, jalankan Node-RED sebagai layanan yang hidup setelah boot dan pulih setelah proses dihentikan. Untuk TinyML, bandingkan latensi, RAM, dan akurasi model sebelum dan sesudah kuantisasi pada perangkat target.

## Rangkuman poin

- Broker MQTT meneruskan pesan; QoS 1 dapat menghasilkan duplikat dan `PUBACK` tidak membuktikan data telah tersimpan.
- AWS IoT Core, Azure IoT Hub, ThingsBoard, Blynk, Home Assistant, dan Node-RED memiliki peran serta batas integrasi yang berbeda.
- InfluxDB dan TimescaleDB menyimpan data deret waktu; kardinalitas, agregasi, dan retensi menentukan mutu kueri. Grafana memvisualisasikan sumber data tersebut.
- Pemrosesan aliran harus menangani waktu kejadian, keterlambatan, pengulangan pesan, dan kondisi tanpa data.
- Runtime edge memerlukan pengelolaan proses, sumber daya, log, dan pemeriksaan kesehatan; TinyML memerlukan pengukuran pada perangkat target.
- OTA A/B mempertahankan slot lama sampai firmware baru dinyatakan valid, sedangkan rollout bertahap membatasi dampak kegagalan.

## Sumber rujukan

- Eclipse Mosquitto, dokumentasi resmi Mosquitto.
- EMQX, dokumentasi resmi EMQX MQTT Broker.
- HiveMQ, dokumentasi resmi HiveMQ MQTT Platform dan MQTT 5.
- Amazon Web Services, *AWS IoT Core Developer Guide*, dokumentasi Device Shadow, AWS IoT Jobs, dan AWS IoT Greengrass.
- Microsoft Learn, dokumentasi Azure IoT Hub dan Azure IoT Edge.
- ThingsBoard, dokumentasi resmi ThingsBoard Rule Engine dan Device Management.
- Blynk, dokumentasi resmi Blynk IoT.
- Home Assistant, dokumentasi resmi MQTT dan Automation.
- OpenJS Foundation, dokumentasi resmi Node-RED.
- InfluxData, dokumentasi resmi InfluxDB.
- Timescale, dokumentasi resmi TimescaleDB mengenai hypertables dan continuous aggregates.
- Grafana Labs, dokumentasi resmi Grafana Dashboards dan Alerting.
- Apache Flink, Apache Kafka, dan Apache Spark, dokumentasi resmi stream processing.
- Espressif Systems, *ESP-IDF Programming Guide*, bagian OTA Updates dan ESP-DL.
- TensorFlow, dokumentasi TensorFlow Lite for Microcontrollers.
- Edge Impulse, dokumentasi TinyML dan penerapan model pada perangkat tertanam.
