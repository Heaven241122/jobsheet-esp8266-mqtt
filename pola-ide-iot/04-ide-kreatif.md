# 04. 30 Ide IoT Kreatif

Kebanyakan belum ada di [40 ide ensiklopedia](../ensiklopedia-esp8266/13-ide-proyek.md). Beberapa sengaja jadi pengembangannya: 1, 2, 20, 22, dan 24. Ini ide rancangan, belum ada yang dibuat atau diuji.

**Cara baca:** kode P merujuk ke [12 pola](01-pola.md). *Lokal* = Mosquitto di bengkel, *cloud* = broker cloud gratis dengan TLS. ★ = tingkat sulit (maksimal 3).

## Enam terbaik

| Ide | Kenapa dipilih |
|---|---|
| **1. Tandon yang bertanya** | Masalahnya dialami semua orang, dan melatih P12 dengan aman |
| **8. Detektif listrik bengkel** | Hasilnya bisa dihitung dalam rupiah |
| **13. Kentongan digital** | Budaya lokal bertemu teknologi, tetap jalan tanpa internet |
| **19. Papan stok warung** | Ada calon pembeli nyata di sekitar sekolah |
| **22. Buku harian mesin PLC** | Memakai CP1E yang sudah ada di bengkel |
| **27. Gamelan jarak jauh** | Paling berkesan untuk pameran |

## Rumah dan warga

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 1 | **Tandon yang bertanya.** Bot bertanya "isi sekarang?" saat air tinggal 30% | Orang tetap memutuskan, pompa punya batas waktu | ESP32, ultrasonik, pompa DC | P1 P2 P4 P12 | Cloud | ★★ |
| 2 | **Pencari bocor air malam.** Air yang mengalir jam 2-4 pagi hampir pasti bocor | Satu aturan sederhana, hasilnya terasa | ESP8266, sensor aliran | P5 P10 | Lokal | ★★ |
| 3 | **Jemuran yang peka.** Memberi kabar saat kelembapan naik cepat, sebelum hujan turun | Membaca *perubahan*, bukan angkanya | ESP32, BME280 | P5 P9 | Cloud | ★ |
| 4 | **Peta genangan gang.** Tiap RT satu alat, warga melihat jalan mana yang tergenang | Data kecil jadi berguna kalau digabung | ESP32 + LoRa, sensor jarak | P1 P7 P9 | LoRa ke gateway | ★★★ |
| 5 | **Kotak obat yang menunggu.** Keluarga dikabari kalau sampai jam 9 kotaknya belum dibuka | Yang dideteksi justru hal yang *tidak* terjadi | ESP32, reed switch | P5 P12 | Cloud | ★★ |
| 6 | **Kompos yang memberi tahu waktunya dibalik.** Suhu tumpukan naik lalu turun | Kurva suhu yang bercerita | ESP8266, DS18B20 | P5 P9 | Lokal | ★★ |

## Sekolah dan bengkel SMK

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 7 | **Lampu lalu lintas suara kelas.** Hijau, kuning, merah sesuai kebisingan | Hanya mengukur keras-pelan, tidak merekam | ESP32, mikrofon I2S, LED | P8 | Tanpa broker | ★★ |
| 8 | **Detektif listrik bengkel.** Memotret pemakaian per jam, mencari beban yang lupa dimatikan | Bisa diubah jadi rupiah per bulan | Meter berkeluaran pulsa atau Modbus, ESP32 | P1 P5 P10 | Lokal | ★★★ |
| 9 | **Meja solder yang mengingatkan.** Berbunyi kalau solder menyala tapi lama tidak disentuh | Dua sinyal digabung: ada arus, tidak ada gerakan | ESP8266, sensor arus jepit, sensor getar, buzzer | P5 | Lokal | ★★ |
| 10 | **Ujian rangkaian otomatis.** Rangkaian siswa ditancapkan, alat memeriksa urutan logikanya | Guru tidak mengecek satu per satu | ESP32, soket uji, OLED | P2 | Lokal | ★★★ |
| 11 | **Papan "alat sedang di mana".** Lampu di papan alat padam saat alat diambil | Terlihat dari jauh, tanpa buka aplikasi | Saklar mikro, LED, ESP8266 | P1 P3 | Lokal | ★★ |
| 12 | **Simulator pabrik mini.** Perangkat palsu mengirim data rusak, siswa mencari biangnya | Belajar mencari gangguan tanpa merusak alat | Node-RED saja | P4 P10 | Lokal | ★ |

## Tani, ternak, dan ikan

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 13 | **Kentongan digital.** Satu pukulan diteruskan ke pos lain, polanya punya arti | Tradisi tetap hidup, jalan tanpa router | Piezo, ESP32, LoRa | P11 P2 | LoRa langsung | ★★ |
| 14 | **Kolam yang sesak napas.** Memantau suhu dan oksigen menjelang subuh, saat oksigen paling rendah | Waktu ukurnya dipilih dari ilmu perikanan | Sensor DO, ESP32 | P1 P5 P6 | Seluler, cloud | ★★★ |
| 15 | **Pengering gabah yang menghitung.** Memperkirakan jam selesai dari kecepatan turunnya kelembapan | Memberi *perkiraan*, bukan cuma angka | ESP8266, SHT31 | P10 | Lokal | ★★ |
| 16 | **Telinga kandang.** Suara ayam yang mendadak ramai atau sepi memicu kabar | Deteksi pola tanpa kamera | ESP32-S3, mikrofon | P8 P5 | Cloud | ★★★ |
| 17 | **Jebakan hama yang melapor.** Hanya mengirim saat terisi | Baterai awet karena jarang bicara | Reed switch, ESP + LoRa | P9 P5 | LoRa, plus kabar rutin sekali sehari | ★★ |
| 18 | **Irigasi giliran adil.** Tiap petak mencatat jatah air, semua orang melihat angkanya | Mengurangi cekcok, bukan cuma menghemat air | Sensor aliran, ESP32 | P1 P6 P12 | Lokal + bridge | ★★★ |

## UMKM

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 19 | **Papan stok warung.** Timbangan di bawah galon, gas, dan beras memberi tahu yang hampir habis | Tidak perlu mencatat apa pun | Load cell + HX711, ESP32 | P1 P5 | Cloud | ★★ |
| 20 | **Bukti rantai dingin es dan frozen food.** Catatan suhu bisa ditunjukkan ke pembeli lewat QR | Data jadi alat jualan | DS18B20, ESP32 | P6 P1 | Cloud | ★★ |
| 21 | **Oven kue yang konsisten.** Merekam kurva suhu saat hasil terbaik, lalu membandingkan | Resep berupa grafik | Termokopel + MAX31855, ESP32 | P10 P5 | Lokal | ★★ |

## Industri kecil dan PLC

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 22 | **Buku harian mesin PLC.** Mencatat kapan jalan, berhenti, dan berapa lama siklusnya | Logika PLC tidak disentuh | CP1E, [jembatan I/O](../iot-cp1e-e20-esp32/README.md), ESP32 | P7 P6 P1 | Lokal | ★★★ |
| 23 | **Mesin yang mengeluh.** Siklus yang melambat 10% memicu "tolong periksa saya" | Perawatan sebelum rusak | Lanjutan no. 22 | P7 P10 P5 | Lokal | ★★★ |
| 24 | **Kompresor pembocor uang.** Menghitung seberapa sering menyala saat tidak ada yang memakai angin | Bocor angin jadi angka rupiah | Kontak bantu kering 24 VDC, optocoupler, ESP32 | P1 P10 | Lokal | ★★ |
| 25 | **Serah terima sif digital.** Operator menekan tombol kode masalah, sif berikutnya melihat daftarnya | Pengetahuan operator tidak hilang | ESP32, tombol, Node-RED | P12 P1 | Lokal | ★★ |

## Seni dan budaya

| No | Ide | Menariknya | Alat inti | Pola | Broker / jaringan | Sulit |
|---:|---|---|---|---|---|:---:|
| 26 | **Wayang bayangan otomatis.** Lampu dan latar mengikuti dalang lewat tombol kaki | Teknologi membantu, dalang tetap pusatnya | ESP8266, LED | P11 P2 | ESP-NOW | ★★ |
| 27 | **Gamelan jarak jauh.** Nada dipukul di kelas A, solenoid memukul di kelas B | Jeda jaringan bisa dilihat dan didengar | Piezo, solenoid 12 V, ESP32 | P2 P11 | ESP-NOW | ★★★ |
| 28 | **Batik cuaca.** Motif di layar berubah menurut suhu, angin, dan hujan hari itu | Data jadi karya, tiap hari berbeda | Node-RED, layar, BME280 | P1 P10 | Lokal | ★★ |
| 29 | **Lampion pawai kompak.** Puluhan lampion berganti warna serempak sambil berjalan | Tidak butuh internet sama sekali | ESP8266, WS2812, powerbank | P11 | ESP-NOW | ★★ |
| 30 | **Kapsul waktu suara kampung.** Mencatat tingkat ramai-sepi kampung selama setahun jadi satu gambar | Hanya angka keras-pelan, tanpa rekaman | ESP32, mikrofon I2S | P8 P6 | Lokal | ★★ |

## Versi satu hari dan versi serius

| No | Versi satu hari | Versi serius |
|---:|---|---|
| 1 | Ember, sensor jarak, dan bot yang bertanya; pompanya diganti LED | Pompa asli dengan pelampung mekanis, batas waktu, dan pengaman listrik oleh teknisi |
| 8 | Catat angka meteran tiap jam secara manual, buat grafiknya | Meter terpasang resmi, laporan mingguan otomatis |
| 13 | Dua ESP di dua ruang kelas memakai ESP-NOW | LoRa antarpos, baterai surya, daftar kode pukulan bersama warga |
| 19 | Satu timbangan untuk satu galon, kabar lewat Telegram | Empat timbangan, kalibrasi berkala, dipinjamkan ke satu warung selama sebulan |
| 22 | Satu output PLC dibaca ESP32, dicatat ke CSV | Penyimpanan saat putus, dashboard OEE, laporan per sif |
| 27 | Satu piezo dan satu solenoid di satu meja | Satu laras lengkap, dua ruangan, jeda diukur dan ditampilkan |

## Batas aman

- Bagian 220 VAC hanya dikerjakan orang yang kompeten. Untuk belajar, ganti bebannya dengan DC tegangan rendah.
- Tombol dan pengaman fisik selalu menang atas perintah IoT.
- Nomor 5 dan 9 hanya pengingat, bukan alat medis atau pengaman kebakaran.
- Alat yang tidur (P9) tidak bisa memakai LWT untuk tanda hidup. Kirim kabar rutin, dan curigai yang terlambat.
- Ide bermikrofon hanya menyimpan angka tingkat suara, bukan rekaman, dan orang di sekitarnya diberi tahu.
- Nomor 4 dan 13 adalah pelengkap, **bukan** sistem peringatan bencana resmi.
- LoRa di Indonesia memakai 920-923 MHz; aturannya ada di [riset bab 06](../riset-iot-lengkap/06-keamanan-standar-regulasi.md).
