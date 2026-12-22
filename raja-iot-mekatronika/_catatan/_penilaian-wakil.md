# Penilaian Wakil Ketua terhadap `_rencana.md`

Penilai: Antigravity (wakil ketua) · Tanggal: 22 Desember 2026

Penilaian ini berfokus pada kelayakan tafsiran, celah materi mekatronika, risiko teknis nyata pada tiap jobsheet/capstone (yang perlu segera dikoreksi ke anggota), aturan pin ESP32, dan aspek keselamatan.

---

## 1. Evaluasi Tafsiran & Struktur Umum

### Kekuatan
- **Tafsiran tepat sasaran:** Memposisikan "Raja IoT mekatronika" pada **IIoT khas mekatronika** (protokol lapangan, instrumentasi analog, kendali gerak/PID, condition monitoring, SCADA, + reputasi) sangat relevan dan membedakan user dari sekadar penghobi *smart home*.
- **Tidak duplikatif:** Memanfaatkan materi yang sudah ada di repo (`jobsheet-esp8266-smk`, `Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`, `iot-cp1e-e20-esp32/`, `riset-iot-lengkap/`).
- **Pembagian file bersih:** Tidak ada tabrakan file antar 8 agen.

### Catatan & Celah Penting
1. **Belum ada kesepakatan kontrak topik MQTT & payload JSON bersama** antara Kimi-1..5 dan Qoder. Jika masing-masing mengarang topik sendiri, JS-M01..M05 tidak akan menyatu secara alami ke `capstone-mini-scada/`.
   - *Usulan cepat:* Tetapkan konvensi Unified Namespace mini, misalnya `pabrik/<area>/<perangkat>/{telemetry,state,cmd,alarm,status}` dengan payload JSON seragam (minimal `ts`/`uptime_ms`, `value`, `unit`, `quality`/`fault`) serta topik LWT `.../status` (`online`/`offline`, retained).
2. **Integrasi PLC CP1E-E20SDR-A di Capstone belum disebut eksplisit:** User memiliki CP1E-E20SDR-A yang sudah punya jembatan I/O di `iot-cp1e-e20-esp32/`. Sebaiknya Qoder menyertakan topik `cp1e/...` dalam dashboard SCADA & simulator Python agar seluruh repo terhubung sebagai satu "mini pabrik".
3. **Celah materi khas mekatronika yang perlu masuk di `00-roadmap-raja-iot.md` (meski tidak dibuatkan jobsheet terpisah):**
   - **Sensor industri 24 VDC (proximity induktif/kapasitif, photoelectric) tipe NPN vs PNP** dan antarmukanya ke ESP32 via optocoupler (materi inti mekatronika & LKS).
   - **Aktuator pneumatik (solenoid valve 24 VDC + dioda flyback)** dan **VFD/inverter motor 3-fasa** (jembatan alami dari Modbus RTU JS-M01 & analog JS-M02).
   - **Wiring panel & EMI/grounding industri:** kabel *twisted-pair shielded* untuk RS-485/4–20 mA, *star grounding*, pemisahan jalur daya dan sinyal, kenapa breadboard gagal di dekat motor/inverter.
   - **Standar IIoT tingkat lanjut:** pengantar transisi dari MQTT JSON ke **MQTT Sparkplug B** dan **OPC UA**.
4. **Batas tumpang tindih "rencana 12 bulan":** Muncul di `00-roadmap-raja-iot.md` (Claude) dan `01-jalan-reputasi-karier.md` (Antigravity). Disepakati batasnya:
   - `00-roadmap-raja-iot.md` = target **kurikulum teknis & proyek**.
   - `01-jalan-reputasi-karier.md` = target **portofolio publik, lomba, sertifikasi, komunitas, dan karier** yang merujuk pada tahap teknis di `00-roadmap`.
5. **Estimasi waktu praktikum:** Jangan menyalin "2 × 45 menit" dari JS09 ESP8266; JS-M01..M05 jauh lebih kompleks (realistisnya 4–6 × 45 menit atau 2 sesi lab).
6. **Kompatibilitas versi ESP32 Core & Library (WAJIB diseragamkan):**
   - **ESP32 Arduino Core 3.x** (default di Arduino IDE 2025–2026) membawa *breaking changes* dibanding 2.x pada API **LEDC PWM** (`ledcAttach` menggantikan `ledcSetup`+`ledcAttachPin`), **Hardware Timer** (`timerBegin(freq)`), dan **Task Watchdog** (`esp_task_wdt_init(&config)`). Semua anggota wajib menyatakan versi core & versi library yang ditargetkan agar kode tidak gagal kompilasi.

---

## 2. Koreksi Teknis Kritis per Pekerjaan (Mendesak untuk Anggota)

### JS-M01 — Modbus RTU RS-485 (Kimi-1)
1. **Bahaya 5 V pada MAX485 → ESP32 (KRITIS):** IC MAX485 standar beroperasi pada **5 V** dan output pin `RO` mengeluarkan logika **5 V**, padahal GPIO ESP32 hanya **3,3 V** (tidak *5V-tolerant*). Mencatu MAX485 dengan 3,3 V berada di luar spesifikasi datasheet dan rawan gagal komunikasi.
   - *Koreksi:* Prioritaskan transceiver 3,3 V sejati (**MAX3485 / SP3485**). Bila memakai modul MAX485 5 V (karena umum di SMK), **WAJIB** beri pembagi tegangan pada jalur `RO → RX ESP32` (mis. 1 kΩ + 2 kΩ) atau *level shifter*.
2. **Pilihan sensor & keselamatan 220 VAC:** Jadikan **XY-MD02** (SHT20 Modbus, 5–24 VDC, aman tegangan rendah) sebagai praktikum utama. **PZEM-016** mengukur **220 VAC langsung** + memakai trafo arus (CT); hanya boleh sebagai opsi lanjutan dengan peringatan tegas bahaya sengatan 220 VAC dan larangan membiarkan sekunder CT terbuka (*open-circuit*) saat kabel primer berarus.
3. **UART & kontrol arah RS-485:** Wajib pakai **UART2 (`GPIO16` RX2, `GPIO17` TX2)**, **bukan UART0 (`GPIO1/3`)**. Pin `DE/RE` (mis. `GPIO4` atau `GPIO25`) wajib menunggu `Serial2.flush()` selesai sebelum kembali ke mode terima (LOW). Jelaskan resistor terminasi **120 Ω** (peringatkan bahwa modul MAX485 murah sering sudah menyolder R7 = 120 Ω permanen, yang bermasalah jika bus >2 perangkat).

### JS-M02 — Sensor Industri 4–20 mA + ADS1115 (Kimi-2)
1. **Kesalahan nilai resistor shunt dapat merusak ADS1115/ESP32 (KRITIS):**
   - **JANGAN** memakai resistor shunt **250 Ω** (1–5 V) jika ADS1115 dicatu **3,3 V**, karena 20 mA × 250 Ω = **5,0 V > VDD + 0,3 V (3,6 V)** → merusak ADS1115! Dan **jangan** mencatu ADS1115 dengan 5 V jika modul breakout memiliki pull-up I2C ke VDD (akan memasukkan 5 V ke SDA/SCL ESP32).
   - *Koreksi:* Catu ADS1115 dari **3,3 V**, lalu pakai resistor shunt presisi (toleransi 0,1%–1%, metal film) **100 Ω** (0,4–2,0 V → `GAIN_TWO` ±2,048 V, atau `GAIN_ONE` ±4,096 V agar aman saat overrange 22–24 mA) atau **150 Ω** (0,6–3,0 V → `GAIN_ONE` ±4,096 V; 22 mA = 3,3 V masih batas aman).
2. **Proteksi *short-circuit* sensor 24 V:** Jika sensor 2-wire korslet internal, seluruh 24 VDC jatuh di shunt (pada 150 Ω → 160 mA, 3,84 W membakar resistor ¼ W dan merusak ADS1115/ESP32). Wajib tambah proteksi: resistor pembatas seri (mis. 1–4,7 kΩ menuju `AIN0`), dioda Zener 3,3 V / *clamping* proteksi input, serta sekring/PTC 50–100 mA pada loop 24 V.
3. **Deteksi *Broken Wire* (NAMUR NE43):** Nilai utama 4–20 mA adalah *live zero*. Kode **wajib** menandai arus < 3,6 mA sebagai `SENSOR_FAULT / OPEN_WIRE` dan > 21 mA sebagai `OVERRANGE / SHORT` di MQTT — **jangan** melaporkannya sebagai level tangki `0%` atau nilai negatif.

### JS-M03 — Stepper + MQTT + Fail-Safe (Kimi-3)
1. **Proteksi wajib driver A4988 / TMC2208:**
   - Wajib pasang **kapasitor elektrolit ≥ 100 µF (35–50 V)** tepat di pin `VMOT–GND` driver untuk meredam lonjakan LC saat power-on.
   - Peringatan keras: **jangan pernah mencabut/memasang kabel motor saat `VMOT` menyala** (merusak IC driver seketika).
   - Wajib jelaskan cara menyetel arus **`Vref`** dengan multimeter dan ingatkan bahwa nilai resistor *sense* (`Rs`) berbeda-beda antar pabrikan klon A4988 (0,05 Ω / 0,068 Ω / 0,10 Ω).
   - Catu `VDD` logika driver dari **3,3 V** (bukan 5 V).
2. **E-Stop tidak boleh hanya software/MQTT (KRITIS):**
   - E-stop **wajib hardwired (kontak NC)**: memutus suplai `VMOT` (via tombol E-stop / relay pemutus) dan/atau menarik pin `ENABLE` driver ke HIGH (disable) secara perangkat keras, **plus** memberi sinyal umpan balik ke ESP32 agar state menjadi `ESTOP_LATCHED`.
   - Setelah E-stop dilepas, motor **dilarang bergerak otomatis** — wajib perintah reset eksplisit + *re-homing*.
3. **Limit switch & anti-noise:** Gunakan saklar **Normally Closed (NC)** agar kabel putus langsung terdeteksi sebagai kondisi berhenti aman (fail-safe), dengan pull-up eksternal **4,7 kΩ** + kapasitor filter **100 nF** (internal pull-up ESP32 ~45 kΩ terlalu lemah di dekat motor stepper).
4. **Blocking Wi-Fi/MQTT vs pulsa STEP:** Reconnect Wi-Fi/MQTT yang blocking akan membuat stepper tersendat (*stutter*) atau kehilangan langkah. Terapkan reconnect non-blocking atau pisahkan generator pulsa ke task/timer terpisah. Wajib ada *command timeout* saat mode jog jika koneksi terputus.

### JS-M04 — PID Motor DC Berencoder (Kimi-4)
1. **Tegangan sinyal encoder 5 V vs 3,3 V:** Banyak motor DC berencoder (JGA25-370 dkk.) mencatu papan Hall dengan 5 V sehingga output Ch A/B bertegangan 5 V. Wajib pastikan apakah encoder bekerja stabil pada 3,3 V, atau gunakan pembagi tegangan / level shifter sebelum masuk GPIO ESP32.
2. **Pemisahan catu daya & pilihan driver:** Motor DC harus memakai suplai daya terpisah dari USB/3V3 ESP32 (dengan *common ground* yang baik dan kapasitor 100 nF pada terminal motor) untuk mencegah *brownout reset*. Rekomendasikan **TB6612FNG** atau **BTS7960**; jika memakai **L298N**, catat rugi tegangan (~2–3 V) dan panasnya.
3. **Kualitas implementasi PID & ISR di ESP32:**
   - ISR encoder wajib memakai atribut `IRAM_ATTR`, variabel `volatile`, dan pembacaan counter secara atomik (`portENTER_CRITICAL` / `noInterrupts`).
   - Sampling PID harus berinterval tetap (`dt` konstan via `millis()`/`micros()`, mis. 20–50 ms), **jangan pakai `delay()`**; publish telemetri MQTT diperlambat (mis. 250–500 ms) agar tidak membanjiri broker.
   - Wajib ada **clamping PWM + integral anti-windup**, validasi rentang parameter `Kp, Ki, Kd` & setpoint dari dashboard, serta **proteksi stall** (PWM tinggi tetapi RPM ≈ 0 selama >2 detik → matikan motor + kirim alarm MQTT).
   - Perhatikan perubahan API PWM LEDC pada ESP32 Arduino Core 3.x!

### JS-M05 — Getaran & Predictive Maintenance (Kimi-5)
1. **Kesalahan sampling FFT & teorema Nyquist (KRITIS):**
   - **Dilarang** mencampur sampling akselerometer dengan `Serial.print`, `delay()`, atau `mqtt.publish` di dalam satu loop — *jitter* waktu sampling akan merusak spektrum FFT.
   - *Koreksi:* Akuisisi harus dilakukan dalam **blok berkecepatan tetap** (mis. `N = 256` atau `512` sampel pada `Fs = 1000 Hz` dengan timer/loop `micros()` ketat), lakukan penghilangan komponen DC (rata-rata gravitasi 1g), *windowing* (Hann/Hamming), baru hitung RMS + FFT, lalu kirim **ringkasan fitur** (RMS, frekuensi puncak, magnitudo, status alarm) ke MQTT — bukan data mentah 1000 Hz.
2. **Batas bandwidth MPU6050 vs ADXL345:**
   - **ADXL345 lewat SPI** lebih unggul untuk getaran (laju data hingga 3200 Hz, rentang ±16g).
   - Jika memakai **MPU6050 (I2C 400 kHz)**, wajib jujur menjelaskan batas bandwidth internal akselerometer MPU6050 (±260 Hz menurut datasheet): cukup untuk mendeteksi ketidakseimbangan poros (*unbalance* 1× RPM) dan misalignment motor 1500–3000 RPM (25–50 Hz dan harmonik rendah), tetapi tidak untuk cacat *bearing* frekuensi tinggi (>1 kHz).
3. **Kejujuran standar ISO 20816 (pengganti ISO 10816):** Standar ISO 10816/20816 menilai tingkat keparahan getaran dalam **kecepatan getaran (mm/s RMS)**, bukan percepatan (g atau m/s²). Jangan menempelkan tabel batas mm/s secara keliru ke pembacaan percepatan g! Jelaskan bahwa praktikum ini membangun **dasar *condition monitoring* berbasis *baseline* (perbandingan normal vs anomali)**, atau jelaskan konversi spektrum percepatan ke kecepatan bila dipakai.
4. **Perubahan API library `arduinoFFT` v2.x:** Library `arduinoFFT` v2.0+ (versi aktif di Library Manager) mengubah API dari v1.x (memakai kelas template `ArduinoFFT<double>` dan nama metode camelCase seperti `windowing()`, `compute()`, `complexToMagnitude()`). Pastikan Kimi-5 tidak menyalin sintaks v1 lama yang gagal kompilasi.
5. **Pemasangan mekanik:** Sensor harus dipasang kaku (baut/dudukan keras), bukan busa/double-tape tebal yang meredam getaran; pada simulasi *unbalance* (beban tak seimbang di poros), wajib beri pelindung agar pemberat tidak terlempar.

### Capstone Mini-SCADA (Qoder)
1. **Pinning versi Docker & konfigurasi Mosquitto 2.x:** Kunci versi tag image (`eclipse-mosquitto:2.x`, `nodered/node-red:4.x`, `influxdb:2.7`, `grafana/grafana:11.x`) daripada `:latest`. Untuk Mosquitto 2.x, sediakan `mosquitto.conf` eksplisit dengan autentikasi username/password (`allow_anonymous false`) serta file `.env.example` (jangan hardcode token InfluxDB / password di repo!).
2. **Pinning versi platform PlatformIO & Watchdog:** Kunci versi `platform = espressif32@...` di `platformio.ini` agar API `esp_task_wdt` dan LEDC konsisten.
3. **Keselamatan OTA:** Pastikan OTA dilindungi autentikasi dan **menolak pembaruan / mematikan aktuator terlebih dahulu** saat mesin sedang aktif, bukan tiba-tiba reboot di tengah gerakan motor.
4. **Koneksi ke topik CP1E & M01–M05:** Buat simulator Python dapat menyimulasikan seluruh node (M01–M05 + CP1E) sesuai skema topik bersama agar user bisa menguji seluruh stack SCADA tanpa harus memiliki semua sensor sekaligus.

---

## 3. Evaluasi Aturan Pin ESP32 di `_rencana.md`

Aturan yang ada sudah baik, namun perlu **4 tambahan/koreksi penting** agar tidak ada kesalahan pin di jobsheet:

1. **Larang `GPIO1` (TX0) dan `GPIO3` (RX0):** Kedua pin ini terpakai USB Serial/flashing — belum tercantum di `_rencana.md`.
2. **Koreksi daftar pin ADC1 pada ESP32-WROOM-32:** `_rencana.md` menulis `ADC1 (GPIO32–39)`. Pada modul **ESP32-WROOM-32**, `GPIO37` dan `GPIO38` **tidak diekspos ke pin modul**. Tulis eksplisit 6 pin ADC1 yang valid: **`GPIO32, 33, 34, 35, 36 (VP), 39 (VN)`**.
3. **Glitch saat boot (`GPIO1, 3, 5, 14, 15`) & bahaya `GPIO12`:**
   - `GPIO12` (MTDI) bila tertarik HIGH saat boot mengubah tegangan flash internal ke 1,8 V → boot loop.
   - `GPIO5, 14, 15` mengeluarkan pulsa/HIGH sesaat saat reset → **jangan dipakai untuk trigger aktuator/motor tanpa pull-up/down fail-safe** (terutama di JS-M03 & JS-M04).
4. **Tetapkan peta pin standar DevKit V1 (30-pin)** agar semua jobsheet konsisten dan mudah digabung:
   - I2C: `SDA = GPIO21`, `SCL = GPIO22`
   - UART2 (RS-485): `RX2 = GPIO16`, `TX2 = GPIO17`
   - SPI (VSPI, mis. ADXL345): `MOSI = GPIO23`, `MISO = GPIO19`, `SCK = GPIO18`, `CS = GPIO25` (hindari `GPIO5` bila mungkin)
   - Pin aman umum I/O: `GPIO4, 13, 25, 26, 27, 32, 33` (dan `GPIO34, 35, 36, 39` khusus input + pull-up/down eksternal). Catat bahwa DevKit V1 30-pin tidak mengekspos `GPIO0`.

---

## 4. Evaluasi Aspek Keselamatan

Tambahkan standar minimum berikut pada bagian **Catatan Keselamatan** di setiap jobsheet seri M:
1. **Prinsip *Safety Hardware First*:** E-stop dan proteksi batas akhir mekanik harus memutus daya/enable di sisi perangkat keras (NC), bukan bergantung pada MQTT, Wi-Fi, atau kode ESP32.
2. **Bahaya 24 VDC ke port USB komputer:** Pada rangkaian *non-isolated* (JS-M02 4–20 mA, JS-M03 stepper, JS-M04 motor DC), salah wiring 24 V ke jalur 3,3 V dapat merusak ESP32 sekaligus port USB laptop. Wajib instruksikan pemeriksaan tegangan menggunakan multimeter **sebelum** mencolokkan ESP32/USB, serta gunakan USB isolator bila tersedia.
3. **Bahaya mekanik (JS-M03, JS-M04, JS-M05):** Titik jepit (*pinch point*), benda berputar (jauhkan kabel, baju longgar, rambut), serta pelindung mekanik saat menguji getaran *unbalance* agar pemberat tidak terlempar.
4. **Bahaya 220 VAC (PSU DIN-rail, PZEM-016, kontaktor):** Wajib MCB, terminal tertutup, pembumian (PE), dan penyambungan sisi AC hanya oleh guru/teknisi berwenang.

---

## 5. Prioritas Koreksi Segera ke Anggota (Ringkasan Aksi Ketua)

1. **Semua anggota:** Tetapkan kontrak topik MQTT + JSON seragam; kunci versi ESP32 Arduino Core (3.x vs 2.x) dan versi library; lengkapi aturan pin (larang GPIO1/3, ADC1 hanya 32/33/34/35/36/39, hindari pin glitch untuk motor).
2. **Kimi-1 (M01):** MAX485 5 V **wajib** pembagi tegangan di `RO→RX` (atau ganti MAX3485 3,3 V); pakai UART2 (`16/17`) + `Serial2.flush()`; jadikan XY-MD02 utama (PZEM-016 opsional dengan peringatan 220 VAC & CT).
3. **Kimi-2 (M02):** ADS1115 dicatu 3,3 V → **jangan pakai shunt 250 Ω** (pakai **100 Ω atau 150 Ω** presisi + proteksi overvoltage 24 V); wajib deteksi *broken wire* (<3,6 mA) dan *overrange* (>21 mA).
4. **Kimi-3 (M03):** Wajib kapasitor `VMOT` ≥100 µF, penyetelan `Vref`, larangan cabut kabel motor saat hidup, **E-stop hardwired NC** (+ reset manual & re-homing), limit switch NC dengan pull-up eksternal 4,7 kΩ + filter 100 nF.
5. **Kimi-4 (M04):** Cek tegangan sinyal encoder (5 V → level shifter), PSU motor terpisah, ISR `IRAM_ATTR` + sampling tetap, PID dengan anti-windup + proteksi stall + API LEDC Core 3.x.
6. **Kimi-5 (M05):** Sampling blok berkecepatan tetap (tanpa MQTT/delay di dalam loop sampling), jujur soal batas bandwidth 260 Hz MPU6050 (rekomendasikan ADXL345 SPI), jangan samakan angka percepatan g dengan tabel mm/s ISO 10816/20816, gunakan sintaks `arduinoFFT` v2.x.
7. **Qoder (Capstone):** Pin versi Docker & PlatformIO, Mosquitto 2.x dengan auth + `.env.example`, OTA aman terhadap aktuator aktif, sertakan node CP1E + M01–M05 di simulator Python.
