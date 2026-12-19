# Kumpulan Jobsheet ESP8266 untuk SMK

Kumpulan jobsheet ini membantu guru membimbing praktikum ESP8266 secara bertahap dan memberi siswa latihan yang langsung dapat dicoba. Setiap jobsheet memuat tujuan, teori singkat, rangkaian, langkah kerja, kode program, pengamatan, pertanyaan, dan troubleshooting dengan bahasa yang mudah dipahami siswa SMK.

## Daftar Jobsheet

| No | Judul | File | Komponen utama | Tingkat kesulitan |
|---:|---|---|---|---|
| JS01 | Web Server Kontrol 2 LED | [JS01-web-server-led.md](JS01-web-server-led.md) | NodeMCU, 2 LED, 2 resistor 220 Ω | Dasar |
| JS02 | Web Server Suhu & Kelembapan DHT11 | [JS02-web-server-dht11.md](JS02-web-server-dht11.md) | NodeMCU, modul DHT11 (3 pin), atau DHT11 4 pin + resistor 10 kΩ | Menengah |
| JS03 | Menampilkan Teks di OLED 0,96 Inci SSD1306 | [JS03-oled-ssd1306.md](JS03-oled-ssd1306.md) | NodeMCU, OLED 0,96 inci 128 × 64 I2C SSD1306 | Dasar–menengah |
| JS04 | Sensor Gerak Radar RCWL-0516 | [JS04-sensor-gerak-rcwl0516.md](JS04-sensor-gerak-rcwl0516.md) | NodeMCU, modul RCWL-0516, LED, resistor 220 Ω | Menengah |

## Alat yang Dipakai Bersama

Siapkan alat berikut sebelum memulai praktikum:

- NodeMCU ESP8266.
- Kabel micro-USB yang mendukung transfer data.
- Breadboard.
- Kabel jumper.
- Komputer dengan Arduino IDE.
- Jaringan WiFi 2,4 GHz dan HP/laptop dengan browser (khusus JS01 dan JS02).

Komponen khusus setiap proyek dapat dilihat pada tabel daftar jobsheet dan bagian alat di masing-masing jobsheet.

## Urutan Belajar yang Disarankan

1. **JS01 — Web Server Kontrol 2 LED:** mulai dari pengenalan pin, LED, WiFi, dan web server sederhana.
2. **JS02 — Web Server Suhu & Kelembapan DHT11:** lanjutkan dengan pembacaan sensor dan penampilan data di halaman web.
3. **JS03 — Menampilkan Teks di OLED SSD1306:** pelajari komunikasi I2C dan cara menampilkan informasi pada layar.
4. **JS04 — Sensor Gerak Radar RCWL-0516:** akhiri dengan pembacaan sensor gerak dan pengendalian indikator LED.

Guru dapat menyesuaikan waktu dan pendampingan berdasarkan pengalaman siswa. Kerjakan langkah secara berurutan, periksa rangkaian sebelum menghubungkan USB, lalu isi tabel pengamatan dan kesimpulan setelah pengujian.

## Catatan Sumber

Ide proyek dalam kumpulan jobsheet ini terinspirasi dari Random Nerd Tutorials. Seluruh teks, kode, dan gambar dibuat sendiri untuk kebutuhan pembelajaran. Tautan sumber inspirasi dicantumkan di bagian akhir setiap jobsheet.
