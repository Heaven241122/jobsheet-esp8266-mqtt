# 01 · Jalan Reputasi dan Karier: Dikenal sebagai Ahli IoT Mekatronika di Indonesia

Panduan ini melengkapi [`00-roadmap-raja-iot.md`](00-roadmap-raja-iot.md) (yang berfokus pada kurikulum teknis) dan tidak mengulang pengantar umum karier, peran dasar IoT, simulator, maupun daftar sertifikasi jaringan dasar yang sudah dibahas di [`../riset-iot-lengkap/07-aplikasi-tren-karier.md`](../riset-iot-lengkap/07-aplikasi-tren-karier.md) (khususnya Bab 5 dan Bab 6).

Fokus dokumen ini satu: **bagaimana mengubah kemampuan teknis IoT mekatronika menjadi reputasi yang diakui secara nyata di Indonesia**—melalui portofolio, lomba, sertifikasi terverifikasi, komunitas, konten/mengajar, dan strategi karier 12 bulan.

> **Catatan verifikasi fakta:** Informasi yang sifatnya berubah tiap tahun—seperti jadwal pendaftaran lomba, juknis terbaru, biaya ujian, atau daftar skema LSP aktif—ditandai **`[perlu dicek ulang]`** agar Anda memverifikasinya langsung di situs resmi sebelum mendaftar.

---

## 1. Posisi Nilai (*Positioning*): Kenapa Mekatronika + IIoT Itu Langka

Di pasar kerja dan komunitas teknologi Indonesia, ada dua kutub yang jarang bertemu:

- **Kutub IT/Software:** mahir MQTT, Docker, Python, InfluxDB, Grafana, dan cloud, tetapi canggung saat berhadapan dengan panel 24 VDC, sensor proximity NPN/PNP, isolasi optocoupler, *emergency stop* perangkat keras, atau ladder PLC.
- **Kutub Otomasi/Mekatronika konvensional:** mahir merakit panel, pneumatik, motor, dan PLC, tetapi jarang memakai Git, Linux, protokol IIoT, analisis data getaran, atau dashboard SCADA modern.

Posisi **"Raja IoT dari bidang mekatronika"** berada tepat di **jembatan OT–IT (*Operational Technology – Information Technology*)** tersebut: seseorang yang paham keselamatan listrik dan mekanik di lantai pabrik, sekaligus mampu membawa data mesin ke sistem pemantauan dan analitik modern secara andal.

Reputasi teknis tidak dibangun lewat gelar sendiri, melainkan lewat tiga pilar bukti publik:

1. **Bukti karya yang dapat diverifikasi** (repositori GitHub, skema, data uji nyata).
2. **Validasi pihak ketiga** (kompetisi, sertifikasi resmi, magang/proyek lapangan).
3. **Dampak ke orang lain** (kontribusi komunitas, dokumentasi terbuka, mengajar).

---

## 2. Portofolio GitHub dan Dokumentasi Proyek Berstandar Industri

Syarat dasar isi repositori proyek sudah dirangkum di [`../riset-iot-lengkap/07-aplikasi-tren-karier.md`](../riset-iot-lengkap/07-aplikasi-tren-karier.md) (Bab 6). Agar menonjol sebagai praktisi **IIoT mekatronika**, naikkan standar dokumentasi dari "proyek hobi" ke **dokumentasi rekayasa (*engineering documentation*)**.

### 2.1 Menata Etalase Profil GitHub
- Buat **`README.md` profil** yang singkat dan tajam: nyatakan fokus Anda (*Mechatronics & Industrial IoT — ESP32, PLC, Modbus, SCADA*), daftar *stack* yang benar-benar dikuasai, dan tautan ke 3–5 repositori unggulan.
- Sematkan (*pin*) proyek yang menunjukkan **progresi kemampuan**, bukan 10 proyek LED berkedip. Dari aset di repositori ini sendiri, Anda sudah punya bahan unggulan:
  1. **Jembatan I/O PLC Omron CP1E-E20SDR-A + ESP32** (`iot-cp1e-e20-esp32/`) — bukti integrasi PLC nyata + pengukuran latensi.
  2. **Seri Jobsheet IIoT Mekatronika (M01–M05)** — bukti penguasaan Modbus RS-485, 4–20 mA, stepper *fail-safe*, PID encoder, dan getaran FFT.
  3. **Capstone Mini-SCADA** (`capstone-mini-scada/`) — bukti arsitektur penuh (edge + broker + historian + dashboard + simulator).
  4. **Kumpulan Jobsheet SMK Terstruktur** — bukti kemampuan dokumentasi dan berbagi ilmu.

### 2.2 Ciri Dokumentasi "Level Engineer" yang Dicari Industri
Bandingkan dua kalimat di README:
- *Biasa:* "Sistem monitoring motor dengan ESP32 dan Grafana berhasil berjalan."
- *Level Engineer:* "Sistem memantau getaran motor induksi/DC pada *sampling rate* 1000 Hz (256 titik FFT), mendeteksi lonjakan puncak harmonik 1× RPM saat diberi beban tak seimbang, dan mengirim alarm MQTT dalam <300 ms dengan LWT aktif ketika Wi-Fi diputus."

Setiap proyek unggulan idealnya memuat:

| Komponen Dokumentasi | Isi yang Membuat Recruiter / Engineer Senior Terkesan |
|---|---|
| **Masalah & Batasan** | Masalah industri apa yang diselesaikan, batasan perangkat keras, dan apa yang **tidak** dilakukan sistem. |
| **Diagram Arsitektur OT–IT** | Alur dari sensor/aktuator 24 V/5 V → isolasi/MCU → protokol (Modbus/MQTT) → server/SCADA. |
| **Skema Wiring & Keselamatan** | Diagram pin jelas (SVG/KiCad), catatan isolasi galvanis, proteksi overvoltage, dan jalur E-stop perangkat keras. |
| **BOM Lokal & Estimasi Biaya** | Daftar komponen riil yang tersedia di Indonesia beserta alternatifnya. |
| **Bukti Data & Pengujian** | Tabel latensi, grafik *step response* PID, spektrum FFT sebelum vs sesudah gangguan, dan hasil uji kegagalan (Wi-Fi putus, kabel sensor lepas, broker mati). |
| **Log Kegagalan (*Lessons Learned*)** | Bug perangkat keras/lunak nyata yang pernah ditemui (mis. *brownout*, *ground loop*, *pin strapping*) dan cara memperbaikinya. |
| **Video Demo 60–90 Detik** | Rekaman satu tarikan tanpa potong berlebihan: fisik perangkat bergerak/diuji berdampingan dengan grafik dashboard yang ikut berubah. |

### 2.3 Disiplin Repositori Profesional
- Gunakan `.env.example` dan `secrets.h.example`; **jangan pernah** mengunggah kata sandi Wi-Fi, token InfluxDB, atau kunci privat ke GitHub.
- Tulis pesan *commit* yang bermakna dan gunakan *GitHub Releases* (mis. `v1.0.0`) untuk versi stabil.
- Sertakan lisensi yang jelas (mis. **MIT** atau **Apache-2.0** untuk kode; **CC BY-SA 4.0** untuk jobsheet/dokumentasi) agar guru atau praktisi lain berani memakai dan mengutip karya Anda.

---

## 3. Lomba sebagai Validasi Pihak Ketiga di Indonesia

Menang atau menjadi finalis di kompetisi bergengsi memberi bukti independen bahwa sistem Anda bekerja di bawah tekanan waktu dan penilaian juri. Pilih ajang sesuai jenjang Anda saat ini.

### 3.1 Tingkat SMK / Pelajar Menengah
1. **LKS SMK / LKS Dikmen (BPTI / Puspresnas, Kemendikdasmen)**
   - Ajang vokasi tahunan paling diakui di Indonesia, berjenjang dari Kabupaten/Kota → Provinsi → Nasional, mengacu standar *WorldSkills*.
   - Bidang paling relevan dengan jalur IoT mekatronika:
     - **Mechatronics** (beregu 2 orang): mekanik, pneumatik, kelistrikan, PLC, HMI, integrasi sensor/aktuator, dan prinsip Industri 4.0.
     - **Industrial Control** (perorangan): instalasi panel kendali, PLC, HMI, inverter/VFD, *commissioning*, dan *troubleshooting* mesin industri.
     - **Electronics** (perorangan): desain rangkaian/PCB, sistem tertanam (*embedded*), dan analisis/perbaikan rangkaian.
     - **Autonomous Mobile Robotics** (relevan bila mendalami kendali gerak, encoder, PID, dan sensor navigasi).
   - Pemenang tingkat nasional berpeluang mengikuti seleksi pelatihan lanjutan menuju **WorldSkills ASEAN (ASC)** atau **WorldSkills Competition (WSC)** `[perlu dicek ulang batas usia, daftar bidang delegasi, dan kisi-kisi tahun berjalan di portal Puspresnas/BPTI]`.
2. **Technocorner (KMTETI FT UGM)**
   - Ajang nasional tahunan yang secara rutin menyelenggarakan cabang *IoT Development Competition* serta robotika; umumnya membuka kategori pelajar SMA/SMK maupun mahasiswa `[perlu dicek ulang kategori, tema, dan jadwal pendaftaran tiap tahun di situs resmi Technocorner]`.
3. **FIKSI (Festival Inovasi dan Kewirausahaan Siswa Indonesia — Puspresnas)**
   - Relevan bila Anda ingin menguji solusi IoT mekatronika dari sisi produk siap pakai dan nilai bisnis untuk UMKM/industri kecil `[perlu dicek ulang bidang lomba & juknis tahun berjalan]`.
4. **Kompetisi IoT / Robotika Nasional Kampus**
   - Himpunan Teknik Elektro, Mekatronika, dan Informatika di kampus besar (seperti UGM, ITS, ITB, UI, Telkom University, PENS, Polban) rutin mengadakan lomba inovasi IoT dan robotika tingkat nasional. Pantau kalender lomba tiap semester `[perlu dicek ulang nama ajang dan syarat peserta pelajar/umum tahun berjalan]`.

### 3.2 Bila Melanjutkan ke Politeknik / Universitas (D3/D4/S1)
1. **KMIPN (Kompetisi Mahasiswa Informatika Politeknik Nasional):** Ajang nasional khusus mahasiswa politeknik/vokasi yang memiliki cabang resmi **Internet of Things (IoT)** `[perlu dicek ulang tuan rumah dan juknis tahunan]`.
2. **KRI (Kontes Robot Indonesia — Puspresnas):** Melatih ketangguhan mekatronika, aktuator, sensor, dan kontrol *real-time* di lapangan.
3. **GEMASTIK (BPTI / Puspresnas):** Ajang TIK terbesar tingkat mahasiswa; proyek IIoT mekatronika paling cocok masuk divisi *Smart Device / Embedded System* atau *Karya Tulis Ilmiah TIK* `[perlu dicek ulang nama divisi tahun berjalan]`.

### 3.3 Pola Menang di Lomba IIoT Mekatronika
Banyak tim gugur bukan karena kurang canggih, melainkan karena prototipe rapuh. Juri industri biasanya memberi nilai tinggi pada:
- **Masalah nyata dan terukur** (bukan "smart home lagi", melainkan mis. deteksi anomali motor bengkel, pemantauan kualitas air/tangki dengan 4–20 mA, atau penghitung produksi OEE).
- **Kerapian fisik dan keselamatan** (boks/enclosure rapi, kabel berlabel, E-stop nyata, catu daya terpisah).
- **Ketahanan demo** (tetap aman jika Wi-Fi venue penuh/putus, punya mode lokal + *hotspot* cadangan).
- **Data pengujian nyata** (grafik, akurasi dibanding alat ukur pembanding, analisis biaya/ROI sederhana).

---

## 4. Sertifikasi yang Relevan dan Nyata (Khusus Otomasi, Mekatronika, & IIoT)

Sertifikasi jaringan/IT umum (Cisco CCNA, MikroTik MTCNA, CompTIA Network+/Security+, sertifikat cloud dasar, serta catatan bahwa Microsoft AZ-220 sudah pensiun sejak 2023) sudah dibahas di [`../riset-iot-lengkap/07-aplikasi-tren-karier.md`](../riset-iot-lengkap/07-aplikasi-tren-karier.md) (Bab 5.4). Di bawah ini adalah jalur sertifikasi yang **spesifik memperkuat profil ahli IoT mekatronika**, diurutkan dari yang paling realistis diakses sejak SMK hingga tingkat senior.

| Tahap | Sertifikasi / Kredensial | Fokus Utama | Status & Catatan Praktis |
|---|---|---|---|
| **1. Mulai Sekarang (Gratis / Low-Cost)** | **Inductive University Credential** (`inductiveuniversity.com`) | SCADA modern (Ignition), OPC UA, MQTT/IIoT, SQL, Python *scripting*, alarm & historian | Kursus & *IU Credential* **gratis** dan sangat diakui di dunia SCADA/IIoT. Ujian formal *Ignition Core / Gold Certification* umumnya berbayar (kecuali lewat perusahaan integrator mitra) `[perlu dicek ulang biaya & syarat ujian terbaru]`. |
| **1. Mulai Sekarang (Gratis / Low-Cost)** | Pelatihan resmi vendor/ekosistem (mis. materi *e-learning* resmi **Omron**, **Siemens SCE**, dokumentasi **Espressif**, **HiveMQ MQTT**) | Pemahaman standar perangkat & protokol langsung dari pembuatnya | Nilainya ada pada penguasaan konsep standar industri, bukan sekadar piagam `[perlu dicek ulang ketersediaan kursus gratis terbaru]`. |
| **2. Legalitas Kerja Indonesia (Lulus SMK / Junior)** | **Sertifikasi Kompetensi BNSP berbasis SKKNI** melalui **LSP P1** (sekolah/kampus) atau **LSP P3** berlisensi | Pengakuan kompetensi kerja nasional (Otomasi Industri, Mekatronika, PLC/SCADA, atau IoT sesuai skema) | Berlogo Garuda dan relevan untuk melamar di pabrik/BUMN/SI di Indonesia. Pastikan LSP terverifikasi aktif di `bnsp.go.id` `[perlu dicek ulang skema tersedia, jenjang KKNI, dan biaya uji di LSP terdekat]`. |
| **3. Menengah (Vokasi / Praktisi Pabrik)** | **Siemens SMSCP** (*Siemens Mechatronic Systems Certification Program*) | Pemahaman sistem mekatronika menyeluruh (listrik, mekanik, pneumatik, PLC Siemens, *troubleshooting*) | Diakui secara internasional di pabrik multinasional; diselenggarakan melalui institusi/pusat pelatihan mitra resmi Siemens `[perlu dicek ulang daftar mitra resmi di Indonesia dan biaya]`. |
| **3. Menengah (Vokasi / Praktisi Pabrik)** | **Pelatihan / Sertifikasi Festo Didactic** | Pneumatik, *factory automation*, mekatronika, kendali gerak | Kuat di sektor manufaktur dan pendidikan vokasi di Indonesia `[perlu dicek ulang program & lembaga penyelenggara resmi]`. |
| **4. Senior / Spesialis (Target Jangka Panjang)** | **ISA** (*Certified Automation Professional* / jalur **ISA/IEC 62443** *Industrial Cybersecurity*) | Instrumentasi, otomasi proses, dan keamanan siber sistem kontrol industri | Standar global di sektor migas, petrokimia, energi, dan manufaktur besar. Memerlukan pengalaman kerja relevan dan biaya ujian internasional—jadikan target setelah 3–5 tahun bekerja `[perlu dicek ulang prasyarat terbaru]`. |

> **Prinsip memilih sertifikasi:** Jangan menghabiskan uang untuk sertifikat "webinar/pelatihan kilat" tanpa uji praktik atau tanpa pengakuan industri. Dalam dunia mekatronika-IIoT, **1 repositori capstone + 1 kredensial gratis Inductive University + 1 sertifikasi kompetensi BNSP/CCNA/MTCNA** jauh lebih kuat daripada puluhan sertifikat kehadiran.

---

## 5. Komunitas dan Jejaring Profesional di Indonesia

Nama besar di bidang teknik dibangun di tempat para praktisi berkumpul, bukan di ruang tertutup.

### 5.1 Ekosistem & Wadah Utama
- **ASIOTI (Asosiasi IoT Indonesia):** Asosiasi resmi pemangku kepentingan ekosistem IoT Indonesia (melibatkan penyedia perangkat keras/lunak, sistem integrator, akademisi, dan regulator). Pantau seminar, diskusi standar, dan ajang inovasi seperti *IoT Creation* `[perlu dicek ulang agenda & mekanisme keanggotaan/partisipasi tahun berjalan]`.
- **Komunitas Otomasi, PLC, & Embedded Indonesia:** Bergabunglah di komunitas praktisi PLC/SCADA Indonesia, komunitas ESP32/Arduino/IoT Indonesia (Telegram, Discord, Facebook, GitHub), serta jaringan alumni/pembina **LKS SMK Mekatronika & Industrial Control**.
- **LinkedIn (Kanal Profesional Utama di Indonesia):** Banyak manajer *maintenance*, *System Integrator* (SI), dan insinyur otomasi manufaktur di Indonesia aktif di LinkedIn. Mulai bangun profil sejak SMK/kuliah—jangan menunggu lulus.
- **Pameran & Seminar Industri:** Jika berkesempatan (mis. di Jakarta/Surabaya/Batam), hadiri pameran manufaktur, otomasi, dan elektrikal nasional untuk melihat langsung perangkat industri (PLC, VFD, sensor, gateway IIoT) dan berkenalan dengan tim *System Integrator* `[perlu dicek ulang jadwal pameran tahunan]`.

### 5.2 Cara Berkontribusi agar Cepat Diingat (Bukan Sekadar *Lurking*)
1. **Jawab pertanyaan dengan bukti teknis:** Saat ada pemula bingung soal MAX485 gagal baca Modbus atau ESP32 *reset* saat menggerakkan relay/motor, jawab dengan penjelasan singkat + rujukan datasheet/skema.
2. **Bagikan catatan lapangan (*field notes*):** Praktisi senior menyukai anak muda yang jujur menceritakan eksperimen nyata lengkap dengan alat ukur (multimeter/osilograf/log serial).
3. **Berdiskusi sopan dengan senior:** Berikan komentar teknis yang bermutu pada tulisan praktisi otomasi di LinkedIn—itu jauh lebih efektif membangun relasi daripada mengirim pesan dingin "minta loker".

---

## 6. Strategi Konten dan Mengajar: Jalan Menjadi Rujukan

Di Indonesia, dokumentasi **IIoT mekatronika berbahasa Indonesia yang benar secara teknis dan aman secara kelistrikan** masih sangat jarang. Ini celah terbesar Anda untuk cepat dikenal.

### 6.1 Empat Format Konten Berdampak Tinggi
1. **Jobsheet & Modul Praktik Terbuka (Kekuatan Utama Anda):** Lanjutkan pola repo ini—jobsheet rapi dengan skema, tabel pin, peringatan keselamatan, kode teruji, dan *troubleshooting*. Guru dan siswa SMK se-Indonesia sangat membutuhkan materi siap pakai seperti ini.
2. **Artikel Bedah Teknis (*Build Log*):** Tulis 1–2 artikel per bulan (di LinkedIn, blog/GitHub Pages, atau Medium) tentang masalah spesifik yang sering menjebak orang, misalnya:
   - *"Cara Menghubungkan PLC Omron CP1E Tanpa Ethernet ke MQTT + Node-RED dengan Isolasi Optocoupler"*
   - *"Kenapa Resistor Shunt 250 Ω Berbahaya untuk ADS1115 3,3 V pada Sensor 4–20 mA"*
   - *"Kenapa E-Stop di Node-RED Tidak Cukup: Merancang Fail-Safe Hardware pada Stepper"*
3. **Video Demo & Troubleshooting Singkat (YouTube / Shorts / Reels):**
   - **Video pendek (45–90 detik):** tunjukkan hasil alat bekerja + layar dashboard + 1 insight teknis utama; arahkan link ke GitHub.
   - **Video mendalam (5–12 menit di YouTube):** bedah skema, pengukuran multimeter, dan penyebab umum kegagalan—jauh lebih bernilai daripada sekadar membaca kode baris demi baris.
4. **Mengajar & Mentoring:**
   - Mulai dari lingkungan terdekat: jadi tutor sebaya di bengkel SMK, bantu melatih adik kelas untuk LKS, isi sesi berbagi di ekstrakurikuler/komunitas lokal, atau susun pelatihan singkat untuk sekolah/UMKM.
   - Mengajar memaksa Anda memahami celah pengetahuan sendiri dan secara alami membangun reputasi sebagai narasumber.

### 6.2 Etika Teknis dalam Berkonten
- **Keselamatan tidak boleh ditawar:** Selalu tampilkan peringatan tegangan 220 VAC/24 VDC, isolasi, dan bahaya mekanik di setiap tutorial.
- **Jangan menyembunyikan batas sistem:** Jika memakai MPU6050 untuk getaran, jelaskan jujur batas bandwidth-nya; jika memakai simulator, sebutkan bahwa itu simulasi. Kejujuran teknis justru membuat para insinyur senior menghormati Anda.

---

## 7. Jalur Karier Spesifik Mekatronika–IIoT di Indonesia

Sebagai pelengkap jalur kerja & pendidikan lanjutan di [`../riset-iot-lengkap/07-aplikasi-tren-karier.md`](../riset-iot-lengkap/07-aplikasi-tren-karier.md) (Bab 5.1–5.2), ada **tiga lintasan karier utama** bagi spesialis IoT mekatronika di Indonesia:

### Jalur A — Industri Manufaktur / Pabrik (Otomotif, F&B, FMCG, Farmasi, Kemasan)
- **Tangga posisi:** Teknisi Maintenance / Elektrik / Otomasi → *Automation / PLC Technician* → *IIoT / Digital Manufacturing Engineer* → *OT–IT Lead / Automation Specialist*.
- **Kekuatan Anda:** Masuk lewat keterampilan panel, sensor, motor, dan PLC, lalu menonjol karena mampu membangun proyek *continuous improvement* (monitoring downtime/OEE, arus, suhu, getaran mesin) tanpa mengganggu rangkaian keselamatan pabrik.

### Jalur B — *System Integrator* (SI) & *Panel Maker* (Jalur Belajar Tercepat)
- **Tangga posisi:** *Junior Automation / IoT Technician* → *Field Commissioning Engineer* (PLC + HMI + SCADA + Gateway IIoT) → *Automation / IIoT Solution Architect*.
- **Kenapa menarik:** Dalam 2–3 tahun di perusahaan SI, Anda menangani beragam merek PLC, sensor, VFD, dan pabrik berbeda—pengalaman lapangan melonjak jauh lebih cepat dibanding menetap di satu lini mesin.

### Jalur C — Jasa Retrofitting, Trainer Edukasi, & Produk Mandiri
- **Ruang peluang di Indonesia:**
  - Pembuatan modul trainer dan jobsheet praktikum IIoT–mekatronika untuk SMK/balai pelatihan/politeknik.
  - Jasa *retrofitting* pemantauan mesin untuk pabrik menengah/UKM (pemantauan energi, suhu proses, penghitung produksi, alarm *downtime*) secara non-invasif (hanya-baca / terisolasi).
  - Instruktur/narasumber praktikum otomasi dan IIoT.
- **Prasyarat mutlak:** Bangun dulu jam terbang teknis dan standar keselamatan melalui proyek teruji atau pengalaman kerja/magang di Jalur A/B sebelum menjual jasa ke klien industri.

> **Catatan tentang kompensasi:** Kisaran gaji di Indonesia sangat dipengaruhi wilayah (UMR/UMK), skala industri (UKM vs multinasional/migas), jenjang pendidikan, dan portofolio praktik. Selalu cek acuan pasar terbaru langsung di portal lowongan kerja Indonesia (LinkedIn Jobs, JobStreet, Glints, Kalibrr) `[perlu dicek ulang sesuai wilayah dan tahun berjalan]`.

---

## 8. Perkiraan Target 12 Bulan (Membangun Reputasi & Karier)

Rencana di bawah ini berfokus pada **milestone publikasi, validasi, dan karier** yang berjalan paralel dengan kurikulum teknis di [`00-roadmap-raja-iot.md`](00-roadmap-raja-iot.md). Urutan publikasinya mengikuti tingkat di roadmap dan sengaja tertinggal sekitar satu periode dari jadwal pengerjaan, karena Anda hanya memamerkan proyek yang sudah selesai diuji. Sesuaikan tempo dengan jadwal sekolah/kuliah/kerja Anda.

| Periode | Target Portofolio & Konten | Target Validasi (Lomba / Sertifikasi) | Target Jejaring & Karier |
|---|---|---|---|
| **Bulan 1–3** *(Fondasi Publik)* | Rapikan profil GitHub & LinkedIn. Unggah hasil JS01–JS12 (foto + tabel pengamatan) dan dashboard MQTT/Node-RED tingkat 2 sebagai bukti fondasi. Tulis 2 artikel *build log* pertama. | Mulai belajar **Inductive University** (target 30–50% progres). Petakan syarat & jadwal lomba target tahun ini (LKS / lomba IoT nasional). | Gabung 2–3 komunitas aktif (otomasi/PLC/ESP32/IoT Indonesia); mulai rutin berdiskusi dan membantu *troubleshooting* pemula. |
| **Bulan 4–6** *(Pembuktian Teknis)* | Publikasikan sistem pemantau bengkel 7 hari (Grafana), lalu JS-M01 dan JS-M02 lengkap dengan bukti pengukuran. Terbitkan 3–4 tulisan teknis (LinkedIn/blog/YouTube). | Ikuti **1 ajang lomba** sesuai status (seleksi LKS tingkat daerah/provinsi, Technocorner, atau kompetisi IoT nasional) `[cek jadwal tahunan]`. | Mulai mengajar skala kecil (tutor sebaya di SMK / asisten lab / berbagi materi di ekskul atau grup komunitas). |
| **Bulan 7–9** *(Proyek Flagship & Pengakuan)* | Publikasikan JS-M03 dan JS-M04 dengan video demo 60–90 detik (uji e-stop, grafik PID) dan dokumentasi jembatan PLC `iot-cp1e-e20-esp32/`. Mulai **Capstone Mini-SCADA** versi simulator. | Selesaikan **Inductive University Credential** (100%). Daftar/ikuti uji kompetensi **BNSP (LSP)** sesuai skema yang tersedia `[cek jadwal LSP]`. | Ambil pengalaman nyata: PKL/magang di pabrik atau *System Integrator*, atau proyek mini *retrofit* terukur di bengkel sekolah/UKM lokal. |
| **Bulan 10–12** *(Eksposur & Lompatan Karier)* | Rilis **Capstone Mini-SCADA** (`v1.0.0`) dengan hardware asli, JS-M05 (spektrum FFT), dan node CP1E; jadikan *pinned repo* #1 dengan video demo 3–5 menit. Total ≥6 proyek/modul teruji dan ≥8–10 konten teknis sepanjang tahun. | Ikuti lomba lanjutan / pamerkan Capstone di forum komunitas, pameran sekolah/kampus, atau ajang inovasi nasional. | Kerjakan **proyek klien nyata** pertama (tingkat 5 di roadmap) dan minta testimoni. Susun CV berbasis bukti angka & tautan GitHub; eksekusi langkah karier berikutnya (lamar posisi junior SI/otomasi, daftar D3/D4/S1 vokasi, atau mulai proyek jasa/trainer pertama). |

### Checklist Keberhasilan di Akhir Bulan ke-12
Anda sudah berada di jalur kuat menuju reputasi ahli IoT mekatronika Indonesia apabila pada akhir bulan ke-12 Anda memiliki:
- [ ] Profil GitHub rapi dengan minimal **3 repositori unggulan** (PLC bridge, seri M01–M05, dan Capstone Mini-SCADA) yang punya skema, data uji, dan dokumentasi keselamatan.
- [ ] Minimal **3–5 video demo nyata** yang memperlihatkan perangkat fisik dan dashboard bekerja bersamaan.
- [ ] Minimal **1 kredensial terverifikasi** (mis. *Inductive University Credential* dan/atau sertifikat kompetensi BNSP/CCNA/MTCNA).
- [ ] Minimal **1 pengalaman validasi luar kelas** (lomba tingkat daerah/nasional, magang/PKL di industri/SI, atau proyek *retrofit* nyata).
- [ ] Jejak kontribusi nyata di komunitas (tulisan teknis, jawaban *troubleshooting*, atau sesi berbagi/mengajar) sehingga nama Anda mulai muncul saat orang mencari topik IoT mekatronika berbahasa Indonesia.

---

## Ringkasan Hal yang Perlu Dicek Ulang Sebelum Eksekusi

- **Lomba (LKS / Technocorner / FIKSI / KMIPN / KRI / GEMASTIK):** jadwal pendaftaran, batas usia, cabang/kategori aktif, dan dokumen deskripsi teknis/juknis tahun berjalan di portal resmi Puspresnas/BPTI dan penyelenggara kampus.
- **Sertifikasi BNSP:** daftar LSP aktif, skema SKKNI otomasi/mekatronika/IoT yang dibuka, tempat uji kompetensi (TUK), dan biaya uji di `bnsp.go.id`.
- **Sertifikasi Internasional (Ignition Core/Gold, Siemens SMSCP, Festo, ISA):** kebijakan biaya ujian, prasyarat pengalaman kerja, dan daftar mitra pelatihan resmi di Indonesia.
- **Komunitas & Acara (ASIOTI, pameran industri):** agenda tahunan, syarat keanggotaan/partisipasi, dan kalender pameran manufaktur/otomasi Indonesia.
- **Standar Gaji & Lowongan:** kisaran gaji dan kualifikasi terbaru di wilayah target melalui portal kerja Indonesia.
