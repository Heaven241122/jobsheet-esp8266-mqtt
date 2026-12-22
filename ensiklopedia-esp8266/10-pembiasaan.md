# 10. Pembiasaan: Membentuk Kebiasaan yang Benar

Pengetahuan ESP8266 bisa dibaca dalam sehari. Yang membuat seseorang terampil adalah kebiasaannya. Bab ini berisi kebiasaan harian dan rencana latihan 30 hari.

## Ritual sebelum, saat, dan sesudah praktik

**Sebelum memberi daya**

- [ ] USB dicabut saat merangkai
- [ ] 3V3 dan GND tidak korslet (cek dengan multimeter)
- [ ] Tidak ada sinyal 5 V yang masuk ke GPIO
- [ ] Setiap LED punya resistor
- [ ] Tidak ada beban di D3, D4, atau D8 yang mengganggu boot

**Saat memprogram**

- [ ] Ubah satu hal, lalu uji
- [ ] Baca pesan galat dari yang **paling atas**
- [ ] Nama pin memakai konstanta: `const uint8_t PIN_RELAY = D1;`
- [ ] Setiap penantian punya batas waktu

**Sesudah selesai**

- [ ] Foto rangkaian yang berhasil
- [ ] Simpan kode dengan Git, tanpa password
- [ ] Tulis tiga baris catatan: apa yang dibuat, apa yang salah, apa solusinya
- [ ] Beri label pada papan

## Kebiasaan lama dan penggantinya

| Kebiasaan yang perlu ditinggalkan | Ganti dengan |
|---|---|
| `delay()` di mana-mana | `millis()` |
| `while (WiFi.status() != WL_CONNECTED)` tanpa batas | Batas waktu, lalu coba lagi atau tidur |
| Menyalin kode tanpa membaca | Beri komentar dengan kata sendiri pada tiap blok |
| Mengganti banyak hal sekaligus saat rusak | Satu perubahan, satu uji |
| Password di dalam kode | `secrets.h` atau WiFiManager |
| "Pokoknya jalan" | Uji juga: WiFi mati, sensor dicabut, listrik putus |
| Menebak tegangan | Ukur dengan multimeter |

## Rencana 30 hari

Sediakan 30–60 menit per hari. Kode JS mengacu pada [jobsheet SMK](../jobsheet-esp8266-smk/README.md), dan kode K pada [folder kode](07-pemrograman.md#daftar-contoh-kode).

### Minggu 1: akrab dengan papan

| Hari | Latihan | Tanda berhasil |
|---:|---|---|
| 1 | Pasang core, unggah K01 | Info chip muncul |
| 2 | JS05, tombol dan LED | Tombol tidak terbaca ganda |
| 3 | K02, kedip tanpa delay | Dua tugas jalan bersamaan |
| 4 | JS06, potensiometer di A0 | Nilai stabil setelah dirata-rata |
| 5 | JS07 dan bagian PWM di [bab 05](05-kemampuan-periferal.md#pwm) | Bisa menjelaskan rentang 255 dan 1023 |
| 6 | K03, interrupt | Tahu isi ISR yang dilarang |
| 7 | Gambar pinout dari ingatan | Hafal lima pin aman |

### Minggu 2: sensor dan tampilan

| Hari | Latihan | Tanda berhasil |
|---:|---|---|
| 8 | K04, pemindai I2C dan WiFi | Alamat OLED ditemukan |
| 9 | JS03, OLED | Teks tampil |
| 10 | JS02 atau JS09, sensor suhu | Tahu cara menangani `nan` |
| 11 | JS08, ultrasonik | Pembagi tegangan benar |
| 12 | Gabungkan sensor + OLED | Tanpa `delay()` panjang |
| 13 | K12, simpan pengaturan | Nilai bertahan setelah cabut listrik |
| 14 | Rapikan dan dokumentasikan | Orang lain bisa meniru |

### Minggu 3: jaringan

| Hari | Latihan | Tanda berhasil |
|---:|---|---|
| 15 | JS01, web server | LED menyala dari HP |
| 16 | K05, API JSON | Bisa menjelaskan GET dan POST |
| 17 | JS10, jam NTP | Zona WIB benar |
| 18 | Pasang Mosquitto dan K06 | Pesan masuk ke broker |
| 19 | Matikan router saat alat jalan | Alat pulih sendiri |
| 20 | Node-RED | Dasbor menampilkan data |
| 21 | K07, OTA | Update tanpa kabel |

### Minggu 4: proyek sungguhan

| Hari | Latihan | Tanda berhasil |
|---:|---|---|
| 22 | K08, deep sleep | Hitungan bangun bertambah |
| 23 | K09 dan K10, ESP-NOW | Data dari ESP pertama tampil di ESP kedua |
| 24 | Pilih proyek dari [bab 13](13-ide-proyek.md) | Ada sketsa dan daftar komponen |
| 25–28 | Rakit, program, uji per bagian | Setiap bagian lolos uji sendiri |
| 29 | Uji 24 jam nonstop | Heap stabil, tanpa reset |
| 30 | Presentasi atau tulisan singkat | Bisa menjawab "kenapa dibuat begitu?" |

**Kalau terlewat sehari, lanjutkan saja.** Yang dilatih adalah rutinitasnya, bukan kesempurnaannya.

---
[Daftar isi](README.md) | Lanjut: [11. Pemecahan masalah](11-troubleshooting.md)
