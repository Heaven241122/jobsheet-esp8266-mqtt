# 01. Sejarah ESP8266

![Linimasa ESP8266](gambar/01-linimasa.svg)

## Sebelum ESP8266

Sebelum 2014, menambahkan WiFi ke proyek mikrokontroler itu mahal. Modul atau *shield* WiFi untuk Arduino bisa berharga beberapa kali lipat harga papan Arduino-nya. Akibatnya, kebanyakan proyek hobi berhenti di kabel USB.

## Agustus 2014: modul lima dolar yang misterius

![Modul ESP-01, modul ESP8266 pertama yang populer](gambar/foto-esp01-atas.jpg)

*Modul ESP-01 buatan Ai-Thinker.*

Espressif Systems, perusahaan semikonduktor di Shanghai, mulai memproduksi ESP8266 pada 30 Desember 2013. Chip ini baru meledak pada Agustus 2014, saat modul **ESP-01** buatan Ai-Thinker menyebar di komunitas maker. Pada 26 Agustus 2014, Hackaday menulis tentang modul WiFi seharga sekitar 5 dolar AS itu.

Awalnya ESP-01 dianggap sekadar "modem WiFi": Arduino mengirim perintah AT lewat serial, ESP-01 menyambungkannya ke jaringan. Dokumentasinya hampir seluruhnya berbahasa Mandarin. Komunitas menerjemahkannya bersama-sama, lalu menemukan hal penting: **di dalamnya ada CPU 32-bit yang bisa diprogram sendiri**. Arduino di sebelahnya ternyata tidak wajib.

## Oktober 2014: pintunya dibuka

- Espressif merilis **SDK**, sehingga program bisa ditulis langsung untuk chip ini.
- **NodeMCU** dimulai pada 13 Oktober 2014. Awalnya NodeMCU adalah nama *firmware* berbahasa Lua. Papan pengembangannya (devkit v0.9) menyusul sekitar dua bulan kemudian. Sekarang orang memakai nama "NodeMCU" untuk papannya, walau isinya diprogram dengan Arduino.

## 2015 dan seterusnya: era Arduino

Ivan Grokhotkov menulis dukungan ESP8266 untuk Arduino. Repositori `esp8266/Arduino` di GitHub tercatat dibuat pada 27 Maret 2015. Sejak itu, siapa pun yang bisa membuat LED berkedip di Arduino juga bisa membuat web server.

Ekosistemnya kemudian melebar:

| Proyek | Repositori dibuat | Peran |
|---|---|---|
| WLED | Desember 2016 | Lampu LED RGB yang dikendalikan lewat WiFi |
| Tasmota | Januari 2017 | Firmware pengganti untuk sakelar dan colokan pintar |
| ESPHome | April 2018 | Membuat perangkat rumah pintar dari berkas YAML |

Adik kandungnya, **ESP8285**, adalah ESP8266 dengan flash 1 MB di dalam chip.

## Penerus dan status sekarang

ESP32 hadir pada 2016 dengan Bluetooth dan periferal jauh lebih lengkap. Keluarganya terus bertambah (S2, S3, C2, C3, C6, dan lain-lain).

Per Desember 2026, posisi ESP8266 adalah sebagai berikut:

- Datasheet v7.1 (November 2025) memberi tanda **NRND**, singkatan dari *Not Recommended for New Designs*. Artinya chip **masih diproduksi**, tetapi tidak disarankan untuk rancangan produk baru.
- Espressif menjanjikan ketersediaan "At Least 15 Years" sejak 1 Januari 2014, jadi hitungannya sampai sekitar awal **2029**.
- Penggantinya yang disarankan adalah **ESP32-C2 (ESP8684)**.
- Rilis stabil terakhir Arduino core adalah **3.1.2** (20 Maret 2023). Repositorinya masih menerima perubahan pada November 2026.

> **Kesimpulan:** untuk belajar, proyek rumah, dan papan yang sudah ada, ESP8266 masih sangat layak. Untuk produk baru yang akan dijual bertahun-tahun, pilih keluarga ESP32.

## Kenapa ESP8266 penting?

Chip ini mengubah kebiasaan. Dulu pertanyaannya "perlukah alat ini disambungkan ke internet?" karena biayanya terasa. Sesudah ESP8266, biaya WiFi hampir tidak lagi jadi alasan. Banyak colokan pintar, lampu pintar, dan stasiun cuaca murah lahir dari sini.

---
[Daftar isi](README.md) | Lanjut: [02. Anatomi dan spesifikasi](02-anatomi-spesifikasi.md)
