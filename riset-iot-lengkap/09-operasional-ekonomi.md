# 09 · Operasional & Ekonomi IoT

## Ringkasan

Keberhasilan IoT ditentukan oleh kemampuan mengelola perangkat sejak pengadaan sampai penarikan, bukan hanya oleh berfungsinya prototipe. Operasional yang baik mencakup *provisioning* massal, identitas unik, kalibrasi, ketahanan terhadap putus koneksi, pemantauan kesehatan armada, serta penonaktifan yang tertib. Perhitungan ekonomi perlu memasukkan biaya komponen, pengembangan, langganan, baterai, kunjungan lapangan, dan akhir masa pakai agar *total cost of ownership* serta *return on investment* tidak terlalu optimistis. Bagi siswa SMK, gabungan keterampilan teknis dan perhitungan usaha ini menghubungkan proyek IoT dengan mata pelajaran Produk Kreatif dan Kewirausahaan.

## 1. Siklus hidup perangkat IoT

### 1.1 Tahapan dan catatan aset

Siklus hidup dimulai sebelum perangkat dibeli dan berakhir setelah data serta limbahnya ditangani. Setiap tahap perlu menghasilkan catatan yang dapat diaudit, misalnya pemilik aset, lokasi, nomor seri, tanggal pemasangan, konfigurasi, riwayat kalibrasi, dan status akhir.

```mermaid
flowchart LR
    A[Perencanaan dan pengadaan] --> B[Provisioning dan pengujian]
    B --> C[Pemasangan dan aktivasi]
    C --> D[Operasi dan pemantauan]
    D --> E[Pemeliharaan dan kalibrasi]
    E --> D
    D --> F[Decommissioning]
    F --> G[Pakai ulang, daur ulang, atau pembuangan]
```

Daftar aset menjadi sumber kebenaran bersama bagi tim teknis, keuangan, dan operasional. Satu perangkat perlu memiliki identitas yang konsisten pada label fisik, broker, dasbor, dan dokumen servis. Pergantian sensor atau perpindahan lokasi harus memperbarui catatan agar data historis tidak salah ditafsirkan.

### 1.2 Provisioning massal dan identitas perangkat

*Provisioning* adalah proses menyiapkan perangkat agar dikenali dan dapat bekerja pada sistem tujuan. Pada satu atau dua prototipe, penyiapan manual masih praktis. Pada puluhan atau ribuan unit, proses berulang memerlukan daftar batch, formulir konfigurasi baku, pengujian otomatis, serta pemeriksaan hasil untuk mencegah perangkat tertukar.

Alur provisioning massal yang ringkas adalah:

1. catat nomor seri, model perangkat keras, batch, dan pemilik;
2. terbitkan identitas serta kredensial unik untuk setiap unit;
3. daftarkan perangkat ke sistem manajemen dan broker;
4. isi konfigurasi lokasi, jaringan, topik, satuan, dan parameter kalibrasi;
5. uji sensor, aktuator, waktu perangkat, koneksi, serta pelaporan status;
6. beri label, kemas, dan catat hasil lulus atau gagal;
7. aktifkan di lokasi lalu cocokkan dengan daftar aset.

Sertifikat per perangkat memberikan identitas yang dapat dibedakan dan dicabut secara individual. Satu kredensial bersama menyulitkan pelacakan dan memperluas dampak jika kredensial bocor. Kunci dan sertifikat perlu disiapkan melalui proses yang terkendali, sedangkan daftar pendaftaran tidak boleh memuat rahasia dalam bentuk terbuka. Masa berlaku, pemilik, dan status pencabutan sertifikat juga perlu dicatat agar pembaruan tidak menyebabkan perangkat berhenti serentak.

*Commissioning* di lokasi mencakup pemeriksaan titik pasang, catu daya, sinyal, arah sensor, identitas lokasi, dan hasil baca awal. Berita acara sederhana dapat memuat foto pemasangan, nilai pembanding, waktu aktivasi, serta tanda tangan penerima.

### 1.3 Kalibrasi sensor dan sensor drift

Kalibrasi membandingkan hasil sensor dengan acuan yang diketahui untuk menentukan hubungan antara pembacaan dan nilai sebenarnya. Hasilnya dapat berupa koreksi, koefisien, atau laporan kesalahan. *Zero check* memeriksa satu titik acuan, sedangkan kalibrasi beberapa titik diperlukan ketika kesalahan berubah sepanjang rentang ukur. Ketidakpastian, resolusi, kondisi lingkungan, dan ketertelusuran acuan ikut menentukan mutu hasil.

*Sensor drift* adalah perubahan karakteristik sensor secara bertahap sehingga pembacaannya bergeser walaupun kondisi yang diukur tetap. Penyebabnya dapat berupa penuaan, kontaminasi, kelembapan, panas, getaran, atau penurunan kualitas komponen. Pergeseran mendadak lebih mungkin menunjukkan kerusakan, pemasangan yang berubah, atau gangguan listrik sehingga perlu dibedakan dari drift.

Jadwal kalibrasi ditentukan oleh rekomendasi produsen, risiko kesalahan, lingkungan, dan riwayat hasil; tidak ada interval yang cocok untuk semua sensor. Catatan perlu menyimpan kondisi **sebelum** dan **sesudah** penyesuaian, acuan yang digunakan, petugas, tanggal, serta tenggat berikutnya. Untuk pengukuran yang memengaruhi keselamatan, mutu produk, atau kewajiban hukum, gunakan laboratorium kompeten dan prosedur yang sesuai. Pemeriksaan silang dengan sensor pembanding dapat membantu di lapangan, tetapi hasilnya tidak otomatis setara dengan kalibrasi laboratorium.

### 1.4 Store-and-forward dan ketahanan luring

*Store-and-forward* berarti data disimpan sementara ketika koneksi atau server tidak tersedia, lalu dikirim setelah layanan pulih. Setiap rekaman perlu memiliki identitas perangkat, penanda waktu pengukuran, nomor urut, dan kualitas data. Pengiriman ulang dapat menghasilkan duplikat sehingga penerima perlu mengenali rekaman yang sama.

Kapasitas penyangga harus dihitung dari ukuran rekaman, interval pengukuran, dan target durasi luring. Sebagai ilustrasi, payload 100 bita per menit merupakan contoh **tipikal** untuk pesan sensor kecil: kebutuhan datanya sekitar 144.000 bita per hari atau 4,32 juta bita untuk 30 hari, sebelum overhead indeks, metadata, dan sistem berkas. Kapasitas nyata perlu menyediakan cadangan serta kebijakan ketika penyangga penuh, misalnya menghentikan pencatatan nonkritis atau memadatkan data tanpa menghapus alarm penting.

Saat kembali daring, pengiriman backlog dibatasi agar tidak membebani jaringan dan server. Data historis perlu dibedakan dari data waktu nyata agar operator tidak mengira pengukuran lama sebagai kondisi sekarang. Jam perangkat, koreksi waktu, urutan pesan, serta perilaku kendali lokal juga harus diuji. Mekanisme antrean pada protokol tidak menggantikan penyimpanan lokal untuk pemadaman yang panjang.

### 1.5 Fleet monitoring dan alert kesehatan

*Fleet monitoring* memantau kumpulan perangkat sebagai armada, bukan hanya membaca nilai sensor. Status “daring” saja tidak cukup karena perangkat dapat terhubung tetapi menghasilkan data rusak atau hampir kehabisan penyimpanan.

| Indikator | Tanda masalah | Tindak lanjut operasional |
|---|---|---|
| Waktu data terakhir | Perangkat melewati batas pelaporan | Periksa daya, jaringan, dan status layanan |
| Tegangan atau persentase baterai | Turun cepat atau melewati ambang | Jadwalkan penggantian dan periksa pola konsumsi |
| Kualitas sinyal | Melemah atau sering berubah | Periksa antena, posisi, dan gangguan lokasi |
| Kewajaran data sensor | Nilai tetap, melonjak, atau di luar rentang | Bandingkan dengan acuan dan jadwalkan inspeksi |
| Isi penyangga dan umur backlog | Terus meningkat setelah koneksi pulih | Periksa pengiriman ulang dan kapasitas server |
| Masa berlaku sertifikat | Mendekati tenggat | Perbarui melalui prosedur terkendali |
| Riwayat kalibrasi | Jatuh tempo atau hasil memburuk | Kalibrasi, ganti sensor, atau tandai data tidak valid |

*Alert* perlu memiliki tingkat keparahan, penerima, tenggat respons, dan langkah eskalasi. Ambang dengan histeresis serta penundaan singkat membantu mengurangi alarm yang berulang akibat nilai berayun. Saat satu gangguan jaringan memicu ribuan alarm, pengelompokan berdasarkan lokasi atau penyebab utama mencegah operator kehilangan perhatian. Setiap kejadian sebaiknya berakhir dengan catatan penyebab, tindakan, dan waktu pemulihan.

### 1.6 Decommissioning

*Decommissioning* adalah penarikan perangkat secara terencana. Urutannya meliputi persetujuan penarikan, pencadangan data sesuai kebijakan retensi, pencabutan identitas dan sertifikat, penghapusan akses broker, pengeluaran dari dasbor, serta pembaruan daftar aset. Data dan rahasia pada media penyimpanan dibersihkan dengan metode yang sesuai dengan sensitivitasnya; panduan NIST SP 800-88 dapat digunakan sebagai acuan sanitasi media.

Perangkat fisik kemudian dilepas, diperiksa, dan dipilah untuk dipakai ulang, diperbaiki, didaur ulang, atau dibuang melalui jalur yang sesuai. Akun layanan, nomor langganan, alarm, dan tiket terkait juga perlu ditutup. Langkah administratif ini mencegah biaya berlanjut serta “perangkat hantu” yang tetap dianggap aktif setelah tidak terpasang.

## 2. E-waste dan keberlanjutan

Limbah elektronik mengandung bahan yang dapat digunakan kembali, tetapi juga komponen yang berbahaya jika dibakar atau dibuang sembarangan. *The Global E-waste Monitor 2024* mencatat 62 juta ton limbah elektronik dunia pada 2022, dengan 22,3 persen terdokumentasi dikumpulkan dan didaur ulang secara formal. Angka tersebut menunjukkan bahwa akhir masa pakai perlu menjadi bagian rancangan, bukan pekerjaan setelah proyek selesai.

Urutan strategi yang diutamakan adalah memperpanjang umur pakai, memperbaiki, menggunakan kembali, memulihkan komponen, lalu mendaur ulang melalui pengelola yang kompeten. Desain modular, konektor yang dapat diganti, ketersediaan suku cadang, baterai yang dapat dilepas, serta dokumentasi servis membantu strategi tersebut. Baterai dan papan elektronik perlu dipilah menurut ketentuan setempat dan tidak dibuang bersama sampah rumah tangga.

Keberlanjutan juga mencakup jumlah perangkat, konsumsi energi, pengemasan, dan perjalanan teknisi. Pengiriman data yang efisien dan pemeliharaan terjadwal dapat mengurangi dampak operasional. Namun, manfaat lingkungan dari pemantauan perlu dibandingkan dengan jejak pembuatan dan penggantian perangkat agar klaim “hijau” memiliki dasar.

## 3. Ekonomi proyek IoT

### 3.1 BOM prototipe versus produksi

*Bill of materials* (BOM) adalah daftar komponen dan biaya untuk membuat satu unit. Harga prototipe biasanya lebih tinggi karena memakai papan pengembangan, modul siap pakai, dan pembelian satuan. Produksi dapat menurunkan harga komponen melalui volume, tetapi menambah biaya desain, pengujian, pengendalian mutu, dan pengadaan.

Contoh berikut adalah **perkiraan kasar, bukan penawaran harga**, untuk sensor suhu-kelembapan ESP32. Kolom produksi mengasumsikan sekitar 100 unit dengan PCB sederhana; pajak, ongkos kirim, kurs, serta upah pengembangan belum dihitung.

| Komponen per unit | Prototipe 1 unit | Produksi sekitar 100 unit |
|---|---:|---:|
| Papan ESP32 atau modul dan papan pembawa | Rp80.000 | Rp60.000 |
| Modul sensor suhu-kelembapan | Rp85.000 | Rp50.000 |
| Catu daya dan proteksi | Rp45.000 | Rp30.000 |
| PCB, konektor, dan komponen pendukung | Rp35.000 | Rp25.000 |
| Enklosur | Rp40.000 | Rp30.000 |
| Kabel, label, perakitan, dan pengujian | Rp25.000 | Rp30.000 |
| **Perkiraan total per unit** | **Rp310.000** | **Rp225.000** |

Biaya nonberulang seperti desain PCB, cetakan enklosur, pengujian awal, dan persiapan produksi perlu dianggarkan terpisah. Harga jual juga harus menutup garansi, unit cadangan, kegagalan produksi, dukungan pelanggan, serta margin usaha. Karena itu, harga jual tidak dapat diperoleh hanya dengan menambahkan sedikit keuntungan pada total BOM.

### 3.2 OPEX

*Capital expenditure* (CAPEX) adalah belanja awal untuk aset dan pemasangan, sedangkan *operational expenditure* (OPEX) adalah biaya berulang selama layanan berjalan. OPEX yang sering terlewat dalam prototipe meliputi:

| Komponen OPEX | Perkiraan tipikal untuk studi kelayakan | Catatan |
|---|---:|---|
| SIM M2M dan kuota | Rp10.000–Rp50.000 per perangkat per bulan | Bergantung pada operator, volume data, SMS, dan kontrak |
| Cloud atau broker | Rp50.000–Rp500.000 per lokasi kecil per bulan | Paket bersama dapat lebih murah; server khusus dan trafik besar lebih mahal |
| Baterai dan komponen kecil | Rp20.000–Rp100.000 per node per tahun | Merupakan rata-rata; umur baterai dan akses lokasi sangat memengaruhi |
| Kunjungan lapangan | Rp250.000–Rp1.500.000 per kunjungan | Transportasi, jarak, dan upah petugas menentukan |
| Pemeriksaan atau kalibrasi | Rp50.000–Rp500.000 per node per tahun | Bergantung pada sensor, acuan, dan tingkat ketertelusuran |

Semua rentang tersebut adalah **perkiraan untuk latihan**, bukan tarif baku. Anggaran juga perlu menyediakan pajak, langganan dasbor, penyimpanan cadangan, dukungan, dan eskalasi harga. Penggantian baterai di menara atau area sulit dapat didominasi biaya perjalanan, bukan harga baterainya.

### 3.3 Total cost of ownership

*Total cost of ownership* (TCO) menjumlahkan biaya memiliki dan mengoperasikan sistem selama periode tertentu:

**TCO = CAPEX + akumulasi OPEX + penggantian + dukungan + penarikan − nilai sisa.**

Contoh ilustratif berikut memakai 20 node Wi-Fi/LoRa yang mengirim data ke satu gateway selama tiga tahun. Node tidak memiliki SIM sendiri; hanya gateway yang memerlukan satu paket internet atau SIM. Semua angka merupakan perkiraan dan belum memperhitungkan inflasi, pajak, atau nilai waktu uang.

| Biaya awal | Jumlah |
|---|---:|
| 20 node Wi-Fi/LoRa, termasuk cadangan dan pembulatan pengadaan | Rp5.000.000 |
| Satu gateway atau server lokal | Rp1.500.000 |
| Instalasi dan penyiapan jaringan | Rp1.500.000 |
| Provisioning, kalibrasi awal, dan pelatihan | Rp1.000.000 |
| Cadangan tak terduga | Rp1.000.000 |
| **CAPEX awal** | **Rp10.000.000** |

OPEX tahunan dihitung sebagai berikut:

- Satu paket internet/SIM untuk gateway: Rp50.000 × 12 = **Rp600.000**.
- Cloud/broker: Rp200.000 × 12 = **Rp2.400.000**.
- Baterai dan komponen kecil = **Rp1.000.000**.
- Dua kunjungan lapangan × Rp500.000 = **Rp1.000.000**.
- Pemeriksaan dan kalibrasi = **Rp1.000.000**.

Total OPEX adalah **Rp6.000.000 per tahun**, sehingga TCO tiga tahun menjadi **Rp10.000.000 + 3 × Rp6.000.000 = Rp28.000.000**. Penggantian besar dan biaya penarikan dapat ditambahkan jika diperkirakan terjadi dalam periode tersebut.

Sebagai perbandingan, node seluler langsung memerlukan modul seluler, slot SIM, dan antena dengan tambahan **perkiraan Rp200.000–Rp500.000 per node**, sebelum MCU, sensor, daya, dan enklosur. Setiap node juga memerlukan SIM sendiri sehingga struktur CAPEX dan OPEX-nya berbeda dari skenario gateway di atas.

### 3.4 ROI dan payback period

*Return on investment* (ROI) membandingkan manfaat bersih dengan biaya. Contoh ini menggunakan dua penyebut yang dinyatakan secara eksplisit: ROI tahun pertama terhadap investasi awal atau CAPEX, sedangkan ROI tiga tahun terhadap TCO agar seluruh biaya selama periode tersebut ikut diperhitungkan. Penyebut yang dipakai harus disebutkan ketika membandingkan proposal.

**ROI tahun pertama berbasis CAPEX = (manfaat tahunan − OPEX tahunan − CAPEX) ÷ CAPEX × 100 persen.**

**ROI tiga tahun berbasis TCO = (total manfaat tiga tahun − TCO tiga tahun) ÷ TCO tiga tahun × 100 persen.**

Misalkan sistem di atas menghasilkan manfaat tahunan berupa penghematan pencatatan manual sebesar Rp9.125.000, penurunan kerugian produk sebesar Rp8.000.000, dan penghematan energi sebesar Rp3.000.000. Total manfaat adalah **Rp20.125.000 per tahun**. Nilai ini harus berasal dari pengukuran atau asumsi yang dapat diuji, tanpa menghitung manfaat yang sama dua kali.

Dengan contoh tersebut:

- manfaat bersih setelah OPEX = Rp20.125.000 − Rp6.000.000 = **Rp14.125.000 per tahun**;
- *payback period* = Rp10.000.000 ÷ Rp14.125.000 ≈ 0,71 tahun atau **8,5 bulan**;
- ROI tahun pertama berbasis CAPEX = (Rp20.125.000 − Rp6.000.000 − Rp10.000.000) ÷ Rp10.000.000 = **41,25 persen**;
- manfaat tiga tahun = 3 × Rp20.125.000 = Rp60.375.000, sehingga ROI tiga tahun berbasis TCO = (Rp60.375.000 − Rp28.000.000) ÷ Rp28.000.000 ≈ **115,6 persen**.

Jika seluruh manfaat ternyata 30 persen lebih rendah, manfaat tahunan menjadi Rp14.087.500 dan manfaat bersih setelah OPEX menjadi Rp8.087.500. Payback kemudian menjadi sekitar **14,8 bulan**. Analisis sensitivitas seperti ini membantu menguji kelayakan sebelum pelanggan berkomitmen. Untuk proyek yang lebih besar, arus kas tahunan, inflasi, dan nilai waktu uang perlu ditambahkan.

### 3.5 Model bisnis perangkat keras dan IoT-as-a-Service

Penjualan perangkat keras memberi pendapatan di awal dan memindahkan sebagian tanggung jawab operasi kepada pembeli. *IoT-as-a-Service* menggabungkan perangkat, konektivitas, platform, dan dukungan dalam langganan sehingga pelanggan memperoleh layanan dengan investasi awal lebih rendah.

| Aspek | Penjualan perangkat keras | IoT-as-a-Service/langganan |
|---|---|---|
| Pendapatan penyedia | Terutama sekali saat penjualan | Berulang bulanan atau tahunan |
| Biaya awal pelanggan | Relatif lebih tinggi | Relatif lebih rendah |
| Operasi dan pemeliharaan | Lebih banyak ditangani pelanggan | Lebih banyak ditangani penyedia sesuai kontrak |
| Arus kas penyedia | Cepat, tetapi tidak selalu berulang | Bertahap dan memerlukan modal awal |
| Risiko utama | Garansi dan dukungan purnajual | Ketersediaan layanan, churn, dan biaya operasi jangka panjang |
| Kecocokan | Pelanggan memiliki tim teknis | Pelanggan menginginkan hasil dan dukungan terkelola |

Kontrak langganan perlu menjelaskan kepemilikan perangkat dan data, tingkat layanan, batas tanggung jawab, harga penambahan node, masa kontrak, serta proses ekspor data saat berhenti. Model campuran juga memungkinkan: pelanggan membeli perangkat lalu membayar langganan platform dan pemeliharaan.

## Keterkaitan dengan mata pelajaran PKK di SMK

Produk Kreatif dan Kewirausahaan (PKK) memberi kerangka untuk mengubah proyek teknis menjadi solusi yang dibutuhkan pengguna. Siswa dapat memulai dari wawancara pelanggan, merumuskan masalah, menentukan proposisi nilai, lalu menguji apakah penghematan atau perbaikan layanan sebanding dengan biayanya.

Kegiatan proyek yang sesuai meliputi:

1. menyusun BOM dan mencari beberapa pembanding harga;
2. membedakan biaya pengembangan, harga pokok produksi, OPEX, dan harga jual;
3. menghitung TCO, ROI, payback, serta skenario manfaat yang lebih rendah;
4. membandingkan penawaran penjualan unit dengan paket langganan;
5. membuat prosedur pemasangan, garansi, dukungan, dan penarikan perangkat;
6. menyusun penawaran, presentasi usaha, dan bukti pengujian kepada calon pengguna.

Penilaian dapat menekankan ketepatan perhitungan, kewajaran asumsi, kualitas dokumentasi, serta kejujuran terhadap batas produk. Siswa juga belajar bahwa layanan purnajual dan perlindungan data merupakan bagian dari nilai usaha.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Dalam praktik, kelompok siswa dapat membangun lima node berbasis ESP8266 atau ESP32 dengan identitas berbeda, misalnya `lab-a01` sampai `lab-a05`. Setiap node memiliki kartu aset berisi nomor seri, lokasi, tanggal kalibrasi, dan interval pelaporan. MQTT membedakan topik data dan status, sedangkan Node-RED menampilkan waktu data terakhir, kewajaran nilai, serta alarm untuk node yang terlambat melapor.

Untuk latihan ketahanan luring, siswa mematikan Wi-Fi selama periode terukur, menyimpan rekaman bertanda waktu, lalu mengamati pengiriman backlog setelah koneksi pulih. Mereka memeriksa duplikat, urutan data, dan kapasitas penyangga melalui dasbor Node-RED. Latihan kalibrasi dilakukan dengan alat ukur pembanding, lalu hasil sebelum dan sesudah koreksi dicatat tanpa menghapus data mentah.

Pada bagian ekonomi, setiap kelompok menghitung BOM nyata dari komponen praktik dan membandingkannya dengan perkiraan produksi 100 unit. Mereka lalu menawarkan dua skenario kepada “pelanggan”: penjualan perangkat dengan panduan pengelolaan, atau langganan yang mencakup pemantauan dan kunjungan berkala. Hasil akhirnya berupa perangkat yang dapat dioperasikan, catatan aset, prosedur layanan, serta perhitungan kelayakan yang dapat dipertanggungjawabkan.

## Rangkuman poin

- Siklus hidup IoT mencakup pengadaan, provisioning, pemasangan, operasi, pemeliharaan, dan penarikan.
- Identitas serta sertifikat unik memudahkan pelacakan, pencabutan akses, dan pengelolaan armada.
- Kalibrasi dan pengamatan drift menjaga makna data; hasil sebelum serta sesudah penyesuaian perlu disimpan.
- Store-and-forward memerlukan kapasitas, penanda waktu, pengendalian duplikat, dan strategi pengiriman backlog.
- Alert kesehatan harus dapat ditindaklanjuti dan tidak hanya menunjukkan status daring.
- Decommissioning mencakup pencabutan akses, sanitasi data, pembaruan aset, serta pengelolaan limbah.
- TCO menghitung seluruh biaya selama masa layanan, sedangkan ROI dan payback menguji manfaat ekonominya.
- PKK menghubungkan keterampilan IoT dengan pelanggan, harga, model layanan, dukungan, dan kelayakan usaha.

## Sumber rujukan

- [NISTIR 8259 Series, *Foundational Cybersecurity Activities for IoT Device Manufacturers*](https://csrc.nist.gov/pubs/ir/8259/final), untuk konteks identifikasi dan pengelolaan perangkat.
- [NIST SP 800-88 Revision 2, *Guidelines for Media Sanitization*](https://csrc.nist.gov/pubs/sp/800/88/r2/final), untuk penanganan media saat penarikan.
- [ISO/IEC 17025:2017, *General requirements for the competence of testing and calibration laboratories*](https://www.iso.org/standard/66912.html).
- [ITU dan UNITAR, *The Global E-waste Monitor 2024*](https://www.itu.int/en/ITU-D/Environment/Pages/Publications/The-Global-E-waste-Monitor-2024.aspx).
- ISO 14040:2006, *Environmental management — Life cycle assessment — Principles and framework*.
- OASIS, *MQTT Version 5.0*, untuk konsep status dan penyampaian pesan pada praktik.
