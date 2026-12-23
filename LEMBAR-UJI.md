# Lembar Uji di Papan Asli

Diurutkan dari yang paling gampang, dan dikelompokkan supaya rangkaiannya sesedikit mungkin dibongkar. Isi kolom **Hasil** dengan `OK` atau `GAGAL`, lalu tulis gejalanya di bagian catatan.

**Aturan tiap uji:** cabut USB sebelum mengubah kabel, cocokkan dengan tabel koneksi di jobsheet, Serial Monitor **115200**.

Papan yang dipakai: ..............................  Versi core ESP8266: ................  Tanggal: ................

## Tahap 1: LED di D1 (rangkaian hampir sama)

LED: `D1 → 220 Ω → anoda → katoda → GND`.

| No | Uji | Tambahan | Lulus kalau | Hasil |
|---|---|---|---|---|
| 1 | [JS05 Tombol](jobsheet-esp8266-smk/JS05-tombol-led.md) | Tombol D5 dan GND, kaki diagonal | Program A: dilepas = HIGH, ditekan = LOW. Program B: 5 kali tekan dihitung tepat 5, ditahan 2 detik tetap dihitung 1 | |
| 2 | [JS07 PWM](jobsheet-esp8266-smk/JS07-pwm-slider-web.md) | Lepas tombol; WiFi 2,4 GHz | Slider 0 = mati, 255 = paling terang, nilai di Serial ikut slider | |
| 3 | [JS01 Web 2 LED](jobsheet-esp8266-smk/JS01-web-server-led.md) | LED kedua di D2 + 220 Ω | Tiap tombol web hanya mengubah LED yang dimaksud, status di halaman cocok | |
| 4 | [JS06 Potensiometer](jobsheet-esp8266-smk/JS06-potensiometer-adc.md) | Kaki luar ke **3V3** dan GND, tengah ke A0. Jangan ke VIN/5 V | Nilai naik mulus dari ujung ke ujung, LED menyala di atas 50 % | |

## Tahap 2: sensor suhu di D5

| No | Uji | Rangkaian | Lulus kalau | Hasil |
|---|---|---|---|---|
| 5 | [JS02 DHT11](jobsheet-esp8266-smk/JS02-web-server-dht11.md) | VCC 3V3, DATA D5 | Angka di web sama dengan Serial, kelembapan naik saat dihembus | |
| 6 | [JS09 DS18B20](jobsheet-esp8266-smk/JS09-web-server-ds18b20.md) | VDD 3V3, DQ D5, 4,7 kΩ dari DQ ke 3V3 | Suhu naik saat dipegang, minimum/maksimum ikut tercatat | |

## Tahap 3: OLED (D1 = SCL, D2 = SDA)

Ikuti label di PCB: ada modul yang urutan VCC dan GND-nya terbalik.

| No | Uji | Lulus kalau | Hasil |
|---|---|---|---|
| 7 | [JS03 Teks OLED](jobsheet-esp8266-smk/JS03-oled-ssd1306.md) | Judul, nama, dan kotak tampil; penghitung naik tiap detik | |
| 8 | [JS10 Jam NTP](jobsheet-esp8266-smk/JS10-jam-ntp-oled.md) | Jam cocok dengan HP dan tetap jalan saat internet diputus | |

## Tahap 4: sensor 5 V (cek ulang kabel sebelum dicolok)

| No | Uji | Yang wajib benar | Lulus kalau | Hasil |
|---|---|---|---|---|
| 9 | [JS04 RCWL-0516](jobsheet-esp8266-smk/JS04-sensor-gerak-rcwl0516.md) | VIN ke VIN; pin 3V3 modul **dibiarkan kosong**; OUT ke D6; LED di D7 | LED menyala saat ada gerakan dan mati setelah gerakan berhenti | |
| 10 | [JS08 HC-SR04](jobsheet-esp8266-smk/JS08-ultrasonik-hcsr04.md) | ECHO lewat 1 kΩ ke D6, lalu D6 lewat 2 kΩ ke GND. **ECHO jangan langsung ke D6** | Jarak 10, 20, 30, 50, dan 100 cm mendekati penggaris. Selisih: ............ | |

## Tahap 5: yang butuh perlakuan khusus

| No | Uji | Yang wajib benar | Lulus kalau | Hasil |
|---|---|---|---|---|
| 11 | [JS12 Deep sleep](jobsheet-esp8266-smk/JS12-deep-sleep.md) | Jumper D0-RST **dilepas** saat upload, dipasang lagi setelahnya | Bangun sendiri berulang kali dan nomor bangun terus bertambah | |
| 12 | [JS11 Bot Telegram](jobsheet-esp8266-smk/JS11-bot-telegram-led.md) | Token dan Chat ID jangan ikut di-commit | Akun lu bisa menyalakan LED, akun lain ditolak | |

## Tahap 6: jembatan PLC CP1E

> **Berhenti kalau satu syarat saja belum terpenuhi.** Bagian 220 V hanya dikerjakan orang yang berwenang, dalam keadaan mati dan sudah dipastikan tidak bertegangan.

Ikuti [jobsheet lengkapnya](iot-cp1e-e20-esp32/JS-IOT-CP1E-jembatan-io.md). Ini cuma urutan pengecekannya.

**A. Verify dulu, belum dicolok ke PLC**
- [ ] Firmware lolos **Verify** untuk board *ESP32 Dev Module*
- [ ] Flow Node-RED bisa diimpor dan di-*Deploy* tanpa node yang hilang
- [ ] ESP32 berdiri sendiri: indikator dashboard online

**B. Sebelum memberi catu ke panel**
- [ ] Program dan *PLC Settings* lama sudah dicadangkan
- [ ] GND ESP32 **tidak** tersambung ke 0 V PSU 24 V (cek dengan multimeter)
- [ ] COM3 hanya dipakai jembatan, tidak ada beban 220 VAC
- [ ] Polaritas COM input sudah diperiksa; varian yang dipakai: ............
- [ ] Rangkaian diperiksa orang kedua

**C. Setelah menyala, urutannya jangan dibalik**
- [ ] STOP lokal memutus `100.00` **tanpa** IoT. Kalau gagal, jangan lanjut
- [ ] Perintah A: `0.04` dan `100.03` ikut berubah
- [ ] Perintah B: lampu `100.00` dan status `100.04` ikut berubah
- [ ] STOP ditekan saat perintah IoT masih ON: lampu mati dan tidak bisa dinyalakan dari dashboard
- [ ] Uji latensi 8 ms, lalu 1 ms, lalu 0 ms. Tunggu LED **BKUP padam** sebelum mematikan PLC, dan uji STOP lagi di tiap setelan

## Catatan kegagalan

| No uji | Gejala | Pesan di Serial Monitor / Arduino IDE |
|---|---|---|
| | | |
| | | |
| | | |
