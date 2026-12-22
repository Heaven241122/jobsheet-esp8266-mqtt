# Review Teknis Wakil Ketua

Peninjau: Antigravity (wakil ketua) · Tanggal: 22 Desember 2026

---

## Roadmap (`raja-iot-mekatronika/00-roadmap-raja-iot.md`)

Secara keseluruhan `00-roadmap-raja-iot.md` sudah tajam, membumi, dan selaras dengan tafsiran IIoT mekatronika (ujian naik tingkat berbasis praktik & uji kegagalan sangat kuat). Berikut temuan teknis nyata, catatan keselamatan, masalah urutan belajar, dan ketidaksinkronan dengan bab 01 yang perlu diperbaiki.

### 1. Kesalahan Teknis Nyata & Detail Hardware/Belanja

1. **Klaim PLC `CP1E-N` untuk "langsung lewat jaringan, misalnya Modbus atau Ethernet" tidak presisi (baris 146):**
   - Berdasarkan hasil verifikasi di `../riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md` (§1 & §3):
     - **CP1E-N tidak memiliki Ethernet bawaan.**
     - Varian **CP1E-N14/N20** dan **CP1E-N30/40/60S** hanya punya RS-232C bawaan dan **tanpa slot option board** (tidak bisa dipasang CIF11/CIF41).
     - Varian **CP1E-N30/40/60S1** punya RS-232C + RS-485, **bukan** Ethernet bawaan dan tanpa slot option board.
     - Hanya **CP1E-N30/40/60 non-S / NA20** yang bisa ditambah option board Ethernet (CIF41) atau RS-485 (CIF11/12).
   - *Perbaikan:* Tulis jelas bahwa **CP2E-N** (atau **CP1L-EL/EM**) memiliki **Ethernet bawaan**, sedangkan **CP1E-N** adalah opsi **serial RS-232C** (RS-485 bawaan hanya pada varian `S1`, dan Ethernet butuh option board CIF41 hanya pada varian `N30/40/60 non-S` / `NA20`), lalu rujuk `../riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md`.

2. **Kalimat "Harga di bawah hanya perkiraan kasar..." tetapi tabel tidak memuat harga (baris 136–144):**
   - Baris 136 menyebut *"Harga di bawah hanya **perkiraan kasar** dan bisa berbeda jauh antartoko"*, padahal tabel di baris 138–144 hanya punya kolom `Tingkat | Barang | Catatan` tanpa satu pun angka harga.
   - *Perbaikan:* Hapus kalimat "Harga di bawah..." atau ubah menjadi catatan cek harga marketplace sebelum membeli per tingkat.

3. **Daftar belanja Tingkat 1 hanya mencantumkan `ESP32 DevKit V1`, padahal materinya `jobsheet-esp8266-smk/` (baris 36, 140):**
   - JS01–JS12 ditulis untuk **NodeMCU ESP8266** (`ESP8266WiFi.h`, `ESP8266WebServer.h`, penomoran pin `D1–D8`, `A0`). Jika pemula Bulan 1 langsung membeli ESP32 lalu menyalin kode JS01–JS12, kode akan gagal kompilasi.
   - *Perbaikan:* Cantumkan catatan eksplisit di Tingkat 1 / Daftar Belanja: gunakan NodeMCU ESP8266 bila sudah punya untuk JS01–JS12, atau jika langsung memakai ESP32 DevKit V1, beri catatan bahwa library Wi-Fi/WebServer dan nomor pin (termasuk pakai ADC1, bukan A0) perlu disesuaikan.

4. **Daftar belanja Tingkat 3 melewatkan komponen proteksi wajib & masih menyebut `MAX485` polos (baris 142):**
   - Menyebut `Modul MAX485` tanpa menyebut **MAX3485 (3,3 V)** atau **pembagi tegangan / level shifter** untuk `RO → RX` ESP32 (risiko logika 5 V merusak GPIO ESP32).
   - Belum mencantumkan komponen proteksi krusial untuk JS-M02 & JS-M03: **resistor shunt presisi 100 Ω atau 150 Ω (1% metal film)** + **dioda Zener 3,3 V / proteksi overvoltage** (untuk 4–20 mA), **kapasitor elektrolit ≥100 µF 35–50 V** (wajib untuk `VMOT` A4988/TMC2208), dan **resistor pull-up eksternal + kapasitor 100 nF** untuk limit switch NC.
   - Juga perlu catatan bahwa sensor proximity 24 V, pneumatik solenoid, dan VFD di checklist Tingkat 3 dipelajari di **lab sekolah/PKL**, bukan wajib dibeli sendiri di rumah.

5. **Inkonsistensi pola topik MQTT internal (baris 50 vs baris 95):**
   - Baris 50 (Tingkat 2) menulis pola topik **`pabrik/<mesin>/<data>`** (3 segmen).
   - Baris 95 (Tingkat 4) menulis kontrak topik **`pabrik/<area>/<perangkat>/<jenis>`** (4 segmen) yang dipakai seri M.
   - *Perbaikan:* Samakan sejak Tingkat 2 menjadi `pabrik/<area>/<perangkat>/<jenis>` agar user tidak membiasakan dua konvensi berbeda.

### 2. Catatan Keselamatan

1. **Ujian naik tingkat 3 — mencampur istilah `ground` untuk 220 VAC dan 24 VDC/3,3 V (baris 84):**
   - Tertulis: *"daya 220 VAC, 24 VDC, 12 V, dan 3,3 V, lengkap dengan fuse, ground, dan e-stop."*
   - Pada sistem campuran AC + DC, istilah "ground" saja berbahaya karena bisa mencampuradukkan **PE (*Protective Earth* / pembumian 220 VAC)** dengan **0 V / GND DC**. Selain itu, sisi 220 VAC butuh **MCB** (bukan hanya fuse) dan gambar harus memperlihatkan **batas isolasi galvanis** (optocoupler/PSU terisolasi) antara 24 VDC dan 3,3 V ESP32.
   - *Perbaikan:* Ubah menjadi: *"lengkap dengan MCB (sisi 220 VAC), fuse, pembumian PE terpisah dari 0 V/GND DC, batas isolasi galvanis, dan e-stop hardwired."*

2. **Proyek bukti Tingkat 3 — syarat *no automatic restart* pasca E-Stop (baris 82):**
   - Sudah sangat tepat menguji motor berhenti saat E-stop ditekan walau ESP32 sedang di-reset. Tambahkan satu syarat keselamatan mesin standar: **saat E-stop dilepas kembali, motor tidak boleh langsung berputar otomatis** sebelum ada perintah reset manual.

3. **Ujian naik tingkat 4 — uji "penyerang" MQTT pada konveyor fisik (baris 101):**
   - Tambahkan catatan keselamatan: jalankan uji ini di **jaringan lab lokal milik sendiri** (bukan jaringan umum/sekolah) dan pada percobaan pertama gunakan **simulator atau indikator LED/tanpa beban berbahaya** sebelum menguji ke aktuator konveyor asli, untuk berjaga-jaga jika konfigurasi ACL awal masih bocor.

4. **Aturan #2 (baris 152):**
   - Tambahkan prinsip **matikan sumber (MCB OFF) & verifikasi 0 V dengan multimeter** sebelum menyentuh/mengubah wiring 220 VAC (larangan *live working*).

### 3. Urutan Belajar & Celah Prasyarat

1. **Git dasar & larangan commit kredensial baru muncul di Tingkat 4 (baris 92), padahal Aturan #4 mewajibkan commit setiap minggu sejak Bulan 1 (baris 154):**
   - Risiko nyata: siswa langsung meng-commit password Wi-Fi, token bot Telegram (JS11), dan password Mosquitto (Tingkat 2) ke GitHub publik sebelum belajar `.gitignore` / `secrets.h` di Bulan 8!
   - *Perbaikan:* Pindahkan keterampilan **Git dasar + `.gitignore` / pemisahan kredensial (`secrets.h` / `.env`)** ke **Tingkat 1** (atau paling lambat awal Tingkat 2).

2. **InfluxDB + Grafana diminta jalan 7 hari nonstop di Tingkat 2 (Bulan 4), padahal Docker baru dipelajari di Tingkat 4 (Bulan 8), dan materinya belum ada panduan praktik (baris 51–55):**
   - Materi Tingkat 2 hanya merujuk `Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md` (tidak membahas InfluxDB/Grafana) dan `riset-iot-lengkap/05-platform-data-analitik.md` (teori). Meminta siswa SMK menginstal manual InfluxDB + Grafana di Bulan 4 sebelum kenal Docker rawan macet di instalasi sistem operasi.
   - *Perbaikan (pilih salah satu):*
     - **Opsi A:** Di Tingkat 2 cukup pakai **MQTT (auth) + Node-RED Dashboard + logging CSV/SQLite + Telegram + Tailscale**, lalu InfluxDB + Grafana masuk bersama Docker di Tingkat 4 (awal Capstone).
     - **Opsi B:** Perkenalkan pemakaian dasar `docker compose up` (pakai template siap pakai dari capstone) sejak Bulan 4 untuk InfluxDB/Grafana, sementara di Tingkat 4 baru fokus menulis/memodifikasi `docker-compose.yml` + keamanan TLS/ACL.

3. **Beban Tingkat 3 (Bulan 5–7) terlalu padat untuk 8–10 jam/minggu:**
   - Mencakup 4 jobsheet besar (M01–M04) + Jembatan PLC CP1E + 3 topik industri tambahan (proximity 24 V NPN/PNP, pneumatik solenoid, VFD 3 fasa) + wiring panel/EMI dalam 3 bulan.
   - *Perbaikan:* Pisahkan jelas di Tingkat 3 mana yang **wajib selesai secara mandiri** (M01–M04, CP1E, keselamatan dasar) dan mana yang **dipelajari lewat fasilitas lab sekolah / PKL** (pneumatik & VFD 3 fasa, yang juga belum punya jobsheet di tabel Materi Tingkat 3).

### 4. Ketidakcocokan dengan `01-jalan-reputasi-karier.md`

1. **Pergeseran jadwal di tabel Bulan 1–12 (`00-roadmap` §3 vs `01-jalan-reputasi-karier` §8):**
   - Di `00-roadmap` §3: **JS-M03 & JS-M04** selesai **Juni (Bulan 6)**; **Capstone hardware asli & JS-M05** selesai **September (Bulan 9)**; **Proyek klien nyata** dikerjakan **November (Bulan 11)**.
   - Di `01-jalan-reputasi-karier` §8: **JS-M03 & JS-M04** dipublikasikan **Bulan 7–9**; **Capstone hardware asli & JS-M05** baru dirilis **Bulan 10–12**; sementara **Proyek klien nyata** (Bulan 11 di roadmap) tidak muncul di baris Bulan 10–12 bab 01 (di bab 01, magang/PKL/retrofit justru tertulis di Bulan 7–9).
   - *Perbaikan:* Jika jeda 1 bulan antara pengerjaan teknis dan publikasi itu disengaja (uji dulu baru publikasi), tulis singkat alasan jedanya di kedua file agar tidak tampak bertabrakan, **dan** sinkronkan penempatan **proyek klien nyata** di Bulan 10–12 bab 01.

2. **Peta Materi (`00-roadmap` §6, baris 172) melabeli `01-jalan-reputasi-karier.md` hanya "Tingkat 5":**
   - Padahal aktivitas di bab 01 (GitHub, LinkedIn, komunitas, Inductive University, lomba) dimulai sejak **Bulan 1 (Tingkat 1)**.
   - *Perbaikan:* Ubah keterangan di baris 172 menjadi `Tingkat 1–5 (pendamping portofolio, lomba, sertifikasi, karier)`.

3. **Inkonsistensi kata sapaan minor:**
   - `00-roadmap` konsisten memakai **"kamu"**, sedangkan `01-jalan-reputasi-karier.md` memakai **"Anda"** kecuali 1 kalimat di §8 (*"kamu hanya memamerkan..."* berdampingan dengan *"...kerja Anda."*). Disarankan menyeragamkan saat penyuntingan akhir.

---

## Capstone (`raja-iot-mekatronika/capstone-mini-scada/`)

Secara arsitektur, pemisahan modul firmware, kontrak `TOPICS.md`, pinning versi image Docker & `pioarduino`, serta unit test `pytest` pada simulator sudah sangat baik dan rapi. Namun terdapat **sejumlah bug kritis nyata** yang akan menyebabkan gagal kompilasi, gagal baca sensor XY-MD02, crash saat `docker compose up`, panel Grafana kosong, hingga reboot watchdog saat OTA/broker mati.

### (a) Kesalahan Kompilasi & API ESP32 Arduino Core 3.x

1. **HARD COMPILE ERROR — `safety.cpp` dan `config.h` tidak menyertakan `#include <Arduino.h>`:**
   - `firmware/include/config.h` memakai `uint8_t`, `uint16_t`, `uint32_t`, `HIGH`, dan `LOW` tanpa `#include <Arduino.h>`.
   - `firmware/src/safety.cpp` hanya meng-include `"safety.h"`, `<esp_task_wdt.h>`, dan `"config.h"` — tidak satu pun meng-include `<Arduino.h>`. Akibatnya `HIGH`, `LOW`, `pinMode`, `INPUT_PULLUP`, dan `digitalRead` **pasti gagal kompilasi**.
   - *Perbaikan:* Tambahkan `#include <Arduino.h>` di `firmware/include/config.h` dan `firmware/src/safety.cpp`.

2. **HARD COMPILE ERROR — `WifiMqtt::mqttConnected() const` memanggil `mqtt_.connected()` yang non-const (`wifi_mqtt.cpp:86`):**
   - Pada `knolleary/PubSubClient@2.8.0`, `PubSubClient::connected()` **tidak** bertanda `const`. Memanggilnya dari `bool WifiMqtt::mqttConnected() const` akan gagal kompilasi (`discards qualifiers`).
   - *Perbaikan:* Hapus `const` pada `WifiMqtt::mqttConnected()` di `wifi_mqtt.h` dan `wifi_mqtt.cpp` (atau jadikan `mutable PubSubClient mqtt_`).

3. **BUG RUNTIME KRITIS — `ArduinoOTA.begin()` dipanggil sebelum Wi-Fi tersambung (`main.cpp:169-171`, `ota.cpp:35`):**
   - Pada iterasi pertama `loop()`, state awal adalah `IDLE` dan `motorOn() == false`, sehingga `ota::handle(true)` langsung memanggil `ArduinoOTA.begin()` sebelum Wi-Fi mendapat IP (`WL_CONNECTED`), lalu menandai `started_ = true` permanen. Stack mDNS/UDP OTA dapat gagal inisialisasi dan tidak pernah dimulai ulang setelah Wi-Fi tersambung.
   - *Perbaikan:* Syarat `otaAllowed` wajib mencakup `WiFi.status() == WL_CONNECTED` (tambah `net.wifiConnected()`), sehingga `ArduinoOTA.begin()` hanya dipanggil setelah Wi-Fi aktif dan dimatikan bila Wi-Fi putus.

4. **BUG RUNTIME KRITIS — Watchdog 5 detik memicu reboot saat OTA berlangsung (`safety.cpp:22`, `ota.cpp:20`):**
   - `WDT_TIMEOUT_MS = 5000` (5 detik), sedangkan `ArduinoOTA.handle()` memblokir selama proses flash OTA (umumnya 10–30 detik) tanpa kembali ke `loop()`. Karena `safety::watchdogFeed()` tidak dipanggil di dalam callback `ArduinoOTA.onProgress(...)`, **TWDT akan memicu panic/reboot di tengah flash OTA**.
   - *Perbaikan:* Panggil `safety::watchdogFeed()` di dalam `ArduinoOTA.onProgress(...)` (dan `onStart`).

5. **BUG RUNTIME KRITIS — Timeout soket `PubSubClient` (15 detik) melebihi Watchdog (5 detik) (`wifi_mqtt.cpp:29,67`):**
   - Default `socketTimeout` pada `PubSubClient@2.8.0` adalah **15 detik**. Saat broker MQTT tidak terjangkau di LAN, `mqtt_.connect(...)` dapat memblokir >5 detik sehingga memicu *boot loop* `WDT_RESET`.
   - *Perbaikan:* Atur `mqtt_.setSocketTimeout(2);` (dan `net_.setTimeout(2);`) di `WifiMqtt::begin()`.

6. **Verifikasi API Core 3.x lainnya (sudah benar):**
   - `esp_task_wdt_init(&cfg)` + `esp_task_wdt_reconfigure(&cfg)` di `safety.cpp` sudah sesuai API ESP-IDF 5.x / Arduino Core 3.x.
   - `Serial2.begin(MODBUS_BAUD, SERIAL_8N1, PIN_RS485_RX, PIN_RS485_TX)` sudah sesuai.
   - `LEDC` tidak dipakai (motor memakai output digital relay `GPIO26`).

### (b) Logika State Machine Konveyor & E-Stop

- **Yang sudah benar:** E-stop NC di-latch di state `ESTOP`, mematikan motor segera, `start` ditolak selama `ESTOP`, melepas E-stop tidak menyalakan motor otomatis (*no auto-restart*), butuh perintah `reset` untuk kembali ke `IDLE` (motor tetap OFF), dan syarat OTA hanya `IDLE`/`ESTOP` dengan `!motorOn()`.

Temuan bug & celah keselamatan:
1. **BUG transisi `ESTOP` → `reset` saat sensor Modbus masih rusak (`conveyor.cpp:39`, `sim_pabrik.py:82`):**
   - Jika konveyor masuk `FAULT` (`sensorOk_ == false`), lalu E-stop ditekan (`ESTOP`), lalu E-stop dilepas dan dikirim `reset`, kode langsung memindahkan state ke **`IDLE`** meskipun `sensorOk_` masih `false`! Terbuka celah ~2 detik di mana `start` diterima saat sensor rusak sebelum poll berikutnya mengembalikan ke `FAULT`.
   - *Perbaikan:* Saat `reset` dari `ESTOP` dengan `!estopActive_`, periksa `sensorOk_`: jika `!sensorOk_`, pindah ke `FAULT` (bukan `IDLE`).
2. **Desain tombol `reset` menggabungkan *Reset Hitungan* dan *Acknowledge Fault/E-Stop* (`conveyor.cpp:35-42`, `flows.json`):**
   - Setiap kali operator mereset E-stop/fault, `count_` ikut terhapus menjadi `0`; sebaliknya menekan `reset` saat `RUN` menghapus `count` tanpa konfirmasi. Disarankan memisahkan aksi `reset_fault` dan `reset_count` (atau minimal jangan menghapus `count` saat `ESTOP` masih ditekan).
3. **Alarm `MODBUS_FAIL` tidak dikirim ulang saat MQTT baru tersambung (`main.cpp:102-110`):**
   - `onMqttConnected()` hanya mengirim ulang `WDT_RESET` dan `ESTOP`, tetapi lupa mengirim ulang `MODBUS_FAIL` bila gangguan sensor terjadi sebelum broker tersambung.
4. **Tidak ada debounce pada input `PIN_ESTOP` (`safety.cpp:15-17`, `main.cpp:155`):**
   - Pembacaan mentah 1 sampel tanpa debounce (mis. 20–30 ms) di dekat koil relay/motor rentan *false trigger* E-stop akibat noise EMI bila hanya mengandalkan pull-up internal ESP32 (~45 kΩ). Tambahkan debounce singkat + tekankan pull-up eksternal 4,7–10 kΩ + kapasitor 100 nF.

### (c) Modbus RTU XY-MD02

1. **BUG KRITIS — Fungsi Modbus salah (`0x03` seharusnya `0x04`) (`modbus_sensor.cpp:33,58`, `README.md:183`):**
   - Firmware mengirim Function Code **`0x03`** (*Read Holding Registers*) untuk membaca register `0x0001` dan `0x0002`.
   - Berdasarkan datasheet resmi **XY-MD02**, register suhu (`0x0001`, `int16_t`, ×0,1 °C) dan kelembapan (`0x0002`, `uint16_t`, ×0,1 %RH) adalah **Input Registers** yang **WAJIB dibaca dengan Function Code `0x04`** (*Read Input Registers*). Fungsi `0x03` pada XY-MD02 dipakai untuk konfigurasi holding register (`0x0101`–`0x0104`).
   - Dampak pada hardware asli: 3× gagal baca berturut-turut dalam 6 detik → konveyor terkunci permanen di `FAULT / MODBUS_FAIL`.
   - *Perbaikan:* Ubah `0x03` menjadi `0x04` pada frame request (`req[1]`), validasi response (`resp[1]`), dan deskripsi `README.md`.
   - *Yang sudah benar:* Alamat slave `0x01`, baud `9600 8N1`, alamat register `0x0001` & `0x0002`, tipe `int16_t`/`uint16_t`, skala `/10.0f`, dan algoritma CRC16-Modbus (`0xA001`, LSB-first).
2. **Catatan hardware MAX485 pada `README.md` (tabel pin):**
   - Masih mencantumkan `MAX485 RO/RX → GPIO16` tanpa peringatan bahwa MAX485 adalah IC **5 V** (wajib pembagi tegangan / level shifter di jalur `RO → GPIO16`, atau ganti ke **MAX3485 / SP3485 3,3 V**).

### (d) Konsistensi Topik, Payload, Telegraf, Node-RED, Simulator, & Grafana

Nama topik (`pabrik/konveyor1/esp32/{cmd,state,telemetry,alarm,status}` dan `pabrik/plc1/cp1e/status`) dan kunci JSON sudah **konsisten** antara `TOPICS.md`, `topics.h`, `sim_pabrik.py`, `flows.json`, `telegraf.conf`, dan `mini-pabrik.json`. Namun ada bug pemrosesan data yang merusak alur end-to-end:

1. **BUG KRITIS — Telegraf `data_format = "json"` membuang semua field string & boolean → 3 dari 8 panel Grafana KOSONG (`telegraf/telegraf.conf:25-28`, `grafana/dashboards/mini-pabrik.json`):**
   - Parser JSON v1 Telegraf (`data_format = "json"`) secara bawaan **membuang seluruh field bertipe string DAN boolean** (hanya menyimpan angka). Di `telegraf.conf` tidak ada `json_string_fields` (dan bahkan `json_string_fields` tetap tidak menyimpan boolean di parser v1).
   - Dampaknya di Grafana:
     - **Panel 1 ("State Konveyor")** query `r._field == "value"` (string) → **No Data**.
     - **Panel 3 ("E-Stop")** query `r._field == "estop"` (boolean) → **No Data**.
     - **Panel 8 ("Riwayat Alarm")** query `value`, `active`, `quality`, `message` (string & boolean) → **tabel kosong total**.
   - *Perbaikan:* Ganti ke **`data_format = "json_v2"`** pada `telegraf.conf` dengan konfigurasi `timestamp_path = "ts_ms"`, `timestamp_format = "unix_ms"`, serta deklarasi field string/bool/numerik (atau `[[inputs.mqtt_consumer.json_v2.object]]` dengan `included_keys` / `disable_prepend_keys = true`).
2. **BUG KRITIS — Fallback `ts_ms = millis()` (tahun 1970) & resolusi 1 detik pada firmware (`main.cpp:40-44`):**
   - Jika ESP32 berjalan di jaringan LAN lab SMK tanpa akses NTP internet (atau sebelum NTP sinkron), `nowEpochMs()` mengembalikan `millis()` (mis. `5000` → **1 Januari 1970**). Telegraf memasukkan data bertanggal 1970 ke InfluxDB sehingga seluruh panel Grafana (`-5m`, `-15m`, `-1h`) tampil **No Data** (atau ditolak bila bucket punya retention policy).
   - Selain itu `time(nullptr) * 1000ULL` hanya beresolusi **1 detik**: dua pesan di topik sama dalam 1 detik (mis. `onProduct()` + publish 1 Hz) mendapat timestamp identik dan saling menimpa di InfluxDB.
   - *Perbaikan:* Gunakan `gettimeofday(&tv, nullptr)` untuk resolusi milidetik saat NTP sinkron; bila NTP belum sinkron, jangan kirim nilai `millis()` sebagai epoch Unix (mis. omit `ts_ms` agar Telegraf memakai waktu terima server, atau konfigurasi NTP lokal).
3. **Bug minor Grafana (`grafana/dashboards/mini-pabrik.json`):**
   - Panel 1 ("State Konveyor") memakai *threshold* angka (`0 → green`), bukan *value mappings* untuk string `IDLE`/`RUN`/`FAULT`/`ESTOP`.
   - Panel 8 ("Riwayat Alarm") belum memiliki `|> sort(columns: ["_time"], desc: true)` sehingga alarm terbaru berada di bawah.
4. **Bug shutdown Simulator (`simulator/sim_pabrik.py:335-339`):**
   - Pada `KeyboardInterrupt`, `client.publish(TOPIC_STATUS, "offline", qos=1, retain=True)` langsung disusul `client.disconnect()` tanpa `info.wait_for_publish()`. Paket `offline` QoS 1 sering terbuang sebelum terkirim, dan karena `disconnect()` rapi, broker tidak menembakkan LWT → status tersangkut di `online`.
   - *Perbaikan:* Simpan `info = client.publish(...)` lalu panggil `info.wait_for_publish(timeout=2.0)` sebelum `disconnect()`.
5. **Catatan minor `README.md:174`:** Menyebut simulator dan ESP32 memakai `client id` yang sama; faktanya `client_id` berbeda (`mini-pabrik-simulator` vs `mini-pabrik-konveyor1-<mac>`), yang sama adalah topiknya (tetap benar tidak boleh dijalankan bersamaan).

### (e) Konfigurasi Docker / Mosquitto / Node-RED yang Akan Gagal Dijalankan

1. **BUG KRITIS — Perintah `mosquitto_passwd` di `README.md:78` menulis `passwd` ke folder salah → Mosquitto crash loop:**
   - `README.md:78` menulis `-v "${PWD}:/mosquitto/config"`, sehingga file dibuat di `./passwd`, **bukan** `./mosquitto/passwd`. (Bandingkan dengan `mosquitto/aclfile:10` yang benar memakai `"${PWD}/mosquitto:/mosquitto/config"`).
   - Saat `docker compose up -d`, volume `./mosquitto/passwd:/mosquitto/config/passwd:ro` tidak menemukan file lalu Docker membuat **direktori kosong** `./mosquitto/passwd` → Mosquitto langsung gagal start (`Is a directory`).
   - *Perbaikan:* Ubah `README.md:78` menjadi `-v "${PWD}/mosquitto:/mosquitto/config"`.
2. **BUG NYATA — Bind-mount file tunggal `flows.json` & `flows_cred.json` di atas volume `/data` (`docker-compose.yml:24-27`):**
   - Memasang `- ./nodered/flows.json:/data/flows.json` dan `- ./nodered/flows_cred.json:/data/flows_cred.json` di atas `nodered_data:/data` akan menyebabkan tombol **Deploy** di editor Node-RED gagal (`EBUSY: resource busy or locked`) karena Node-RED menyimpan flow lewat *atomic rename*.
   - *Perbaikan:* Mount satu folder khusus atau salin file awal di `Dockerfile` / entrypoint (hanya jika belum ada di `/data`), atau jalankan dengan `flows.json` di mount direktori `/data` langsung (tanpa named volume tumpang tindih).
3. **Startup race pada first boot (`docker-compose.yml`):**
   - `influxdb` tidak memiliki `healthcheck` (`influx ping`) dan `telegraf`/`grafana` hanya memakai `depends_on` biasa tanpa `condition: service_healthy`. Saat inisialisasi pertama InfluxDB (`DOCKER_INFLUXDB_INIT_MODE=setup`), Telegraf mulai lebih dulu dan gagal menulis metrik awal. (Juga `influxdb` tidak perlu `depends_on: mosquitto`).

### (f) Pemeriksaan Rahasia yang Ter-commit

- **Tidak ada rahasia asli yang bocor saat ini:** `.env`, `mosquitto/passwd`, dan `firmware/include/secrets.h` tidak ada di repo dan sudah masuk `.gitignore`. Nilai di `.env.example` dan `secrets.example.h` berupa placeholder.
- **JEBAKAN KEAMANAN NYATA — `nodered/flows_cred.json` ikut dilacak Git dan TIDAK masuk `.gitignore`:**
  - Saat ini isinya masih placeholder `"ganti_password_anda"`. Namun `README.md:83-88` menyuruh user mengedit langsung `nodered/flows_cred.json` dengan password MQTT asli (plaintext karena `credentialSecret: false`). Jika user kemudian menjalankan `git commit`, **password MQTT asli akan ikut ter-commit ke Git**.
  - *Perbaikan:* Ganti file template yang di-commit menjadi `nodered/flows_cred.example.json` dan tambahkan `nodered/flows_cred.json` ke `.gitignore` (sama seperti `.env` dan `secrets.h`), atau manfaatkan substitusi variabel lingkungan `${MQTT_USER}` / `${MQTT_PASS}` di Node-RED.

---

## JS-M01 (`raja-iot-mekatronika/jobsheet/JS-M01-modbus-rtu-rs485.md`)

**Status umum:** **Sangat baik — tidak ada *hard compile error*, tidak ada bug fatal hardware/protokol, dan patuh kontrak.** Hanya ada beberapa perbaikan kecil–sedang untuk meningkatkan keandalan non-blocking, konsistensi keamanan dengan roadmap/capstone, dan kelengkapan keselamatan.

### Yang Sudah Terverifikasi Benar
- **Protokol Modbus & XY-MD02:** Memakai fungsi **`0x04`** (`readInputRegisters`) pada alamat `0x0001` (`int16_t` / 10,0 °C) dan `0x0002` (`uint16_t` / 10,0 %RH), 9600 8N1. Kedua contoh CRC-16 di §3 sudah diverifikasi tepat: `01 04 00 01 00 02` → **`20 0B`** dan `01 04 04 00 F6 02 26` → **`9B 0C`**.
- **Wiring 3,3 V & keselamatan MAX485:** Pilihan utama memakai **MAX3485/SP3485 3,3 V** langsung ke GPIO16; alternatif MAX485 5 V wajib pembagi `1 kΩ / 2 kΩ` pada `RO → GPIO16` (menghasilkan ~3,33 V).
- **Kecocokan tabel pin, kode, dan Peta Pin Standar:** `RX2 = GPIO16`, `TX2 = GPIO17`, `DE/RE = GPIO4` cocok 100% antara teks, skema, tabel pin, kode, dan `_rencana.md`.
- **Kompatibilitas ESP32 Core 3.x:** `Serial2.begin(9600, SERIAL_8N1, PIN_RX2, PIN_TX2)`, `Serial2.flush()` di `postTransmission`, `WiFi.h`, `PubSubClient` v2.8, dan `ModbusMaster` v2.0.1 tidak memiliki *breaking change* kompilasi.
- **Kontrak topik & payload:** Patuh pada `pabrik/lab/xymd02/telemetry` dan `pabrik/lab/xymd02/status` (LWT retained `online`/`offline`), JSON memiliki `ts_ms` & `quality` (`good`/`fault`), dan saat gagal baca tidak mengirim angka lama/palsu (`"value":null,"unit":null,"quality":"fault"`).

### Temuan Perbaikan (Kecil–Sedang)

1. **Blocking `mqtt.connect()` hingga 15 detik saat broker tidak terjangkau (`kelolaMqtt`, baris 366 & 468):**
   - `PubSubClient` v2.8 memiliki `socketTimeout` bawaan **15 detik**. Saat komputer broker mati atau port 1883 di-DROP firewall, `mqtt.connect(...)` memblokir `loop()` hingga 15 detik—bertentangan dengan klaim non-blocking dan interval baca Modbus 5 detik (Tujuan #8 & Langkah E.4).
   - *Perbaikan:* Tambahkan `mqtt.setSocketTimeout(2);` (dan `klienJaringan.setTimeout(2);`) di `setup()`.

2. **Inkonsistensi autentikasi Mosquitto dengan `00-roadmap-raja-iot.md` & Capstone (baris 216, 366):**
   - JS-M01 memakai `allow_anonymous true` dan `mqtt.connect(ID_KLIEN, nullptr, nullptr, ...)` dengan `willQos = 0`. Padahal di `00-roadmap-raja-iot.md` Tingkat 2 (sebelum M01 di Tingkat 3), siswa sudah belajar Mosquitto ber-password (bukan anonymous), dan `TOPICS.md` capstone mewajibkan auth + LWT QoS 1.
   - *Perbaikan:* Sediakan konstanta opsional `USER_MQTT`/`PASS_MQTT` (atau langsung pakai contoh `mosquitto_passwd` sesuai Tingkat 2) dan ubah `willQos` dari `0` menjadi `1`.

3. **Catatan `ts_ms = millis()` saat naik ke Capstone/InfluxDB (baris 107, 421):**
   - Untuk praktikum mandiri JS-M01, `millis()` sudah dijelaskan jujur. Tambahkan 1 catatan singkat agar saat disambungkan ke **Capstone (Telegraf/InfluxDB 2)**, `ts_ms` diubah ke epoch Unix ms (via NTP) agar tidak tercatat sebagai tahun 1970.

4. **Kelengkapan keselamatan & catatan hardware minor:**
   - **Proteksi port USB komputer (rangkaian non-isolasi 12 VDC):** Tambahkan instruksi pada Catatan Keselamatan / Langkah C.6 untuk memeriksa tegangan pada jalur `RO`/`3V3` dengan multimeter **sebelum** mencolokkan USB laptop, karena salah sambung +12 V saat *common ground* dapat merusak port USB komputer.
   - **Peringatan CT pada PZEM-016 (baris 133):** Tambahkan 1 frasa bahwa sekunder trafo arus (CT) tidak boleh dibiarkan terbuka (*open-circuit*) saat kabel primer berarus.
   - **Tegangan `VIN` DevKit V1 pada alternatif MAX485 5 V (baris 191):** Tambahkan catatan di Troubleshooting bahwa saat dicatu USB, pin `VIN` banyak board DevKit V1 hanya ~4,6–4,7 V (di bawah min datasheet MAX485 4,75 V), sehingga MAX3485 3,3 V tetap jauh lebih andal.
   - **Kode `setup()` saat `PAKAI_DE_RE == false` (baris 456–457):** Sebaiknya bungkus `pinMode(PIN_DE_RE, OUTPUT); digitalWrite(PIN_DE_RE, LOW);` dalam `if (PAKAI_DE_RE)` agar GPIO4 benar-benar bebas saat memakai modul *auto-direction*.

---

## JS-M02, JS-M04, dan JS-M05

### JS-M02 (`jobsheet/JS-M02-sensor-4-20ma.md`)

**Status umum:** **Baik — tidak ada *hard compile error*, rangkaian 4–20 mA + shunt 150 Ω 0,1% + ADS1115 3,3 V + proteksi aman, pin (`21/22`) dan kontrak topik (`pabrik/lab/tangki1/...`) patuh 100%.**

- **Temuan sedang (Bug Runtime):**
  - **I2C ADS1115 terlepas di tengah jalan tidak memicu `FAULT_ADC` (`bacaDanKirim()`, baris 369–383):** Setelah `adsTersedia` bernilai `true`, program tidak pernah mengecek ulang koneksi I2C sebelum `ads.readADC_SingleEnded(0)`. Pada `Adafruit_ADS1X15`, bila kabel SDA/SCL lepas saat berjalan, pembacaan tetap mengembalikan angka (`0` atau `0xFFFF`) sehingga fault dilaporkan keliru sebagai `FAULT_PUTUS` (`0,000 mA`) alih-alih `FAULT_ADC`.
  - *Perbaikan:* Cek `Wire.beginTransmission(ALAMAT_ADS1115); if (Wire.endTransmission() != 0) adsTersedia = false;` sebelum `ads.readADC_SingleEnded(0)`.
- **Temuan kecil:**
  - Langkah Kerja B.4 belum menyertakan contoh perintah `mosquitto_passwd` + konfigurasi `allow_anonymous false` (berbeda dari M03/M05).
  - Pada pengujian 20 mA, anjurkan siswa memverifikasi apakah arus bocor TVS 3,3 V pada ~3,0–3,15 V menimbulkan *voltage drop* berarti lewat resistor seri 1 kΩ.

### JS-M04 (`jobsheet/JS-M04-pid-motor-dc-encoder.md`)

**Status umum:** **Baik secara teori, API LEDC Core 3.x (`ledcAttach`), peta pin (`34/35` + pull-up 10 kΩ, `25/26/27/33`), dan kontrak topik (`pabrik/lab/motordc1/...`), tetapi ada 1 bug runtime KRITIS pada penjadwal PID.**

- **Temuan KRITIS (Bug Runtime PID & Fail-safe):**
  - **Lonjakan RPM palsu & burst loop PID pasca jeda reconnect MQTT 2 detik (`loop()`, baris 579–594):** Kode memakai penjadwal `kontrolSebelumnya += INTERVAL_KONTROL_MS` (20 ms), sementara saat broker mati (Langkah Kerja E.8), `hubungkanMqtt()` dapat memblokir hingga **2.000 ms** (`mqtt.setSocketTimeout(2)`). Begitu kembali ke `loop()`:
    1. Iterasi pertama membaca 2 detik akumulasi pulsa encoder lalu membaginya dengan `TS = 0,02 s` → **`rpmSaatIni` melonjak ~100× palsu** (mis. 6.000 RPM) → aksi derivatif membanting PWM ke `-255` (reverse penuh secara tiba-tiba).
    2. 99 iterasi berikutnya langsung dieksekusi berturut-turut dalam ~2 ms dengan `jumlahPulsa = 0` (`rpmSaatIni = 0` 99×) → `integral` langsung membengkak setara 2 detik dan `telemetriSebelumnya += ...` memicu burst paket.
  - *Perbaikan:* Bila `sekarang - kontrolSebelumnya >= 2 * INTERVAL_KONTROL_MS`, resinkronisasi `kontrolSebelumnya = sekarang` (serta `telemetriSebelumnya = sekarang`, `serialSebelumnya = sekarang`) dan hitung memakai `dt` aktual atau lewati satu siklus transisi pasca-jeda; pertimbangkan juga tidak memanggil `hubungkanMqtt()` berulang saat motor sedang berputar.
- **Temuan keselamatan & kecil:**
  - **Potensi *auto-restart* jika E-stop ditekan-lepas < 2 detik:** Karena ESP32 tidak membaca kontak bantu E-stop, pelepasan tombol E-stop sebelum `periksaStall()` (2 detik) membuat `STBY` kembali `HIGH` dan motor langsung menyentak berputar. Tegaskan di Catatan Keselamatan bahwa tombol E-stop wajib bertipe **latching (putar untuk melepas)** dan `setpoint = 0` harus dikirim sebelum melepas E-stop.
  - `mqtt.subscribe(TOPIK_CMD)` (baris 505) sebaiknya diberi argumen QoS 1 (`mqtt.subscribe(TOPIK_CMD, 1)`).
  - Catatan minor: `gpio_get_level()` di `IRAM_ATTR isrEncoder()` aman selama tidak ada penulisan flash (NVS/OTA), namun perlu diperhatikan bila dikembangkan dengan NVS/OTA.

### JS-M05 (`jobsheet/JS-M05-getaran-predictive-maintenance.md`)

**Status umum:** **Sangat baik — tidak ada *hard compile error*, API `arduinoFFT` v2.x tepat, konfigurasi register MPU6050 (`DLPF=0`, `SMPLRT_DIV=7` → 1 kHz, ±4 g = 8192 LSB/g) tepat, skala Hann `4/N` tepat, kejujuran ISO 10816/20816 sangat baik, pin (`21/22`) dan kontrak topik (`pabrik/lab/getaran1/...`) patuh 100%.**

- **Temuan sedang (Bug Runtime):**
  - **Jitter 1 slot 1 ms memicu `sensor_error` palsu + baca 6 byte padahal hanya butuh 2 byte (`ambilBlokSampel()`, baris 410–413; `bacaPercepatanZ()`, baris 387; `loop()`, baris 580):** Pada ESP32 dengan Wi-Fi aktif, preemption FreeRTOS/interupsi Wi-Fi sesekali dapat menunda satu iterasi >1 ms. Kode langsung memanggil `tandaiSensorError()` (memublikasikan `state: fault` & `alarm: sensor_error`) padahal MPU6050 sehat. Selain itu `bacaPercepatanZ()` membaca 6 byte mulai `0x3B` padahal hanya memakai 2 byte sumbu Z (`0x3F`–`0x40`), memperbesar peluang telat slot I2C.
  - *Perbaikan:* Pisahkan galat I2C (langsung `sensor_error`) dari telat slot timing (cukup buang blok dan ulangi; picu fault hanya jika gagal beruntun ≥3×), serta baca 2 byte langsung dari register `REG_ACCEL_ZOUT_H = 0x3F`.
- **Temuan kecil:**
  - Langkah Kerja D.2 (baris 286) lupa menyuruh mengganti `USER_MQTT` dan `PASS_MQTT` (dan tambahkan `rc=5` autentikasi di Tabel Troubleshooting).
  - Tambahkan `delay(50)` singkat setelah `tulisRegister(REG_PWR_MGMT_1, 0x01)` agar MPU6050 stabil setelah bangun dari mode sleep.

---

## Capstone (verifikasi) (`raja-iot-mekatronika/capstone-mini-scada/`)

**Status verifikasi:** **SEMUA temuan kritis dari review Task 4 telah diverifikasi benar-benar diperbaiki.**

| Area Temuan Task 4 | Status | Verifikasi |
|---|---|---|
| (a1) `config.h` & `safety.cpp` kurang `#include <Arduino.h>` | ✅ Diperbaiki | Keduanya kini meng-include `<Arduino.h>`. |
| (a2) `WifiMqtt::mqttConnected() const` vs `PubSubClient::connected()` | ✅ Diperbaiki | `const` dihapus di `wifi_mqtt.h` & `wifi_mqtt.cpp`. |
| (a3) `ArduinoOTA.begin()` sebelum Wi-Fi tersambung | ✅ Diperbaiki | `otaAllowed` mensyaratkan `net.wifiConnected()`. |
| (a4) WDT 5 s reboot di tengah flash OTA | ✅ Diperbaiki | `safety::watchdogFeed()` dipanggil di `onStart`/`onProgress`/`onEnd`/`onError` (`ota.cpp`). |
| (a5) `PubSubClient` `socketTimeout` 15 s > WDT 5 s | ✅ Diperbaiki | `mqtt_.setSocketTimeout(2)` terpasang di `wifi_mqtt.cpp:29`. |
| (b1–b4) State machine `ESTOP→reset` saat `!sensorOk_`, `count` saat `ESTOP` ditekan, kirim ulang `MODBUS_FAIL`, debounce `PIN_ESTOP` | ✅ Diperbaiki | `conveyor.cpp` & `sim_pabrik.py` sinkron (`IDLE` jika `sensorOk_`, selainnya `FAULT`; `count` tidak terhapus saat `ESTOP` masih ditekan); `onMqttConnected()` & `active_alarm_msgs()` mengirim ulang `MODBUS_FAIL`; `safety.cpp` berdebounce 30 ms. |
| (c1–c2) Modbus XY-MD02 fungsi `0x04` & peringatan MAX485 3,3 V | ✅ Diperbaiki | `modbus_sensor.cpp:33,58` memakai `0x04`; `README.md:237` & `config.h:15` memberi peringatan wajib 3,3 V / MAX3485 atau pembagi tegangan. |
| (d1, d3, d4) Telegraf `json_v2`, Grafana Panel 1/8, `sim_pabrik.py` `wait_for_publish` | ✅ Diperbaiki | `telegraf.conf` memakai `json_v2` valid (`path="@this"`, `disable_prepend_keys=true`, `timestamp_key="ts_ms"`, `timestamp_format="unix_ms"`); Grafana Panel 1 memakai value mappings & Panel 8 memakai `sort(desc: true)`; `sim_pabrik.py:372-378` memanggil `wait_for_publish(timeout=2.0)`. |
| (d2) Firmware `ts_ms` resolusi milidetik | ✅ Diperbaiki (dengan catatan) | `main.cpp` memakai `gettimeofday()` + `time_synced`; fallback `millis()` (1970 saat lab tanpa NTP) sudah didokumentasikan jujur di `README.md`. |
| (e1–e3) `README` `mosquitto_passwd`, Node-RED mount folder, `healthcheck` `influxdb` | ✅ Diperbaiki | `README.md:78` memakai `"${PWD}/mosquitto:/mosquitto/config"`; `docker-compose.yml` mount `./nodered:/data` & menambahkan `healthcheck` `influx ping` + `condition: service_healthy`. |
| (f1) `nodered/flows_cred.json` dilacak Git | ✅ Diperbaiki | Diganti `nodered/flows_cred.example.json` di repo; `nodered/flows_cred.json` masuk `.gitignore`. |

**Catatan kecil tersisa (non-kritis):**
- `README.md:274` menulis *"Simulator selalu memakai waktu sistem (`time_synced: true`)"*, padahal `sim_pabrik.py` tidak menyertakan field `time_synced` di payload JSON (hanya firmware yang mengirimnya).
- `README.md:237` mencontohkan pembagi `10 kΩ / 20 kΩ` untuk RO MAX485, sedangkan JS-M01 memakai `1 kΩ / 2 kΩ` (rasio 2/3 sama dan keduanya aman; `1 kΩ / 2 kΩ` lebih tahan kapasitansi parasitik).

---

## Catatan Ketua: Status Akhir Temuan (22 Desember 2026)

Semua temuan di dokumen ini sudah ditindaklanjuti dan diverifikasi ulang oleh ketua:

| Bagian | Diperbaiki oleh | Status |
|---|---|---|
| Roadmap | Claude | Semua temuan diterapkan (CP1E-N/CP2E-N, daftar belanja dan komponen proteksi, pola topik, keselamatan PE/MCB/no-auto-restart, Git di tingkat 1, InfluxDB/Grafana ke tingkat 4, sinkron bab 01) |
| Capstone | Qoder | Semua temuan kritis diperbaiki dan diverifikasi wakil; catatan kecil (`time_synced`, pembagi 1 k/2 k) juga beres |
| JS-M01 | Kimi-1, lalu Claude | Socket timeout, autentikasi MQTT, catatan NTP, catatan keselamatan USB/VIN/CT |
| JS-M02 | Qoder | Cek ACK I2C → `FAULT_ADC`, langkah `mosquitto_passwd`, catatan arus bocor TVS |
| JS-M03 | Antigravity (migrasi), review Claude | Kontrak topik penuh; `setPinsInverted` EN aktif-LOW diperbaiki |
| JS-M04 | Qoder | Resinkron penjadwal PID setelah jeda, reconnect hanya saat setpoint 0, subscribe QoS 1, e-stop latching |
| JS-M05 | Claude | Baca 2 byte Z (0x3F), slot telat dibedakan dari galat I2C (fault setelah 3 blok berturut-turut), `delay(50)` setelah wake, autentikasi, troubleshooting `rc=5` |

Keputusan tambahan ketua: panggilan `setTimeout()` pada `WiFiClient` dihapus di semua file karena satuannya ambigu di core 3.x; cukup `mqtt.setSocketTimeout(2)` (pasti detik).

**Belum dilakukan:** kompilasi (Arduino IDE / `pio run`), `pytest`, `docker compose up`, dan uji hardware. Mesin penyusun tidak punya alat-alat tersebut.

**Pembaruan 22 Desember 2026 (setelah alat terpasang):** JS-M01–M05 lolos kompilasi tanpa error/warning pada core esp32 3.3.13 dan 4.0.0; firmware capstone `pio run` SUCCESS; simulator `pytest` 19 passed. Kompilasi menemukan dan memperbaiki 2 masalah baru: `enum HasilBlok` di JS-M05 harus dideklarasikan sebelum fungsi pertama (prototipe otomatis Arduino IDE), dan `++`/`--` pada variabel volatile di JS-M04 (usang di C++20). `FW_VERSION` dipindah dari `secrets.example.h` ke `config.h`. Docker dan uji hardware belum.
