# Review Teknis Independen — Wakil Ketua (Antigravity)

Review terhadap `README.md`, bab `01`–`14`, dan 10 diagram di `gambar/`. Secara keseluruhan draf ini terstruktur rapi, jujur soal status NRND dan keterbatasan ESP8266, serta urutan 30 pin fisik NodeMCU V2 di `03-pinout-nodemcu.svg` sudah akurat. Namun ada sejumlah isu **keselamatan listrik**, **cacat skematik SVG**, dan **kesalahan/celah teknis** yang perlu diperbaiki sebelum terbit.

Temuan diurutkan dari yang paling kritis.

---

## 1. Prioritas Kritis — Keselamatan Listrik & Risiko Kerusakan Hardware

### 1.1 Peringatan keselamatan 220 VAC & industri kurang tegas (Bab 04, Bab 13)
- **Bab 04 (`04-pin-kelistrikan.md`)**: Tidak ada peringatan 220 VAC di teks markdown (hanya satu baris kecil di kaki `08-menggerakkan-beban.svg`).
- **Bab 13 (`13-ide-proyek.md`)**: Beberapa proyek bertegangan mematikan tidak diberi penanda bahaya:
  - **#9 (PZEM-004T)**: Sisi tegangan PCB tersambung **langsung ke 220 VAC tanpa trafo isolasi** (risiko sengatan fatal jika PCB disentuh saat hidup), dan UART-nya 5 V (butuh level shifting/resistor ke RX ESP).
  - **#7 (Tandon air + pompa)**: Kombinasi **air + 220 VAC** dan beban induktif besar; modul relay 10 A murah tidak aman langsung untuk pompa air (kontak mudah lengket/busur api).
  - **#26 (Inkubator + SSR)**: Mode gagal SSR umumnya *fail-closed* (nyala terus) dan perlu *heatsink*; wajib ada *thermal fuse* atau thermostat mekanis **seri** pemutus pemanas untuk mencegah kebakaran.
  - **#29 (Panel listrik)** & **#30 (Kontaktor)**: Risiko 220/380 VAC dan *arc flash*. Di #30, koil kontaktor industri sering **220 VAC**—jika dihubungkan ke rangkaian optocoupler 24 VDC Bab 04 akan rusak/meledak.
- **Usulan perbaikan**:
  - Tambahkan kotak peringatan 220 VAC di teks Bab 04: wajib putus kabel **Fasa (L)** bukan Netral, wajib sekering (*fuse*), kotak tertutup (*enclosure*) karena jalur tembaga 220 VAC di belakang PCB modul relay murah terbuka telanjang, derating beban induktif + *snubber* RC/MOV atau kontaktor.
  - Beri penanda `⚡ 220 VAC` di tabel Bab 13 (#1, #7, #9, #11, #21, #26, #29, #30). Di #30 tegaskan: ambil sinyal dari **kontak bantu kering (NO/NC)** kontaktor dengan catu 24 VDC terpisah, bukan dari koil 220 VAC. Di #7 tambahkan ELCB/RCCB dan kotak IP65.

### 1.2 Risiko baterai litium & kontradiksi regulator di Bab 08 (`08-daya-baterai.md`)
- **Panel surya + TP4056 + 18650**:
  1. Tanpa *load sharing*, beban ESP yang menarik arus saat pengisian mencegah *charge termination* TP4056 (1/10 arus charge) → risiko *overcharge / thermal runaway*.
  2. Panel surya "6 V" memiliki $V_{OC}$ hingga 7–8 V di terik matahari, melampaui batas aman input TP4056 (5,5–6 V disarankan, 8 V absolut).
  3. Kotak luar ruang di iklim tropis mudah melebihi 45 °C (batas aman pengisian Li-ion); LiFePO4 jauh lebih aman untuk luar ruang panas.
  4. Tidak dibedakan modul TP4056 **berproteksi (DW01A + FS8205A)** vs tanpa proteksi; beban wajib ke `OUT+/OUT-`, bukan `B+/B-`.
- **LiFePO4 "bisa langsung"**: Tegangan pengisian penuh LiFePO4 mencapai **3,65 V** (melampaui batas absolut 3,6 V datasheet ESP8266). Berbahaya bila diisi saat tersambung ke ESP, dan tetap perlu proteksi *over-discharge* (<2,5 V) serta sekering.
- **Kontradiksi arus regulator (`HT7333` / `MCP1700` vs syarat 500 mA di Bab 02)**: Keduanya hanya memiliki arus keluaran maksimum **250 mA**, sementara Bab 02 mewajibkan **≥500 mA** untuk puncak TX WiFi (~300–400 mA). Tanpa kapasitor *bulk* 470–1000 µF di output, ESP mudah *brownout reset*.
- **Usulan perbaikan**:
  - Tambahkan peringatan *load sharing*, $V_{OC}$ panel surya (pakai panel 5 V atau *buck converter* 5 V), suhu ruang luar, dan modul TP4056 versi DW01A (`OUT+/OUT-`).
  - Pada baris LiFePO4, beri catatan: jangan diisi saat terpasang ke ESP dan tambahkan proteksi *under-voltage*.
  - Ganti atau lengkapi rekomendasi regulator ke **ME6211** (500 mA) / **AP2112K-3.3** (600 mA), atau beri catatan wajib kapasitor *bulk* 470–1000 µF jika memakai HT7333/MCP1700. Ingatkan juga agar tidak memakai AMS1117 pada 18650 (dropout ~1,2 V terlalu besar).

### 1.3 Kontradiksi skematik vs kode dan jebakan relay 5 V di `08-menggerakkan-beban.svg` & Bab 04
- **Kontradiksi aktif HIGH vs aktif LOW**: Rangkaian transistor NPN di `08-menggerakkan-beban.svg` bersifat **aktif HIGH** (`HIGH` = relay hidup), tetapi kode tepat di bawahnya di Bab 04 memakai logika **aktif LOW** (`digitalWrite(PIN_RELAY, HIGH)` = mati). Pembaca yang merakit sesuai gambar dan menyalin kode bab 04 justru membuat relay menyala saat boot.
- **Klaim keliru di kotak kuning SVG**: *"Modul relay jadi sudah berisi rangkaian ini."* Faktanya, mayoritas modul relay 5 V biru di pasaran memakai **optocoupler aktif-LOW yang ditarik ke 5 V**; pada GPIO 3,3 V, selisih 1,7 V sering membuat relay gagal mati atau memberi tegangan bocor >3,6 V ke GPIO.
- **Resistor basis `1 kΩ` kurang jenuh untuk motor/solenoid**: Dengan 3,3 V, $I_B \approx (3{,}3 - 0{,}7)/1\text{ k}\Omega = 2{,}6\text{ mA}$. Untuk koil relay 70 mA cukup mepet (lebih ideal `470 Ω`, $I_B \approx 5{,}5\text{ mA}$), dan **tidak cukup menjenuhkan 2N2222** untuk motor DC/solenoid yang disebut di judul SVG → transistor panas. Juga tidak ada resistor *pull-down* basis/gate (10 kΩ) agar beban tidak aktif saat pin mengambang ketika boot.
- **Dioda `1N4007`** (arah flyback sudah **benar**: katoda ke `+5 V`, anoda ke kolektor): cocok untuk relay/solenoid ON-OFF, tetapi terlalu lambat untuk **PWM motor DC** (butuh Schottky/fast-recovery seperti 1N5819/UF4007).
- **Skematik tidak menggambar jalur GND dari `+5 V` dan `GPIO (D1)`** (hanya ditulis di teks). Ada pula elemen kosong `<polyline points="495,155 495,155"/>`.
- **Usulan perbaikan**:
  - Pisahkan penjelasan **rangkaian NPN (aktif HIGH)** vs **modul relay jadi (umumnya aktif LOW)** di Bab 04 dan SVG.
  - Tambahkan peringatan jebakan modul relay 5 V (pakai modul relay 3,3 V, pisahkan jumper `JD-VCC` dengan `VCC` kontrol ke 3,3 V, atau pakai driver transistor seperti skematik).
  - Ubah resistor basis ke `470 Ω`, tambah *pull-down* 10 kΩ di basis, gambar garis GND bersama antara blok ESP dan catu 5 V, dan batasi catatan `1N4007` untuk switching non-PWM.

### 1.4 Cacat skematik & proteksi pada `07-level-tegangan.svg` (Optocoupler 24 V & Pembagi 5 V)
- **Sisi B — Optocoupler PC817 (24 V)**:
  1. **Tanpa dioda proteksi polaritas terbalik**: Batas tegangan balik ($V_R$) LED internal PC817 hanya **6 V**. Salah pasang polaritas 24 V atau lonjakan negatif kabel industri langsung merusak PC817.
  2. **Simbol fototransistor tidak memiliki panah emiter maupun label C/E (pin 4 / pin 3)**: Berisiko dipasang terbalik oleh pemula.
  3. **Titik sambung (*junction dot*) yatim** di `(860,160)` tanpa cabang kabel, dan **tidak ada resistor pull-up eksternal** (mengandalkan `INPUT_PULLUP` internal ~50 kΩ gagal jika dipasang di D0 atau D8, serta rentan EMI di lingkungan 24 V).
  4. **Disipasi resistor `2,2 kΩ`**: Pada 24–28 V industri, daya mencapai 0,24–0,33 W. Nilai `0,5 W` di SVG sudah tepat, tetapi wajib ditegaskan di Bab 04 agar tidak diganti 0,25 W; atau lebih dingin memakai **`4,7 kΩ` (0,25 W)** → $I_F \approx 4{,}9\text{ mA}$, $P \approx 0{,}11\text{ W}$, masih memadai untuk CTR minimum 50% PC817.
  5. **Isolasi ground belum diperingatkan di gambar**: Wajib ada tulisan eksplisit bahwa `0 V sisi 24 V` **JANGAN disatukan** dengan `GND` ESP.
- **Sisi A — Pembagi tegangan 5 V**:
  1. **GND sensor 5 V tidak digambar tersambung ke GND ESP** (kesalahan paling umum pemula).
  2. Dengan `1 kΩ + 2 kΩ`, pada suplai USB 5,25 V dan toleransi resistor ±5% (*worst case*), $V_{out}$ mencapai **3,61 V** (tepat melewati batas 3,6 V) dan `2 kΩ` bukan nilai E12 umum di lab sekolah.
- **Usulan perbaikan**:
  - Sisi B: Tambahkan dioda anti-paralel `1N4148`/`1N4007` pada LED PC817, gambar panah emiter + label `C (4)` & `E (3)`, pasang resistor pull-up eksternal `10 kΩ` ke `3,3 V` di titik `(860,160)` (sekaligus memperbaiki *junction dot*), dan beri label merah "JANGAN SATUKAN 0 V 24 V DENGAN GND ESP". Pertimbangkan `4,7 kΩ` atau tekankan wajib `0,5 W` untuk `2,2 kΩ`.
  - Sisi A: Gambar jalur GND bersama dari kotak `Sensor 5 V` ke simbol `GND`. Pertimbangkan ganti `2 kΩ` ke `1,8 kΩ` (E12 umum, $V_{out} = 3{,}21\text{ V}$, aman hingga USB 5,25 V ±5%).

### 1.5 Kesalahan teknis faktual di Bab 05 (`05-kemampuan-periferal.md`) & Bab 02
- **PWM di `GPIO 0–16` (SALAH)**: Di tabel Bab 05 tertulis `PWM | GPIO 0–16 (yang tersedia)`. Pada ESP8266 Arduino Core, **`GPIO16 (D0)` tidak mendukung PWM (`analogWrite`)** karena berada di domain RTC; PWM hanya tersedia pada **GPIO0–GPIO15**.
- **ADC `0–3,3 V` dan rumus `mentah * 3.3 / 1023.0` (KURANG AKURAT)**: Pembagi tegangan standar papan NodeMCU/D1 mini adalah **220 kΩ + 100 kΩ** → rentang penuh sebenarnya **0–3,2 V** (bacaan mentok 1023 sejak 3,2 V, galat sistematis ~3%). Selain itu, `ESP.getVcc()` mengembalikan **milivolt** (perlu `/ 1000.0`) dan sedikit terpengaruh resistor 100 kΩ yang tetap tersambung ke pin A0 di papan NodeMCU/D1 mini.
- **RTC memory "bertahan saat Deep sleep, reset" (TERLALU BERANI)**: Hanya dijamin saat bangun *deep sleep* dan *soft reset*; tidak dijamin pada *hard reset* (tombol RST) atau *power cycle*. Wajib divalidasi dengan *magic number* + CRC.
- **Usulan perbaikan**: Koreksi rentang PWM menjadi `GPIO 0–15 (yang tersedia, tidak termasuk D0/GPIO16)`; jelaskan rentang 0–3,2 V (pembagi 220k/100k) dan satuan mV pada `ESP.getVcc()`; tambahkan catatan validasi CRC untuk RTC memory.

---

## 2. Prioritas Penting — Celah Diagram Utama & Klaim Berisiko Membingungkan

### 2.1 `04-mode-boot.svg`, Bab 04, dan Bab 11 menghilangkan kasus `GPIO2 (D4) = LOW`
- **Masalah**: Diagram `04-mode-boot.svg` dan tabel Bab 04 hanya menampilkan 3 kondisi (`15=L 0=H 2=H`, `15=L 0=L 2=H`, dan `15=H`). Jika **`GPIO2 (D4) = LOW`** saat boot, ESP8266 **gagal boot** (`boot mode (0,x)` atau `(2,x)`—tidak masuk mode normal maupun UART). Ini kontradiktif dengan catatan kaki SVG sendiri yang menyebut D4 penyebab gagal boot. Tabel `boot mode` di Bab 11 juga tidak memuat angka `0` dan `2`.
- **Usulan perbaikan**: Tambahkan cabang ke-4 di `04-mode-boot.svg` (dan baris baru di tabel Bab 04 serta Bab 11): `15=LOW, 2=LOW` → **Gagal boot** (`boot mode 0` atau `2`).

### 2.2 `03-pinout-nodemcu.svg` & Bab 03 — Jebakan LoLin V3 (`G`/`VU`), WeMos D1 R1 vs R2, dan `Vin`
- **Pinout fisik NodeMCU V2 (Amica)**: Semua 30 posisi pin, pemetaan GPIO (termasuk SD0–SD3/CLK/CMD = GPIO6–11), dan posisi tombol `RST`/`FLASH` di `03-pinout-nodemcu.svg` sudah **benar**.
- **Celah penting**:
  1. **LoLin V3 (`foto-modul-a.jpg`)**: Dua pin `RSV` (pin ke-2 dan ke-3 kiri dari atas) pada LoLin V3 adalah **`G` (GND)** dan **`VU` (5 V langsung dari USB!)**. Di SVG keduanya dilabeli `RSV - tidak dipakai` (dan Bab 03 hanya menyebut `VU`, tidak menyebut `G`). Risiko korslet/5 V masuk ke rangkaian jika pembaca memakai papan LoLin V3.
  2. **Foto `foto-wemos-d1.jpg` (Bab 03) adalah WeMos D1 R1**, yang pemetaan pin `D*`-nya berbeda dari **WeMos D1 R2 & mini** (yang disuruh pilih di Bab 07) dan memiliki **switching buck converter** di DC jack (bisa menerima 7–12 V, kontras dengan larangan "`Vin` bukan untuk 12 V" di Bab 03 yang berlaku untuk NodeMCU/D1 mini berregulator linier).
  3. Di `03-pinout-nodemcu.svg`, `TX (GPIO1)` berwarna kuning (sementara di tabel Bab 04 input `❌`) dan belum mencantumkan "mengeluarkan data saat boot, jangan ditarik LOW saat boot"; `D8` kurang catatan pull-down bawaan; `D0` kurang catatan tanpa `INPUT_PULLUP`.
- **Usulan perbaikan**: Tambahkan catatan kecil di `03-pinout-nodemcu.svg` pada dua pin `RSV`: `(LoLin V3: GND)` dan `(LoLin V3: VU = 5V USB)`, lengkapi catatan `D0`, `D8`, `TX`. Di Bab 03 bedakan WeMos D1 R1 vs R2 serta bedakan `Vin` NodeMCU/D1 mini (linier, 5 V) vs DC jack WeMos D1 (switching).

### 2.3 `09-siklus-deep-sleep.svg` & Bab 08 — Jebakan `WAKE_RF_DISABLED` & hitungan arus tidur
- **Masalah**: Kotak *"Baca sensor (WiFi masih mati)"* di `09-siklus-deep-sleep.svg` akan gagal di praktik bila hanya memakai `ESP.deepSleep(us)` biasa, karena bawaannya radio WiFi langsung menyala saat bangun (~70 mA). Harus dijelaskan penggunaan **`WAKE_RF_DISABLED`** + `WiFi.forceSleepWake()`.
- **Akurasi angka**: Hitungan *"Chip polos + regulator hemat: ... + 0,02 = 0,287 mA"* hanya memakai arus tidur chip murni (20 µA) tanpa arus diam regulator/sensor/pull-up (realistis 25–40 µA), dan tidak mengalikan arus tidur dengan `897/900` seperti rumus Bab 08 (NodeMCU: 8,24 mA bukan 8,27 mA—selisih kecil namun sebaiknya konsisten dengan rumus).
- **Usulan perbaikan**: Tambahkan catatan `WAKE_RF_DISABLED` di Bab 08 dan catatan kecil di SVG; selaraskan angka `× 897/900` dan realistiskan arus tidur chip+regulator (~30 µA).

### 2.4 Klaim/komponen yang kurang akurat di Bab 06, 07, 09, 13
- **Bab 09 (`CD4051`)**: IC CMOS `CD4051` bekerja buruk ($R_{ON}$ sangat tinggi) pada catu 3,3 V. **Usulan**: Ganti ke **`74HC4051`** (optimal pada 2–6 V).
- **Bab 07 (`ESP Exception Decoder` & `Exception (0)`)**: Plugin *ESP Exception Decoder* klasik tidak kompatibel dengan Arduino IDE 2.x (perlu ekstensi VSIX IDE 2.x atau `addr2line`/PlatformIO). Selain itu, ISR tanpa `IRAM_ATTR` pada core 3.x paling sering memunculkan pesan eksplisit **`ISR not in IRAM!`**.
- **Bab 06 (`setBufferSizes` & risiko OTA)**: Banyak server publik (GitHub/Google/Cloudflare) tidak mendukung MFLN—harus cek dulu dengan `probeMaxFragmentLength()`. Di bagian OTA (dan `06-peta-flash-ota.svg` langkah 4), tegaskan **jangan memutus listrik saat fase salin `eboot`**, karena bisa *brick* hingga di-flash ulang via USB.
- **Bab 13 (sensor 5 V & beban RAM)**: Proyek **#10 (YF-S201)** menghasilkan pulsa 5 V (butuh pembagi tegangan); **#14 (MH-Z19)** dan **#25 (SDS011)** butuh catu 5 V. Proyek **#12 (Google Sheets HTTPS + redirect 302)** dan **#38 (Radio internet)** sangat mepet RAM ESP8266 (radio internet praktis hanya jalan di stream HTTP, bukan HTTPS).

---

## 3. Prioritas Sedang & Minor — Diagram Lain & Konsistensi Dokumen

- **`02-blok-diagram.svg`**: Panah `Flash SPI` mengarah langsung ke blok **`SRAM`**—secara arsitektur keliru (seharusnya ke bus SPI0/Cache/Periferal). Di blok `Periferal`, `UART x2` perlu catatan `(1 penuh + 1 TX)`, dan `PWM & I2C (software)` sebaiknya tidak ditaruh di kotak periferal hardware tanpa penjelasan dijalankan CPU. Di Bab 02, jelaskan juga beda daya pancar maks (+20 dBm) vs kondisi uji arus datasheet (+17 dBm) agar pembaca tidak mengira salah ketik.
- **`05-arsitektur-iot.svg`**: Panah langsung dari `Broker MQTT (Mosquitto)` ke `InfluxDB` dan `Telegram` menyesatkan; Mosquitto tidak menulis ke database atau mengirim Telegram sendiri tanpa klien perantara (mis. Node-RED/Telegraf).
- **`10-pilih-esp.svg`**: Pertanyaan ke-5 tidak memiliki cabang **"tidak"** (padahal Bab 12 menyarankan ESP32-C3 bila membeli papan baru). Juga catatan kecil: ESP32-S3 tidak memiliki Bluetooth Classic (hanya BLE).
- **`01-linimasa.svg`**: Tertulis `Des 2013` sedangkan Bab 01 menulis "akhir 2013"—samakan menjadi `Akhir 2013` bila tanggal bulan tidak terverifikasi eksplisit.
- **Tautan & aset**:
  - `README.md` menautkan ke `pdf/Ensiklopedia-ESP8266.pdf` yang **belum ada** di repositori.
  - Tautan ke folder saudara (`../jobsheet-esp8266-smk/...`, `../iot-cp1e-e20-esp32/...`, `../riset-iot-lengkap/...`) akan putus jika folder ensiklopedia didistribusikan mandiri.
  - `gambar/foto-esp01-breadboard.jpg` tercantum di kredit Bab 14 tetapi belum digunakan di bab mana pun.
- **Bab 03/04**: Tambahkan peringatan singkat **jangan menyuplai `3V3` atau `Vin` eksternal bersamaan dengan kabel USB** (risiko mengadu regulator / merusak port USB) dan batas arus total pin `3V3` papan.

---

## 4. Topik Penting ESP8266 yang Belum Ada

1. **Rangkaian minimum sistem modul polos (ESP-01 & ESP-12F) + cara flash via USB-to-TTL 3,3 V**: Bab 03 dan 08 menyarankan modul polos, tetapi belum ada skema pull-up/pull-down wajib (`EN`, `RST`, `GPIO0`, `GPIO2`, `GPIO15`) dan prosedur unggah dengan adaptor serial 3,3 V.
2. **Detail teknis Deep Sleep praktis**: Penggunaan `WAKE_RF_DISABLED` + `WiFi.forceSleepWake()`, menghubungkan `D0`–`RST` lewat **resistor 470 Ω atau dioda Schottky** agar tidak perlu cabut-pasang jumper saat unggah kode, serta contoh singkat `WiFi.begin(ssid, pass, ch, bssid)` + validasi CRC RTC memory.
3. **Panduan khusus modul relay 5 V aktif-LOW (jumper JD-VCC) pada logika 3,3 V**: Masalah lapangan paling umum di SMK.
4. **Mengunggah berkas LittleFS di Arduino IDE 2.x**: Bab 05 & 07 membahas LittleFS tetapi belum menjelaskan cara unggah folder `data/` (terutama karena plugin IDE 1.8 tidak berjalan di IDE 2.x).
5. **Pinout singkat D1 mini & perbedaannya dengan NodeMCU / WeMos D1 R1**: Karena D1 mini sering dipilih untuk proyek ringkas.
6. **Antarmuka serial 5 V ↔ 3,3 V (ESP8266 ↔ Arduino Uno) dan RS-485 (`MAX3485` 3,3 V + pin DE/RE)**: Sangat relevan untuk proyek SMK & industri (Bab 13 #33).
7. **Penjelasan `millis()` rollover (49,7 hari) dan konfigurasi zona waktu POSIX (`configTime`) untuk WIB/WITA/WIT**: Melengkapi Bab 07 dan proyek jam/jadwal NTP.
