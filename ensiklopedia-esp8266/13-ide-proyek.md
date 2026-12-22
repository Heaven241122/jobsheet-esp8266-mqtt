# 13. Ide Proyek IoT

Ada 40 ide, dari yang selesai sehari sampai yang layak jadi tugas akhir. Tanda ★ menunjukkan kesulitan. Kolom "Dasar" menunjuk jobsheet atau contoh kode yang bisa dijadikan titik awal.

> ⚡ berarti proyek dapat bersentuhan dengan **220 VAC atau lebih**. Kerjakan hanya bersama guru atau teknisi yang kompeten, dan baca [aturan 220 VAC di bab 04](04-pin-kelistrikan.md#menggerakkan-beban). Untuk belajar, ganti bebannya dengan lampu atau pompa DC 5–12 V.

## Rumah

| # | Proyek | Komponen utama | Dasar | Sulit |
|---:|---|---|---|:---:|
| 1 | ⚡ Lampu kamar dari HP | Relay | JS01, K05 | ★ |
| 2 | Jam NTP dengan cuaca | OLED | JS10, K11 | ★★ |
| 3 | Bel pintu yang mengirim Telegram | Tombol | JS11 | ★★ |
| 4 | Pemantau suhu kulkas/freezer | DS18B20 | JS09, K06 | ★★ |
| 5 | Pengingat pintu lupa ditutup | Reed switch | K08 | ★★ |
| 6 | Lampu suasana RGB | WS2812 | WLED | ★ |
| 7 | ⚡ Pengisi tandon otomatis | Ultrasonik, relay | JS08, bab 07 | ★★★ |
| 8 | Remote AC lewat WiFi | LED IR + transistor | K05 | ★★★ |
| 9 | ⚡ Pemantau listrik rumah | PZEM-004T | K06 | ★★★ |
| 10 | Pencatat pemakaian air | Sensor aliran YF-S201 | K03 | ★★ |

## Sekolah

| # | Proyek | Komponen utama | Dasar | Sulit |
|---:|---|---|---|:---:|
| 11 | ⚡ Bel sekolah otomatis berbasis NTP | Relay, buzzer | JS10 | ★★ |
| 12 | Absensi RFID ke Google Sheets | RC522 | K11 | ★★★ |
| 13 | Papan pengumuman berjalan | MAX7219 | K05 | ★★ |
| 14 | Pemantau kualitas udara kelas | MH-Z19 (CO₂) | K06 | ★★★ |
| 15 | Kuis cepat tepat tanpa kabel | Tombol, beberapa ESP | K09, K10 | ★★★ |
| 16 | Penghitung pengunjung perpustakaan | Dua sensor inframerah | K03 | ★★ |
| 17 | Peminjaman alat lab dengan RFID | RC522, OLED | K12 | ★★★ |
| 18 | Peta kekuatan WiFi sekolah | ESP + baterai | K04 | ★★ |

## Pertanian dan lingkungan

| # | Proyek | Komponen utama | Dasar | Sulit |
|---:|---|---|---|:---:|
| 19 | Penyiram tanaman otomatis | Sensor tanah kapasitif, pompa | JS06 | ★★ |
| 20 | Stasiun cuaca mini | BME280, panel surya | K08 | ★★★ |
| 21 | ⚡ Pemantau kandang ayam | DHT22, relay kipas | JS02 | ★★ |
| 22 | Pemberi pakan ikan terjadwal | Servo | JS10 | ★★ |
| 23 | Pemantau hidroponik | pH, TDS, DS18B20, ADS1115 | K06 | ★★★★ |
| 24 | Peringatan dini banjir selokan | Ultrasonik kedap air | K08, JS11 | ★★★ |
| 25 | Pemantau debu PM2.5 | SDS011 | K06 | ★★★ |
| 26 | ⚡ Inkubator telur | DS18B20, SSR, termostat pengaman | K12 | ★★★★ |

## Industri dan mekatronika

| # | Proyek | Komponen utama | Dasar | Sulit |
|---:|---|---|---|:---:|
| 27 | Lampu andon nirkabel | Lampu 24 V, MOSFET | K06 | ★★★ |
| 28 | Penghitung produksi | Sensor proximity + optocoupler | K03 | ★★★ |
| 29 | ⚡ Pemantau suhu panel listrik | DS18B20 | JS09 | ★★ |
| 30 | ⚡ Pencatat jam kerja mesin | Optocoupler dari kontaktor | K12 | ★★★ |
| 31 | Pembaca status PLC CP1E-E20SDR-A | Output relay PLC → optocoupler → ESP | [Proyek CP1E](../iot-cp1e-e20-esp32/README.md) | ★★★★ |
| 32 | Pemantau getaran motor | ADXL345 atau MPU6050 | K06 | ★★★★ |
| 33 | Jembatan Modbus RTU ke MQTT | MAX3485 (3,3 V) | K06 | ★★★★ |
| 34 | OEE sederhana satu mesin | Gabungan 28 dan 30 | Node-RED | ★★★★ |

> Untuk nomor 31: CP1E-E20SDR-A hanya punya port USB pemrograman, jadi datanya diambil lewat **jembatan I/O**, bukan lewat serial atau Ethernet. Proyek yang sudah ada memakai ESP32. ESP8266 bisa untuk versi kecil dengan sekitar 3–4 sinyal, karena jumlah pin amannya terbatas.

Catatan khusus proyek berisiko:

- **7, tandon:** pompa AC memakai kontaktor, ELCB, dan kotak kedap air. Beri batas waktu pompa di program.
- **9, PZEM-004T:** sisi pengukurannya terhubung langsung ke jala-jala. Jangan disentuh saat bertegangan. Sinyal serialnya 5 V, jadi perlu penyesuai level.
- **10, YF-S201 dan sensor 5 V lain:** cek tegangan sinyalnya dan pakai pembagi tegangan.
- **26, inkubator:** SSR yang rusak sering macet dalam keadaan menyala. Termostat mekanis atau *thermal fuse* wajib dipasang **seri** dengan pemanas.
- **29, panel listrik:** pemasangan sensor hanya oleh petugas berwenang saat panel padam.
- **30, jam kerja mesin:** ambil sinyal dari **kontak bantu kering** kontaktor dengan catu 24 VDC, bukan dari koil yang bisa bertegangan 220 VAC.

## Kreatif dan iseng

| # | Proyek | Komponen utama | Dasar | Sulit |
|---:|---|---|---|:---:|
| 35 | Lampu persahabatan antarkota | WS2812, MQTT cloud | K06 | ★★★ |
| 36 | Mobil RC lewat browser | DRV8833 | JS07 | ★★★ |
| 37 | Penampil jumlah pengikut media sosial | MAX7219 | K11 | ★★★ |
| 38 | Radio internet mini (aliran HTTP, RAM sangat mepet) | MAX98357A (I2S) | bab 05 | ★★★★ |
| 39 | Tombol makro untuk PC | Tombol, HTTP/MQTT | K05 | ★★ |
| 40 | Jaringan sensor rumah tanpa router | 5 ESP, ESP-NOW | K09, K10 | ★★★★ |

## Rekomendasi tiga proyek pertama

1. **Pemantau suhu kulkas (4)**: bermanfaat, tanpa tegangan tinggi, dan melatih alarm.
2. **Penyiram tanaman (19)**: lengkap dari sensor, keputusan, sampai aktuator.
3. **Penghitung produksi (28)**: paling dekat dengan dunia industri. Isolasi 24 V-nya mengikuti [bab 04](04-pin-kelistrikan.md#sinyal-5-v-dan-24-v).

## Dari ide menjadi proyek

1. **Tulis satu kalimat masalah**: "Pompa sering lupa dimatikan sehingga air meluap."
2. **Tentukan ukuran berhasil**: "Pompa mati paling lambat 5 detik setelah penuh."
3. **Gambar blok**: sensor → ESP → aktuator → dasbor.
4. **Pilih pin** memakai tabel bab 04.
5. **Buat versi terkecil** yang berjalan tanpa internet.
6. **Tambahkan jaringan**, lalu dasbor.
7. **Uji kegagalan**: sensor lepas, WiFi mati, listrik padam.
8. **Masukkan ke kotak**, beri label, dan tulis dokumentasinya.

## Daftar uji sebelum dipasang permanen

- [ ] Menyala normal setelah listrik padam
- [ ] Pulih sendiri setelah router dimatikan 10 menit
- [ ] Keadaan aman saat sensor dicabut
- [ ] Jalan 24 jam tanpa reset dan heap stabil
- [ ] Password bawaan sudah diganti
- [ ] Bagian 220 VAC tertutup, bersekering, dan diperiksa orang yang kompeten

---
[Daftar isi](README.md) | Lanjut: [14. Glosarium, sumber, dan kredit](14-glosarium-sumber.md)
