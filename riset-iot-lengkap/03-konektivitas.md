# 03 · Konektivitas IoT

## Ringkasan

Konektivitas menentukan bagaimana sensor, aktuator, *gateway*, dan layanan IoT bertukar data. Tidak ada satu teknologi yang paling unggul untuk semua kebutuhan: Wi-Fi dan Ethernet menawarkan laju data tinggi, sedangkan LoRaWAN dan NB-IoT memprioritaskan jangkauan serta efisiensi energi. Pemilihan teknologi harus mempertimbangkan ukuran data, interval pengiriman, latensi, sumber daya, topologi, biaya layanan, dan cakupan di lokasi. Di Indonesia, pilihan juga dibatasi alokasi frekuensi, ketentuan teknis perangkat, serta ketersediaan jaringan operator.

## 1. Memahami kebutuhan komunikasi

Istilah *bandwidth* sering dipakai untuk kapasitas kanal, sedangkan *throughput* adalah laju data berguna yang benar-benar diterima aplikasi. Angka laju radio pada lembar data belum dikurangi alamat, pembagian kanal, pengamanan, pengulangan paket, dan tumpukan protokol. Karena itu, kamera yang mengirim video membutuhkan kelas koneksi berbeda dari sensor suhu yang mengirim 20 byte setiap lima menit.

Parameter penting lain adalah:

- **Jangkauan dan penetrasi:** dinding beton, logam, tanah, dedaunan, dan posisi antena dapat memperpendek jangkauan secara besar.
- **Latensi dan keandalan:** kendali waktu nyata membutuhkan respons yang lebih konsisten daripada pencatatan meteran harian.
- **Energi per pesan:** arus tidur saja tidak cukup; lama radio menyala, proses bergabung ke jaringan, dan pengiriman ulang ikut menentukan umur baterai.
- **Topologi:** bintang menyederhanakan pengelolaan, sedangkan *mesh* memperluas cakupan melalui simpul perantara yang biasanya memerlukan catu daya tetap.
- **Biaya total:** hitung modul, antena, gateway, langganan operator, kartu SIM, pemasangan kabel, dan pemeliharaan.
- **Kesesuaian wilayah:** modul yang dapat diatur ke suatu frekuensi belum tentu sah digunakan pada frekuensi tersebut.

*Link budget* memperkirakan margin antara daya pancar, redaman lintasan, dan sensitivitas penerima. *Received Signal Strength Indicator* (RSSI) menunjukkan kuat sinyal, sedangkan *signal-to-noise ratio* (SNR) dan keberhasilan paket membantu menilai kualitasnya.

```mermaid
flowchart LR
    S[Sensor atau aktuator] -->|BLE / Zigbee / Thread / RS-485| G[Gateway atau border router]
    S -->|Wi-Fi / Ethernet| R[Router LAN]
    S -->|LoRaWAN| N[Network server]
    S -->|NB-IoT / LTE-M / RedCap| C[Jaringan operator]
    S -->|Satelit IoT| P[Penyedia layanan satelit]
    G --> A[Aplikasi IoT]
    R --> A
    N --> A
    C --> A
    P --> A
```

## 2. Jaringan lokal dan personal nirkabel

### 2.1 Wi-Fi dan Wi-Fi 6

Wi-Fi menggunakan keluarga standar IEEE 802.11 dan langsung cocok dengan jaringan IP yang sudah tersedia. Wi-Fi 4 (802.11n) masih banyak dipakai pada modul IoT sederhana. Wi-Fi 6 (802.11ax) bekerja di 2,4 dan 5 GHz, sedangkan Wi-Fi 6E memperluasnya ke 6 GHz. Pada perangkat dan *access point* (AP) yang mendukung, *Orthogonal Frequency-Division Multiple Access* (OFDMA) membagi kanal untuk beberapa perangkat, sementara *Target Wake Time* (TWT) menjadwalkan waktu bangun agar radio dapat tidur lebih lama.

Manfaat Wi-Fi 6 baru terasa jika AP, modul, dan konfigurasinya mendukung fitur tersebut. Banyak perangkat IoT hanya mendukung 2,4 GHz sehingga tidak dapat memakai SSID khusus 5 atau 6 GHz. Pita 2,4 GHz memiliki jangkauan dan penetrasi yang umumnya lebih baik daripada pita lebih tinggi, tetapi padat dan hanya menyediakan sedikit kanal lebar yang tidak saling tumpang tindih. Pisahkan jaringan IoT bila diperlukan, gunakan autentikasi WPA2/WPA3 yang didukung, dan uji proses sambung ulang ketika AP atau internet mati.

### 2.2 Wi-Fi HaLow

Wi-Fi HaLow berbasis IEEE 802.11ah dan bekerja di bawah 1 GHz. Kanal yang lebih sempit serta propagasi frekuensi rendah memberi jangkauan sekitar 1 km pada kondisi lapangan yang baik, lebih jauh daripada Wi-Fi 2,4 GHz biasa, dengan laju data yang lebih rendah. Teknologi ini menargetkan sensor, kamera hemat data, gedung, dan pertanian yang membutuhkan koneksi IP tetapi tidak terjangkau Wi-Fi konvensional.

Frekuensi HaLow berbeda menurut wilayah dan ekosistemnya belum seumum Wi-Fi 2,4 GHz. Di Indonesia, profil wilayah dan kanal HaLow yang dapat digunakan perlu verifikasi; modul dan AP harus memakai profil yang sama.

### 2.3 Bluetooth Low Energy

*Bluetooth Low Energy* (BLE) menggunakan 2,4 GHz dan dirancang untuk pertukaran data singkat dengan perangkat berbaterai. Mode radio LE 1M dan LE 2M menyediakan 1 dan 2 Mb/s, sedangkan LE Coded menyediakan 500 atau 125 kb/s dengan pengkodean untuk meningkatkan ketangguhan dan jangkauan. Throughput aplikasinya lebih kecil karena ada interval koneksi dan tambahan protokol.

BLE sesuai untuk sensor yang dibaca telepon, *beacon*, serta konfigurasi awal Wi-Fi. *Bluetooth Mesh* dapat meneruskan pesan antarsimpul, tetapi berbeda dari koneksi BLE biasa dan tidak otomatis didukung semua modul.

### 2.4 Zigbee, Thread, dan Z-Wave

Zigbee dan Thread sama-sama memakai radio IEEE 802.15.4, umumnya 2,4 GHz dengan laju radio 250 kb/s. Namun, keduanya memiliki tumpukan jaringan dan model aplikasi berbeda sehingga tidak langsung saling berkomunikasi.

- **Zigbee** membentuk mesh dengan koordinator, *router*, dan perangkat akhir. Lampu atau stopkontak berlistrik dapat menjadi router, sedangkan sensor baterai biasanya tidur. Zigbee banyak digunakan untuk otomatisasi rumah dan gedung, dengan gateway menghubungkannya ke LAN atau MQTT.
- **Thread** membangun mesh IPv6 dengan kompresi 6LoWPAN. *Border router* menghubungkan Thread ke Wi-Fi/Ethernet; perangkat akhir mengantuk tetap dapat dijangkau melalui induknya. Thread menjadi salah satu media di bawah Matter, selain Wi-Fi dan Ethernet.
- **Z-Wave** memakai frekuensi sub-1 GHz yang bergantung wilayah dan laju radio hingga 100 kb/s. Frekuensi lebih rendah membantu penetrasi dan mengurangi tumpang tindih dengan Wi-Fi 2,4 GHz. Varian Z-Wave Long Range menggunakan topologi bintang dan berbeda dari mesh Z-Wave biasa. Pilih varian frekuensi untuk wilayah Indonesia dan pastikan hub serta perangkat memakai profil wilayah yang sama.

Pada mesh, menambah simpul baterai tidak selalu menambah cakupan karena simpul tersebut tidak merutkan pesan. Penempatan simpul berlistrik sebagai router dan pemilihan kanal yang tidak bertabrakan dengan Wi-Fi lebih menentukan mutu jaringan.

## 3. LPWAN: data kecil untuk area luas

*Low Power Wide Area Network* (LPWAN) mengorbankan laju data dan latensi untuk memperoleh jangkauan luas dengan konsumsi energi rendah. Teknologi ini cocok untuk meteran, level tangki, kualitas lingkungan, dan pelacakan berkala, bukan untuk video atau pembaruan perangkat berukuran besar setiap hari.

### 3.1 LoRa dan LoRaWAN

LoRa adalah modulasi lapisan fisik berbasis *chirp spread spectrum*. LoRaWAN adalah protokol jaringan di atasnya yang mengatur perangkat akhir, gateway, *network server*, dan *application server*. Gateway meneruskan paket radio ke network server; gateway bukan penentu arti data aplikasi. Topologinya bintang, sehingga sensor tidak perlu menjadi penerus.

*Spreading factor* yang lebih besar meningkatkan ketangguhan dan jangkauan dengan biaya waktu pancar lebih lama serta laju data lebih rendah. *Adaptive Data Rate* (ADR) dapat mengoptimalkan parameter perangkat yang relatif diam. Kelas A paling hemat energi dan hanya membuka jendela terima setelah pengiriman; kelas B menambah jendela terjadwal; kelas C hampir selalu mendengarkan sehingga membutuhkan lebih banyak energi.

Untuk produksi, gunakan *Over-The-Air Activation* (OTAA) agar perangkat memperoleh kunci sesi melalui proses bergabung. Konfigurasi kanal dan profil wilayah AS923 harus konsisten pada perangkat, gateway, dan network server. LoRa *point-to-point* dapat berguna untuk eksperimen tertutup, tetapi tidak menyediakan fungsi pengelolaan LoRaWAN seperti deduplikasi, ADR, dan pengelolaan sesi.

### 3.2 Sigfox 0G

Setelah diakuisisi UnaBiz pada April 2022, Sigfox dikembangkan sebagai **Sigfox 0G** dengan pustaka perangkat yang dibuka ke publik. Layanan LPWAN ini berbasis jaringan operator dengan pesan sangat kecil dan *ultra-narrowband*. *Payload uplink* maksimum 12 byte, sedangkan *downlink* dibatasi dan tidak setara dengan kanal kendali yang selalu tersedia. Laju radionya 100 atau 600 b/s menurut wilayah. Tanpa gateway sendiri, perangkat bergantung pada cakupan dan layanan operator. Ketersediaan Sigfox 0G di suatu kota Indonesia harus dipastikan sebelum desain dipilih.

## 4. IoT seluler

NB-IoT dan LTE-M berjalan pada spektrum berlisensi milik operator. Keduanya mendukung *Power Saving Mode* (PSM) dan *extended Discontinuous Reception* (eDRX), tetapi penghematan aktual bergantung pada parameter jaringan. Perangkat memerlukan SIM/eSIM, paket data, konfigurasi APN bila diminta, serta modul yang mendukung pita operator.

- **NB-IoT** dioptimalkan untuk pesan kecil, perangkat statis, dan penetrasi cakupan yang baik. Latensi lebih tinggi dan mobilitasnya lebih terbatas daripada LTE-M. Teknologi ini cocok untuk meteran dan sensor yang jarang mengirim.
- **LTE-M** atau Cat-M menyediakan laju lebih tinggi, latensi lebih rendah, dan dukungan mobilitas yang lebih baik. Teknologi ini lebih sesuai untuk pelacak aset, alarm, dan perangkat yang membutuhkan pembaruan *firmware* berkala, dengan konsumsi energi umumnya lebih besar daripada NB-IoT.
- **5G RedCap** (*Reduced Capability*, 3GPP Release 17) mengurangi lebar pita, jumlah antena, dan kompleksitas perangkat 5G untuk kelas menengah seperti kamera sederhana, perangkat industri, dan *wearable*. Laju serta latensinya berada di atas LPWAN, tetapi RedCap bukan pengganti paling hemat untuk sensor bertahun-tahun berbaterai. Layanan umumnya memerlukan jaringan 5G *standalone* yang mendukung RedCap.

Dukungan 4G atau 5G pada modul tidak berarti NB-IoT, LTE-M, atau RedCap tersedia di lokasi. Periksa jenis layanan, pita frekuensi, cakupan dalam ruangan, kebijakan PSM/eDRX, dan rencana operator terhadap jaringan lama.

## 5. Satelit IoT

Satelit IoT menghubungkan aset di laut, hutan, perkebunan, tambang, atau wilayah tanpa jaringan terestrial. Layanan dapat memakai konstelasi *Low Earth Orbit* (LEO) atau *Geostationary Earth Orbit* (GEO), dengan modem dan langganan khusus. Sejak 3GPP Release 17, keluarga *Non-Terrestrial Networks* (NTN) juga mencakup akses satelit berbasis NB-IoT/eMTC dan NR, membuka interoperabilitas yang lebih luas daripada sistem sepenuhnya proprietari.

Jangkauan luas tidak menghilangkan kebutuhan pandangan ke langit. Gedung, ngarai, dan tajuk pohon dapat menghalangi tautan; waktu tunggu dapat meningkat bila satelit belum melintas atau gateway bumi belum tersedia. Daya pancar dan biaya per pesan umumnya lebih tinggi daripada LPWAN terestrial. Desain harus menyimpan data saat tidak ada jendela komunikasi, mengirim ringkasan penting lebih dahulu, serta mencocokkan modem dengan pita dan layanan penyedia.

## 6. Konektivitas kabel

### 6.1 RS-485

RS-485 atau TIA-485 menetapkan antarmuka listrik diferensial, bukan protokol aplikasi. Dua kawat A/B setengah dupleks banyak dipakai untuk Modbus RTU, sedangkan empat kawat dapat menyediakan dupleks penuh. Jaringan sebaiknya berupa *daisy chain*, dengan terminasi sekitar 120 ohm pada dua ujung fisik bila diperlukan oleh kecepatan dan panjang kabel. Hindari cabang panjang, sediakan referensi *ground* sesuai panduan perangkat, serta gunakan isolasi galvanis pada lingkungan industri yang berisiko beda potensial.

Panjang sekitar 1.200 m lazim pada laju rendah; laju hingga beberapa Mb/s memerlukan kabel jauh lebih pendek. Jumlah simpul bergantung beban unit penerima, sehingga klaim “32 simpul” tidak berlaku mutlak pada transiver modern. Alamat perangkat, *baud rate*, paritas, dan urutan byte tetap harus dikonfigurasi pada lapisan protokol.

### 6.2 Ethernet

Ethernet menyediakan komunikasi berkecepatan tinggi dan relatif deterministik dibandingkan media nirkabel yang berbagi kanal. Kabel *twisted pair* tembaga umumnya mencapai 100 m per segmen kabel sesuai kategori dan standar, sedangkan serat optik mendukung jarak lebih jauh dan kekebalan terhadap interferensi elektromagnetik. *Power over Ethernet* (PoE) dapat membawa daya dan data, tetapi anggaran daya *switch*, kelas PoE, dan kebutuhan puncak perangkat harus dihitung.

## 7. Perbandingan teknologi

Angka jangkauan, laju data, dan konsumsi daya berikut adalah **tipikal**, bukan jaminan. Laju radio berbeda dari throughput aplikasi; kondisi bangunan, antena, konfigurasi, dan jaringan dapat mengubah hasil secara besar.

| Teknologi | Frekuensi kerja umum | Jangkauan tipikal | Laju data tipikal | Daya perangkat tipikal | Kecocokan utama |
|---|---|---:|---:|---|---|
| Wi-Fi 4/6/6E | 2,4 dan 5 GHz; 6 GHz hanya pada 6E/7 | 10–50 m dalam ruang; 50–100 m luar ruang | Puluhan–ratusan Mb/s aplikasi | Sedang–tinggi; lebih hemat dengan tidur/TWT | IP lokal, kamera, gateway |
| Wi-Fi HaLow | Sub-1 GHz sesuai wilayah | Sekitar 0,5–1 km | Ratusan kb/s–puluhan Mb/s radio | Rendah–sedang | IP jarak jauh, sensor dan gedung |
| BLE | 2,4 GHz | 10–50 m; lebih jauh dengan LE Coded | 0,125–2 Mb/s radio | Sangat rendah | Sensor ke telepon, konfigurasi awal |
| Zigbee | 2,4 GHz pada implementasi umum | 10–30 m dalam ruang per lompatan | 250 kb/s radio | Sangat rendah pada simpul tidur | Mesh rumah dan gedung |
| Thread | 2,4 GHz | 10–30 m dalam ruang per lompatan | 250 kb/s radio | Sangat rendah pada simpul tidur | Mesh IPv6 dan Matter |
| Z-Wave | Sub-1 GHz sesuai wilayah | 30–100 m per lompatan | 9,6–100 kb/s radio | Sangat rendah pada simpul tidur | Otomatisasi rumah |
| LoRaWAN | 920–923 MHz di Indonesia | 2–5 km perkotaan; 5–15 km perdesaan | 0,3–50 kb/s radio | Sangat rendah kelas A | Sensor area luas, data kecil |
| Sigfox 0G | Sub-1 GHz sesuai wilayah | 3–10 km perkotaan; 10–40 km perdesaan | 100 atau 600 b/s radio | Sangat rendah | Telemetri sangat kecil via operator |
| NB-IoT | Pita seluler berlisensi | Sekitar 1–10 km per sel | Puluhan kb/s aplikasi | Sangat rendah saat PSM efektif | Meteran dan sensor statis |
| LTE-M | Pita seluler berlisensi | Sekitar 1–10 km per sel | Ratusan kb/s; mendekati 1 Mb/s pada kondisi baik | Rendah–sedang | Pelacakan dan alarm bergerak |
| 5G RedCap | Pita 5G berlisensi | Sekitar 0,5–5 km per sel | Puluhan–ratusan Mb/s aplikasi | Sedang | IoT kelas menengah dan kamera |
| Satelit IoT | Pita satelit berlisensi | Cakupan regional/global sesuai layanan | Puluhan b/s–puluhan kb/s untuk modem IoT kecil | Tinggi saat memancar | Wilayah tanpa jaringan terestrial |
| RS-485 | Tidak berlaku | Hingga sekitar 1.200 m pada laju rendah | 9,6 kb/s–1 Mb/s; lebih tinggi pada kabel pendek | Transiver rendah | Instrumentasi industri |
| Ethernet tembaga | Tidak berlaku | Hingga sekitar 100 m per segmen kabel | 100 Mb/s–1 Gb/s umum pada perangkat IoT | Sedang; PoE dapat memasok daya | LAN andal, kamera, gateway |

## 8. Frekuensi dan penggunaan di Indonesia

Pita teknis berikut merujuk Permenkominfo Nomor 2 Tahun 2023 sebagaimana diubah Permenkomdigi Nomor 2 Tahun 2025. Regulasi diterbitkan oleh Kementerian Komunikasi dan Informatika (Kominfo) dan penerusnya, Kementerian Komunikasi dan Digital (Komdigi). Detail izin, sertifikasi, dan batas daya dibahas pada bab 06.

| Pita teknis | Teknologi terkait | Karakteristik penggunaan |
|---|---|---|
| 2.400-2.483,5 MHz | Wi-Fi, BLE, Zigbee, Thread | Pita dipakai bersama; atur kanal untuk mengurangi interferensi antarperangkat. |
| 5.150-5.350 dan 5.725-5.825 MHz | Wi-Fi/RLAN | Pita RLAN 5 GHz; kanal efektif mengikuti dukungan AP dan klien. |
| 5.925-6.425 MHz | Wi-Fi 6E/RLAN | Bagian pita 6 GHz untuk Wi-Fi 6E; Wi-Fi 6 tanpa radio 6 GHz tidak dapat menggunakannya. |
| 920–923 MHz | LPWAN, termasuk LoRaWAN/Sigfox 0G | Profil LoRaWAN Indonesia adalah AS923-2 dengan kanal bawaan 921,4 dan 921,6 MHz serta lebar kanal 125 kHz. Samakan pengaturan perangkat, gateway, dan network server. |
| Pita IMT berlisensi | NB-IoT, LTE-M, 5G RedCap | Pita mengikuti jaringan operator; cocokkan pita modul dengan cakupan setempat. |
| Pita satelit berlisensi | Satelit IoT/NTN | Pita dan kanal mengikuti penyedia serta jenis modem atau NTN. |

Frekuensi sub-1 GHz umumnya merambat lebih jauh dan menembus penghalang lebih baik daripada 2,4 GHz pada kondisi antena dan daya pancar setara. Pada LoRa, lebar pita, *spreading factor*, dan *coding rate* memengaruhi sensitivitas, laju data, serta waktu pancar. RS-485 dan Ethernet tidak menggunakan spektrum radio sehingga tidak memerlukan pemilihan pita.

## 9. Cara memilih dan menguji

Mulai dari pola data, bukan merek modul. Sensor kecil di lahan luas lebih rasional memakai LPWAN; kamera berlistrik lebih cocok memakai Ethernet atau Wi-Fi. Gunakan BLE bila telepon menjadi antarmuka utama, mesh lokal untuk banyak aktuator, dan RS-485 untuk instrumen industri. NB-IoT/LTE-M mengurangi kebutuhan gateway, RedCap melayani data menengah pada 5G yang mendukung, sedangkan satelit menjangkau lokasi tanpa cakupan terestrial.

Saat koneksi gagal, perangkat perlu menyimpan data bertanda waktu, mencegah pengulangan berbahaya, dan menjaga fungsi keselamatan secara lokal. Gateway sebaiknya memiliki antrean; aset penting dapat memakai jalur cadangan seperti Ethernet plus seluler.

Uji lapangan pada posisi akhir dengan mencatat RSSI/SNR yang relevan, keberhasilan paket, latensi, waktu sambung ulang, dan konsumsi energi. *Packet delivery ratio* dihitung sebagai `paket diterima / paket seharusnya diterima × 100%`. Ulangi pengujian saat gangguan dan kondisi cuaca atau aktivitas yang mewakili penggunaan nyata.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Proyek awal yang efektif adalah ESP8266/ESP32 membaca sensor lalu mengirim data melalui Wi-Fi ke broker MQTT. Node-RED berlangganan topik yang sama untuk menampilkan dasbor dan menyimpan data. Pisahkan topik perangkat, gunakan nama yang konsisten, dan uji apakah data tetap aman ketika Wi-Fi, broker, atau Node-RED dimatikan sementara.

ESP8266 tidak memiliki BLE. Berbagai varian ESP32 memiliki kombinasi Wi-Fi, BLE, atau IEEE 802.15.4 yang berbeda, sehingga *datasheet* varian harus diperiksa sebelum praktik BLE, Zigbee, atau Thread. Praktik lanjutan dapat memakai BLE untuk memasukkan kredensial Wi-Fi, atau RS-485 untuk membaca sensor industri melalui modul transiver dan menambahkannya ke gateway MQTT.

Untuk LoRaWAN, alurnya adalah simpul LoRa/LoRaWAN → gateway → network server → integrasi MQTT → Node-RED. Broker MQTT tidak menggantikan network server. Praktik yang baik meliputi:

1. Mengukur RSSI dan membandingkan keberhasilan paket pada beberapa kanal atau posisi antena.
2. Mencatat waktu dari pengambilan data sampai muncul di dasbor.
3. Menguji antrean lokal dan pemulihan setelah listrik atau jaringan padam.
4. Menghitung energi rata-rata dari durasi tidur, pengukuran, pengiriman, dan pengulangan.
5. Mengonfigurasi profil AS923-2 dan kanal yang konsisten pada perangkat serta gateway sejak awal.

## Rangkuman poin

- Pilih konektivitas berdasarkan data, jangkauan, latensi, energi, biaya, topologi, dan regulasi.
- Wi-Fi/Ethernet unggul untuk laju tinggi; BLE dan mesh 802.15.4/Z-Wave unggul untuk perangkat lokal hemat energi.
- LoRaWAN, Sigfox 0G, NB-IoT, dan LTE-M melayani data kecil area luas dengan model jaringan dan kemampuan berbeda.
- RedCap mengisi kelas menengah 5G, sedangkan satelit menjangkau lokasi tanpa jaringan terestrial.
- RS-485 dan Ethernet tetap penting karena andal, umum di industri, dan tidak bergantung pada kondisi kanal radio.
- Angka jangkauan dan laju data selalu perlu divalidasi di lokasi pemasangan.
- Di Indonesia, LoRaWAN menggunakan pita 920–923 MHz dan profil AS923-2; konfigurasi kanal perangkat, gateway, dan network server harus konsisten.

## Sumber rujukan

- IEEE 802.11ax dan IEEE 802.11ah; [Wi-Fi Alliance, *Wi-Fi CERTIFIED HaLow Technology Overview*](https://www.wi-fi.org/file/wi-fi-certified-halow-technology-overview-2021).
- Bluetooth SIG, [*Bluetooth Technology Overview*](https://www.bluetooth.com/learn-about-bluetooth/tech-overview/) dan Bluetooth Core Specification, bagian LE Physical Layer.
- Connectivity Standards Alliance, [*Zigbee*](https://csa-iot.org/all-solutions/zigbee/) dan *Zigbee FAQ*; IEEE 802.15.4.
- Thread Group, [*Thread Network Fundamentals*](https://www.threadgroup.org/Portals/0/documents/support/Thread%20Network%20Fundamentals_v3.pdf) dan *Thread 1.4 Features White Paper*.
- Z-Wave Alliance, [*Why Z-Wave Technology*](https://z-wavealliance.org/technology-overview/) dan *Z-Wave Long Range Technology*.
- LoRa Alliance, [*RP002-1.0.5 LoRaWAN Regional Parameters*](https://resources.lora-alliance.org/technical-specifications/rp002-1-0-5-lorawan-regional-parameters) dan LoRaWAN L2 Specification.
- Sigfox, [*Sigfox Study/Qualification*](https://build.sigfox.com/study) dan dokumentasi payload; UnaBiz, akuisisi 2022 dan dokumentasi Sigfox 0G.
- 3GPP Release 13 untuk NB-IoT/eMTC; [*5G RedCap: Unlocking Scalable IoT and FWA Innovation with Reduced Capability 5G*](https://www.3gpp.org/news-events/partner-news/redcap-gsa-article01); [*NTN & Satellite in Rel-17 & 18*](https://www.3gpp.org/news-events/partner-news/ntn-rel17).
- ANSI/TIA-485, *Electrical Characteristics of Generators and Receivers for Use in Balanced Digital Multipoint Systems*; IEEE 802.3 untuk Ethernet.
- Kementerian Komunikasi dan Digital RI, [Permenkomdigi Nomor 2 Tahun 2025](https://jdih.komdigi.go.id/produk_hukum/katalog/949), perubahan atas Permenkominfo Nomor 2 Tahun 2023 tentang Penggunaan Spektrum Frekuensi Radio Berdasarkan Izin Kelas, beserta lampiran ketentuan teknisnya.
