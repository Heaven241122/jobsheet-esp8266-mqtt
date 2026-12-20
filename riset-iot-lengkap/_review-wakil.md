# Review Teknis Wakil Ketua (`02`, `03`, `08`, `09`)

Review difokuskan pada kesalahan teknis nyata (angka, satuan, spesifikasi perangkat, asumsi biaya/arsitektur, klaim usang, dan kontradiksi antarbab). Tidak ada file bab yang diubah.

---

## Ringkasan Eksekutif Temuan

- **Kritis / Tinggi (5 temuan)**:
  1. `03-konektivitas.md` (baris 136–138): Salah pemisah desimal/satuan frekuensi Indonesia (`2.400–2.4835 GHz`, `5.150–5.350 ... GHz`, `5.925–6.425 GHz`) → terbaca 1.000× lebih besar dalam ejaan Indonesia.
  2. `09-operasional-ekonomi.md` (baris 145–154): Kontradiksi arsitektur & biaya pada studi kasus TCO (20 node berharga Rp250 rb/unit + 1 gateway lokal Rp1,5 jt, tetapi tetap membayar 20 kartu SIM M2M/bulan).
  3. `08-firmware-embedded.md` (baris 90 vs 127): Kesalahan teknis & kontradiksi internal bahwa `delay(5000)` memicu *watchdog reset* di ESP8266.
  4. `08-firmware-embedded.md` (baris 224): Klaim Wokwi mendukung simulasi ESP8266 secara bawaan (tidak benar).
  5. `02-hardware.md` (baris 29): Pernyataan tentang keluarga radio STM32 menyiratkan ada STM32 ber-Wi-Fi bawaan dan melewatkan STM32WL (LoRa terintegrasi).
- **Sedang (4 temuan)** dan **Rendah (4 temuan)**: rincian lengkap di bawah, termasuk sinkronisasi antarbab (`03` vs `06` soal Permenkomdigi 2/2025, serta `08` vs `06` soal SRAM/DRAM ESP32).

---

## Daftar Temuan Rinci

### 1. `08-firmware-embedded.md`

| File | Baris / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `08-firmware-embedded.md` | **Baris 90** (`delay(5000)` ... *"di ESP8266 bahkan bisa memicu watchdog reset bila terlalu lama tanpa memberi kesempatan tumpukan Wi-Fi berjalan"*) vs **Baris 127** (*"ESP8266: punya software WDT (±3 detik) dan hardware WDT (±8 detik); `yield()`/`delay()` memberi kesempatan sistem"*) | **Kesalahan teknis & kontradiksi internal.** Pada Arduino Core ESP8266, `delay()` secara internal memanggil `yield()` sehingga tetap melayani tumpukan Wi-Fi dan mereset WDT; `delay(5000)` **tidak** memicu WDT reset (seperti tertulis benar di baris 127). Yang memicu WDT reset di ESP8266 adalah *busy-wait loop* panjang (mis. `while (!siap) {}`) atau komputasi blokir tanpa `yield()`/`delay()`. | Perbaiki baris 90: tekankan bahwa `delay(5000)` memblokir kode aplikasi (tombol tidak terbaca, `mqtt.loop()` tidak dipanggil sehingga sesi MQTT dapat putus), sedangkan *loop* blokir tanpa `yield()`/`delay()` itulah yang memicu *watchdog reset* di ESP8266. | **Tinggi** |
| `08-firmware-embedded.md` | **Baris 224**: *"Wokwi (ESP32/ESP8266/Arduino di browser, mendukung Wi-Fi & MQTT)"* | **Klaim salah.** Simulator Wokwi **tidak memiliki dukungan resmi/bawaan untuk ESP8266** (hanya keluarga ESP32, Arduino Uno/Mega/Nano, RP2040/RP2350, STM32). Siswa SMK yang mencari ESP8266 di Wokwi akan kebingungan. | Hapus `ESP8266` menjadi *"Wokwi (ESP32/Arduino/RP2040/STM32 di browser; mendukung Wi-Fi & MQTT pada ESP32)"*. | **Tinggi** |
| `08-firmware-embedded.md` | **Baris 21**: *"ESP32 ±320 KB SRAM internal (sebagian dipakai Wi-Fi/BT)"* | **Ketidaktepatan spesifikasi & inkonsistensi antarbab.** ESP32 klasik memiliki **520 KB total SRAM internal** (~320 KB DRAM untuk data/heap + ~200 KB IRAM). Menulis "±320 KB SRAM internal" menyamakan DRAM dengan total SRAM dan berbeda dari Bab 06 (`~400–520 KB SRAM`). | Perjelas menjadi: *"ESP32 klasik memiliki 520 KB SRAM internal (±320 KB DRAM untuk data/heap, sebagian dipakai Wi-Fi/BT)"*. | **Sedang** |
| `08-firmware-embedded.md` | **Baris 199**: *"SmartConfig / ESP-Touch dan BLE provisioning"* | **Konteks usang (2026).** SmartConfig/ESP-Touch bergantung pada paket *broadcast/multicast* 2,4 GHz yang sering gagal pada router modern (WPA3, isolasi klien, *band steering*) dan dibatasi kebijakan OS ponsel modern; Espressif kini lebih merekomendasikan BLE atau SoftAP (`wifi_provisioning`). | Tambahkan catatan singkat bahwa SmartConfig/ESP-Touch bersifat *legacy* dan kurang andal pada router/ponsel modern, sehingga BLE atau SoftAP lebih disarankan. | **Rendah** |

*Catatan verifikasi Bab 08*: Perhitungan umur baterai di baris 186–188 (`(3×150 + 597×0,02)/600 = 0,77 mA → ~2.600 jam ≈ 108 hari`), API ESP-IDF (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`, `esp_ota_mark_app_valid_cancel_rollback()`), USB-JTAG pada ESP32-C3/S3/C6, dan aturan `GPIO16 → RST` pada ESP8266 sudah **benar**.

---

### 2. `09-operasional-ekonomi.md`

| File | Baris / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `09-operasional-ekonomi.md` | **Baris 145–146 & 154**: CAPEX *"20 node ... Rp5.000.000"* (≈ Rp250 rb/node) + *"Gerbang atau server lokal Rp1.500.000"*, tetapi OPEX *"SIM M2M: 20 × Rp15.000 × 12 = Rp3.600.000"* | **Kontradiksi arsitektur & biaya yang tidak realistis.** Bila 20 node memakai arsitektur lokal (Wi-Fi/LoRa, ~Rp250 rb/node sesuai BOM §3.1) menuju 1 gerbang lokal (Rp1,5 jt), yang butuh kartu SIM/internet hanyalah **1 gerbang**, bukan 20 SIM M2M. Sebaliknya, bila 20 node masing-masing seluler (20 SIM M2M), tidak perlu gerbang lokal Rp1,5 jt dan harga node seluler tidak mungkin Rp250 rb/unit (modul modem seluler NB-IoT/LTE-M/4G + slot SIM + antena saja umumnya Rp200–500 rb sebelum MCU, sensor, daya, dan enklosur). | Konsistenkan studi kasus dengan memilih salah satu: **(A)** 20 node Wi-Fi/LoRa (~Rp250 rb/unit) + 1 gerbang Rp1,5 jt + 1 paket SIM/internet gerbang; **atau (B)** 20 node seluler langsung tanpa gerbang lokal dengan CAPEX node realistis (mis. Rp500–700 rb/node), lalu hitung ulang CAPEX, OPEX, TCO, ROI, dan *payback*. | **Kritis** |
| `09-operasional-ekonomi.md` | **Baris 166 vs 175**: Baris 166 memakai penyebut `investasi awal` (CAPEX Rp10 jt → ROI tahun ke-1 `11,25%`), sedangkan baris 175 memakai penyebut `TCO` Rp37 jt (ROI 3 tahun `63,2%`). | **Inkonsistensi definisi penyebut ROI tanpa penjelasan.** Aritmetikanya benar, tetapi perubahan basis penyebut dari CAPEX ke TCO tanpa keterangan dapat membingungkan siswa SMK saat latihan PKK (jika memakai rumus baris 166 untuk 3 tahun, hasilnya `(60,375 - 27 - 10) / 10 = 233,75%`). | Tambahkan satu kalimat penjelas bahwa ROI tahun ke-1 dihitung terhadap investasi awal (CAPEX), sedangkan ROI 3 tahun dihitung terhadap total biaya (TCO) sebagai ukuran konservatif, agar siswa memahami perbedaan basis perhitungannya. | **Sedang** |

*Catatan verifikasi Bab 09*: Perhitungan *store-and-forward* (100 B/menit = 144.000 B/hari = 4,32 juta B/30 hari), angka *Global E-waste Monitor 2024* (62 juta ton pada 2022; 22,3% daur ulang formal), penjumlahan BOM/CAPEX/OPEX/TCO/payback/sensitivitas, serta referensi NIST SP 800-88 Rev. 2 (terbit September 2025) dan URL ISO/IEC 17025:2017 (`66912.html`) sudah **benar**.

---

### 3. `02-hardware.md`

| File | Baris / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `02-hardware.md` | **Baris 29**: *"STM32WB/WBA menambahkan radio nirkabel; varian lain tidak otomatis memiliki Wi-Fi, BLE, atau LoRa. LoRa umumnya memerlukan transceiver atau modul tambahan."* | **Kesalahan faktual keluarga chip STM32.** (1) Kalimat *"varian lain tidak otomatis memiliki Wi-Fi..."* menyiratkan bahwa ada MCU tunggal STM32 dengan **Wi-Fi bawaan terintegrasi**—padahal STMicroelectronics tidak memproduksi MCU STM32 tunggal ber-Wi-Fi terintegrasi (ST memakai modul koprosesor eksternal seperti seri ST67W atau modul pihak ketiga). (2) Sebaliknya, ST justru punya seri **STM32WL** dengan radio **sub-GHz/LoRa terintegrasi**, yang terlewat disebut sementara hanya STM32WB/WBA (2,4 GHz BLE/802.15.4) yang dicantumkan. | Perbaiki menjadi: *"STM32WB/WBA menambahkan radio 2,4 GHz (BLE/IEEE 802.15.4) dan STM32WL mengintegrasikan radio sub-GHz/LoRa; sebagian besar varian STM32 lain tidak memiliki radio bawaan, dan untuk Wi-Fi tetap memerlukan modul atau koprosesor tambahan (mis. seri ST67W atau modul eksternal)."* | **Tinggi** |
| `02-hardware.md` | **Baris 35**: *"RP2040 memiliki dua inti Cortex-M0+ hingga 133 MHz"* | **Spesifikasi agak usang (minor).** Spesifikasi awal RP2040 memang 133 MHz, tetapi Raspberry Pi telah secara resmi mengesahkan operasi hingga **200 MHz** sejak Pico SDK 2.1.1 (dengan tegangan inti ≥ 1,15 V). | Ubah menjadi *"nominal 133 MHz (secara resmi didukung hingga 200 MHz pada Pico SDK terbaru)"*. | **Rendah** |

*Catatan verifikasi Bab 02*: Spesifikasi varian ESP8266/ESP32/C3/S3/C6, nRF52832/52840, RP2350 (520 KB SRAM, 150 MHz, Cortex-M33/Hazard3), Arduino UNO R3/R4, Raspberry Pi 5 (BCM2712 2,4 GHz, 5 V/5 A, GPIO 3,3 V), tabel bus (I²C/SPI/UART/1-Wire/CAN), perhitungan anggaran daya baris 104 (`2,02 mA → ~49 hari`), dan rujukan TI `tidu235` sudah **benar**.

---

### 4. `03-konektivitas.md`

| File | Baris / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `03-konektivitas.md` | **Baris 136–138**: `2.400–2.4835 GHz`, `5.150–5.350 dan 5.725–5.825 GHz`, `5.925–6.425 GHz` | **Kesalahan satuan / pemisah desimal (meleset 1.000× dalam ejaan Indonesia).** Seluruh dokumen memakai format Indonesia (koma untuk desimal, titik untuk ribuan: `2,4 GHz`, `1.200 m`, `921,4 dan 921,6 MHz` di baris 139 tepat di bawahnya). Penulisan `2.400–2.4835 GHz` mencampur format Inggris dengan teks Indonesia, sementara `5.150–5.350 GHz` dan `5.925–6.425 GHz` terbaca sebagai 5.150 GHz dan 5.925 GHz (orde THz). | Ubah ke satuan MHz (konsisten dengan baris 139 & teks Permenkomdigi): `2.400–2.483,5 MHz`, `5.150–5.350 dan 5.725–5.825 MHz`, `5.925–6.425 MHz` — **atau** pakai koma desimal bila tetap GHz (`2,400–2,4835 GHz`, `5,150–5,350 dan 5,725–5,825 GHz`, `5,925–6,425 GHz`). | **Kritis** |
| `03-konektivitas.md` | **Baris 117**: `\| Wi-Fi 4/6 \| 2,4; 5; 6 GHz sesuai generasi \|` | **Inkonsistensi teknis internal.** Wi-Fi 4 dan Wi-Fi 6 hanya beroperasi di 2,4/5 GHz; pita **6 GHz** baru hadir di **Wi-Fi 6E** (dan Wi-Fi 7), sesuai penjelasan yang benar di §2.1 baris 39 dan §8 baris 138. | Ubah label baris tabel dari `Wi-Fi 4/6` menjadi `Wi-Fi 4/6/6E`. | **Sedang** |
| `03-konektivitas.md` | **Baris 73**: *"Sigfox adalah layanan LPWAN berbasis jaringan operator..."* | **Konteks kurang mutakhir (2026).** Tidak menyebutkan bahwa Sigfox SA telah diakuisisi oleh **UnaBiz** pada April 2022 dan kini berkembang sebagai teknologi terbuka **Sigfox 0G** yang terkonvergensi dengan ekosistem LPWAN lain. | Tambahkan satu kalimat bahwa pasca-akuisisi oleh UnaBiz (2022), teknologi ini dikelola sebagai **Sigfox 0G** dengan pustaka perangkat yang dibuka ke publik. | **Rendah** |
| `03-konektivitas.md` | **Baris 107 & 128**: *"100 m per kanal"* (Ethernet tembaga) | **Terjemahan istilah membingungkan.** Terjemahan harfiah dari *"channel"* (TIA-568) menjadi *"kanal"* di tengah bab radio dapat disalahartikan sebagai kanal frekuensi. | Ganti menjadi *"100 m per segmen kabel"* (atau *"100 m per tautan/segmen kabel"*). | **Rendah** |

*Catatan verifikasi Bab 03*: Permenkominfo No. 2/2023 jo. Permenkomdigi No. 2/2025 (termasuk penambahan 5.925–6.425 MHz dan URL JDIH `katalog/949`), kanal bawaan LoRaWAN AS923-2 (`921,4` dan `921,6 MHz`, lebar 125 kHz), RP002-1.0.5, 3GPP Rel-17 RedCap & NTN, BLE LE 1M/2M/Coded, Zigbee/Thread 250 kb/s, dan Sigfox 12 byte / 100–600 b/s sudah **benar**.

---

## Sinkronisasi Antarbab (Lintas Dokumen)

| File Terkait | Lokasi / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `03-konektivitas.md` vs `06-keamanan-standar-regulasi.md` | Bab 03 baris 132 (*Permenkominfo 2/2023 jo. Permenkomdigi 2/2025*) vs Bab 06 bagian 6.3 (*Perdirjen SDPPI 3/2019* + `[aturan pengganti terbaru: perlu verifikasi]`) | Bab 03 sudah memuat payung hukum Izin Kelas terbaru (Permenkominfo 2/2023 jo. Permenkomdigi 2/2025), sedangkan Bab 06 masih mencantumkan rujukan lama 2019 dengan tag verifikasi. | Sinkronkan Bab 06 bagian 6.3 agar merujuk Permenkominfo No. 2 Tahun 2023 jo. Permenkomdigi No. 2 Tahun 2025 (tetap jaga tanda `[perlu verifikasi]` hanya untuk angka batas EIRP detail jika belum dikutip langsung dari lampiran resmi). | **Sedang** |
| `08-firmware-embedded.md` vs `06-keamanan-standar-regulasi.md` | Bab 08 baris 21 (`ESP32 ±320 KB SRAM internal`) vs Bab 06 (`~400–520 KB SRAM`) | Pembaca mendapati dua angka SRAM ESP32 berbeda antarbab tanpa penjelasan beda *total SRAM* (520 KB) vs *DRAM* (~320 KB). | Seragamkan penyebutan di Bab 08 dan Bab 06 (lihat usulan pada Bab 08 di atas). | **Sedang** |

*(Catatan editorial non-teknis untuk ketua saat finalisasi: format judul H1 berbeda antarbab—`# Perangkat Keras IoT`, `# Bab 06: ...`, `# 08 · ...`, `# Bab 9 — ...`—serta pemakaian tautan URL di Sumber Rujukan berbeda antara Bab 02/03/09 yang memakai hyperlink vs Bab 06/08 yang tanpa URL.)*


---

## Review Tambahan (`05`, `00-README`, `99-glosarium`)

Review cepat difokuskan murni pada kesalahan teknis nyata dan ketidakkonsistenan faktual lintas bab. Tidak ada file bab/pengantar/glosarium yang diubah.

### 5. `05-platform-data-analitik.md`
- **Status: Bersih dari kesalahan teknis nyata.** Seluruh klaim teknis yang diperiksa (QoS 1/`PUBACK`, *Device Shadow*/*Device Twin*, InfluxDB SQL/InfluxQL/Flux, TimescaleDB *hypertable* & *continuous aggregates*, AWS IoT Greengrass, Azure IoT Edge, TinyML kuantisasi INT8, serta mekanisme OTA A/B ESP-IDF `ota_0`/`ota_1`/`otadata` & `esp_ota_mark_app_valid_cancel_rollback()`) akurat dan konsisten dengan Bab 06, 08, dan 09.

### 6. `00-README.md`
- **Status: Bersih dari kesalahan teknis nyata.** Seluruh rujukan sub-bab pada jalur membaca (`01 §7`, `06 §7`, `07 §2.2`, `07 §5–6`, `08 §4 & §12`), studi kasus Indonesia (JAKI, meter pintar LoRa Bali, K-Smart Farm), estimasi jumlah kata, frekuensi LoRaWAN AS923-2 (`920–923 MHz`), dan catatan edisi ISO/IEC 30141:2024 telah diverifikasi sesuai dengan isi dokumen.
- *(Catatan minor non-teknis: baris 27 pada daftar file pendukung belum mencantumkan `_review-wakil.md`.)*

### 7. `99-glosarium.md`

| File | Baris / Kutipan | Masalah | Usulan Perbaikan | Tingkat Penting |
|---|---|---|---|---|
| `99-glosarium.md` | **Baris 20**: *"ESP32 / ESP8266 \| Keluarga mikrokontroler Wi-Fi buatan Espressif; ESP32 punya Bluetooth dan varian RISC-V (C3, C6, H2, dll)."* | **Kesalahan teknis faktual.** **ESP32-H2 tidak memiliki radio Wi-Fi** (hanya Bluetooth 5 LE dan IEEE 802.15.4 untuk Zigbee/Thread/Matter). Selain itu, tidak semua varian ESP32 memiliki Bluetooth (mis. ESP32-S2 tidak memiliki Bluetooth). Mengelompokkan `H2` di bawah definisi "mikrokontroler Wi-Fi" menyesatkan pembaca. | Ubah menjadi: *"Keluarga SoC/mikrokontroler nirkabel buatan Espressif; mayoritas ber-Wi-Fi, banyak varian ESP32 menambah Bluetooth/BLE, serta tersedia varian RISC-V (C3/C6 ber-Wi-Fi+BLE, sedangkan H2 khusus BLE + IEEE 802.15.4 tanpa Wi-Fi)."* | **Tinggi** |
| `99-glosarium.md` | **Baris 10**: *"AS923 \| Rencana kanal LoRaWAN untuk kawasan Asia (termasuk Indonesia, sub-band 920–923 MHz)."* | **Kurang presisi untuk praktik Indonesia.** Indonesia memakai sub-rencana spesifik **AS923-2** (kanal bawaan 921,4 & 921,6 MHz), bukan AS923-1 (923,2 & 923,4 MHz) yang tidak kompatibel *out-of-the-box* saat *join*. Menulis generik "AS923" tanpa menyebut AS923-2 rawan memicu salah konfigurasi di praktik SMK dan kurang sinkron dengan Bab 03, 06, dan 00-README. | Perjelas menjadi: *"Rencana kanal LoRaWAN kawasan Asia; Indonesia menggunakan profil **AS923-2** pada pita 920–923 MHz."* | **Sedang** |
| `99-glosarium.md` | **Baris 16, 17, 41 & cakupan keseluruhan**: `Deep sleep` (Bab `02`), `Device management` (Bab `05`), `OTA` (Bab `05, 06`); belum ada satu pun rujukan ke Bab `08` atau `09`. | **Belum tersinkronisasi pasca-penambahan Bab 08 & 09.** Rujukan bab pada `Deep sleep` (juga di `08`), `Device management` (juga di `09`), dan `OTA` (juga di `08`) belum diperbarui, dan istilah inti Bab 08–09 (mis. FreeRTOS/RTOS, Watchdog, NVS, Provisioning, Store-and-forward, Sensor drift, Decommissioning, BOM, TCO, ROI) belum tercakup. | Perbarui kolom Bab pada istilah terkait (`08`, `09`) dan tambahkan istilah kunci utama Bab 08 dan 09 ke glosarium. | **Sedang** |
