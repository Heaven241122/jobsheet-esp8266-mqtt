# Kumpulan Jobsheet ESP8266 untuk SMK

Kumpulan jobsheet ini membantu guru membimbing praktikum ESP8266 secara bertahap dan memberi siswa latihan yang langsung dapat dicoba. Setiap jobsheet memuat tujuan, teori singkat, rangkaian, langkah kerja, kode program, pengamatan, pertanyaan, dan troubleshooting dengan bahasa yang mudah dipahami siswa SMK.

## Daftar Jobsheet

| No | Judul | File | Komponen utama | Tingkat kesulitan |
|---:|---|---|---|---|
| JS01 | Web Server Kontrol 2 LED | [JS01-web-server-led.md](JS01-web-server-led.md) | NodeMCU, 2 LED, 2 resistor 220 Ω | Dasar |
| JS02 | Web Server Suhu & Kelembapan DHT11 | [JS02-web-server-dht11.md](JS02-web-server-dht11.md) | NodeMCU, modul DHT11 (3 pin), atau DHT11 4 pin + resistor 10 kΩ | Menengah |
| JS03 | Menampilkan Teks di OLED 0,96 Inci SSD1306 | [JS03-oled-ssd1306.md](JS03-oled-ssd1306.md) | NodeMCU, OLED 0,96 inci 128 × 64 I2C SSD1306 | Dasar–menengah |
| JS04 | Sensor Gerak Radar RCWL-0516 | [JS04-sensor-gerak-rcwl0516.md](JS04-sensor-gerak-rcwl0516.md) | NodeMCU, modul RCWL-0516, LED, resistor 220 Ω | Menengah |
| JS05 | Input Digital: Tombol dan LED | [JS05-tombol-led.md](JS05-tombol-led.md) | NodeMCU, push button, LED, resistor 220 Ω | Dasar |
| JS06 | Input Analog: Potensiometer pada A0 | [JS06-potensiometer-adc.md](JS06-potensiometer-adc.md) | NodeMCU, potensiometer 10 kΩ, LED, resistor 220 Ω | Dasar |
| JS07 | PWM: Atur Kecerahan LED lewat Slider Web | [JS07-pwm-slider-web.md](JS07-pwm-slider-web.md) | NodeMCU, LED, resistor 220 Ω | Menengah |
| JS08 | Sensor Jarak Ultrasonik HC-SR04 | [JS08-ultrasonik-hcsr04.md](JS08-ultrasonik-hcsr04.md) | NodeMCU, HC-SR04, resistor 1 kΩ dan 2 kΩ | Menengah |
| JS09 | Web Server Suhu DS18B20 | [JS09-web-server-ds18b20.md](JS09-web-server-ds18b20.md) | NodeMCU, DS18B20, resistor 4,7 kΩ | Menengah |
| JS10 | Jam Digital NTP di OLED | [JS10-jam-ntp-oled.md](JS10-jam-ntp-oled.md) | NodeMCU, OLED 0,96 inci SSD1306 | Menengah |
| JS11 | Kontrol LED lewat Bot Telegram | [JS11-bot-telegram-led.md](JS11-bot-telegram-led.md) | NodeMCU, LED, resistor 220 Ω, HP dengan Telegram | Lanjut |
| JS12 | Hemat Daya dengan Deep Sleep | [JS12-deep-sleep.md](JS12-deep-sleep.md) | NodeMCU, LED, resistor 220 Ω, kabel D0–RST | Lanjut |

## Alat yang Dipakai Bersama

Siapkan alat berikut sebelum memulai praktikum:

- NodeMCU ESP8266.
- Kabel micro-USB yang mendukung transfer data.
- Breadboard.
- Kabel jumper.
- Komputer dengan Arduino IDE.
- Jaringan WiFi 2,4 GHz dan HP/laptop dengan browser (khusus JS01, JS02, JS07, JS09, JS10, dan JS11).

Komponen khusus setiap proyek dapat dilihat pada tabel daftar jobsheet dan bagian alat di masing-masing jobsheet.

## Urutan Belajar yang Disarankan

Urutan berikut dari yang paling dasar ke yang paling lanjut:

1. **JS05 — Tombol dan LED:** input digital, pull-up internal, dan debounce.
2. **JS06 — Potensiometer pada A0:** input analog dan ADC.
3. **JS01 — Web Server Kontrol 2 LED:** WiFi dan web server sederhana.
4. **JS07 — PWM Slider Web:** mengatur kecerahan LED dari browser.
5. **JS04 — Sensor Gerak Radar RCWL-0516:** sensor gerak dan indikator LED.
6. **JS08 — Ultrasonik HC-SR04:** mengukur jarak dan memakai pembagi tegangan.
7. **JS02 — Web Server DHT11:** sensor suhu dan kelembapan di halaman web.
8. **JS09 — Web Server DS18B20:** sensor suhu 1-Wire, nilai minimum dan maksimum.
9. **JS03 — OLED SSD1306:** komunikasi I2C dan layar.
10. **JS10 — Jam NTP di OLED:** mengambil waktu dari internet.
11. **JS11 — Bot Telegram:** mengendalikan LED dari mana saja lewat internet.
12. **JS12 — Deep Sleep:** menghemat daya dan memakai RTC memory.

Guru dapat menyesuaikan waktu dan pendampingan berdasarkan pengalaman siswa. Kerjakan langkah secara berurutan, periksa rangkaian sebelum menghubungkan USB, lalu isi tabel pengamatan dan kesimpulan setelah pengujian.

## Catatan Sumber

Ide proyek dalam kumpulan jobsheet ini terinspirasi dari Random Nerd Tutorials. Seluruh teks, kode, dan gambar dibuat sendiri untuk kebutuhan pembelajaran. Tautan sumber inspirasi dicantumkan di bagian akhir setiap jobsheet.
