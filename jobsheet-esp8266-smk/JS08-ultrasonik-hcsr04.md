# JS08 — Sensor Jarak Ultrasonik HC-SR04

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai sensor ultrasonik HC-SR04 dengan NodeMCU secara aman.
2. Membuat pembagi tegangan untuk melindungi pin GPIO ESP8266.
3. Menjelaskan prinsip pengukuran jarak menggunakan pantulan gelombang suara.
4. Membaca waktu pantulan dan menghitung jarak dalam satuan sentimeter.
5. Membandingkan hasil pengukuran sensor dengan jarak pada penggaris.

## 3. Dasar Teori Singkat

### Sensor Ultrasonik HC-SR04

HC-SR04 adalah sensor yang mengukur jarak menggunakan gelombang ultrasonik.
Gelombang ultrasonik adalah suara dengan frekuensi yang terlalu tinggi untuk didengar manusia.
Sensor ini memiliki bagian pemancar dan penerima yang tampak seperti dua lingkaran logam.

Prinsip kerjanya mirip dengan berteriak di dalam gua lalu mendengar gema.
Pemancar mengirim suara, lalu suara dipantulkan oleh benda di depannya.
Penerima menangkap pantulan tersebut.
Jarak dihitung dari waktu yang dibutuhkan suara untuk pergi ke benda dan kembali ke sensor.

HC-SR04 memiliki empat pin:

| Pin | Fungsi |
|---|---|
| VCC | Catu daya sensor |
| GND | Jalur ground atau negatif |
| TRIG | Masukan untuk memulai pengiriman pulsa ultrasonik |
| ECHO | Keluaran berupa pulsa yang lama waktunya sesuai waktu pantulan |

Sensor HC-SR04 versi 5 V yang digunakan memiliki jangkauan sekitar 2–400 cm.
Hasil pengukuran dipengaruhi bentuk, bahan, dan arah permukaan benda.
Benda yang lunak atau miring dapat memantulkan suara ke arah lain sehingga hasilnya kurang tepat.

### Kecepatan Suara dan Rumus Jarak

Kecepatan suara di udara sekitar 343 m/s pada suhu ruang.
Kecepatan tersebut sama dengan 0,0343 cm/µs.
Satuan **µs** berarti mikrodetik atau sepersatu juta detik.

Waktu pada pin ECHO adalah waktu perjalanan suara pergi dan pulang.
Karena itu, waktu harus dibagi dua untuk mendapatkan jarak satu arah.

```text
Jarak (cm) = waktu ECHO (µs) × 0,0343 / 2
```

Contohnya, jika waktu ECHO adalah 1.000 µs, jaraknya sekitar 17,15 cm.

### Pembagi Tegangan

HC-SR04 versi 5 V mengeluarkan tegangan sekitar 5 V pada pin ECHO.
GPIO ESP8266 tidak tahan tegangan 5 V sehingga ECHO tidak boleh terhubung langsung.
Arus maksimum tiap GPIO ESP8266 juga sekitar 12 mA.

**Pembagi tegangan** adalah rangkaian resistor yang menurunkan tegangan menjadi lebih kecil.
Pada praktikum ini digunakan resistor 1 kΩ dan 2 kΩ.

```text
Tegangan ke D6 = 5 V × 2 kΩ / (1 kΩ + 2 kΩ)
               = 5 V × 2/3
               ≈ 3,3 V
```

Dengan rangkaian ini, sinyal ECHO diturunkan menjadi sekitar 3,3 V sebelum masuk ke D6.

> **⚠️ Hati-hati**
>
> Jangan pernah menghubungkan ECHO HC-SR04 versi 5 V langsung ke GPIO ESP8266.
> Pasang pembagi tegangan sesuai tabel koneksi.
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.

> **💡 Tips**
>
> Ada sensor HC-SR04P atau RCWL-1601 yang dapat bekerja pada 3,3 V.
> Praktikum ini tetap menggunakan HC-SR04 versi 5 V dengan pembagi tegangan.

### Fungsi pulseIn()

Fungsi `pulseIn()` mengukur lama sebuah pulsa dalam mikrodetik.
Program memberi batas waktu 30.000 µs atau 30 ms saat menunggu pulsa ECHO.
Jika tidak ada pulsa yang diterima sampai batas tersebut, hasilnya adalah 0.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama |
| 2 | Sensor ultrasonik HC-SR04 | 1 | Versi 5 V dengan pin VCC, TRIG, ECHO, dan GND |
| 3 | Resistor 1 kΩ | 1 | Resistor antara ECHO dan D6 |
| 4 | Resistor 2 kΩ | 1 | Resistor antara D6 dan GND; dapat diganti dua resistor 1 kΩ seri |
| 5 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 6 | Kabel jumper | Secukupnya | Penghubung antarbagian rangkaian |
| 7 | Kabel USB data | 1 | Pemrograman dan catu daya NodeMCU |
| 8 | Komputer | 1 | Terpasang Arduino IDE |
| 9 | Penggaris | 1 | Minimal 100 cm atau meteran |
| 10 | Benda berpermukaan datar | 1 | Misalnya buku atau papan kecil |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS08-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | VCC HC-SR04 | VIN NodeMCU | Catu daya sekitar 5 V dari USB |
| 2 | GND HC-SR04 | GND NodeMCU | Ground bersama |
| 3 | TRIG HC-SR04 | D5 (GPIO14) | Keluaran pemicu dari NodeMCU |
| 4 | ECHO HC-SR04 | Salah satu kaki resistor 1 kΩ | Sinyal 5 V sebelum diturunkan |
| 5 | Kaki lain resistor 1 kΩ | D6 (GPIO12) | Titik masuk sinyal yang sudah diturunkan |
| 6 | D6 (GPIO12) | GND melalui resistor 2 kΩ | Bagian kedua pembagi tegangan |

Jalur sinyal ECHO adalah **ECHO → resistor 1 kΩ → D6**, lalu **D6 → resistor 2 kΩ → GND**.
Resistor 2 kΩ dapat diganti dengan dua resistor 1 kΩ yang disusun seri.
Dua resistor seri disambungkan ujung ke ujung sehingga nilai hambatannya dijumlahkan.

> **⚠️ Hati-hati**
>
> Pastikan VCC sensor terhubung ke VIN, bukan ke pin 3V3 NodeMCU.
> Gunakan catu daya dari USB sesuai rangkaian praktikum.
> Pastikan titik D6 berada di antara resistor 1 kΩ dan 2 kΩ.

> **💡 Tips**
>
> Pada beberapa NodeMCU v3 LoLin, pin VIN melewati dioda sehingga tegangannya turun menjadi sekitar 4,6 V.
> Pada klon tertentu, VIN bahkan tidak tersambung ke catu daya USB.
> Jika HC-SR04 selalu menampilkan "Di luar jangkauan", pindahkan VCC sensor dari VIN ke pin **VU** yang menyediakan 5 V langsung dari USB.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE

1. Buka Arduino IDE di komputer.
2. Pilih menu **File → Preferences**.
3. Cari kolom **Additional boards manager URLs**.
4. Masukkan URL berikut pada kolom tersebut.

   ```text
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```

5. Klik **OK** untuk menyimpan pengaturan.
6. Buka **Tools → Board → Boards Manager**.
7. Ketik `esp8266` pada kolom pencarian.
8. Pasang paket board **esp8266 by ESP8266 Community**.
9. Pilih **Tools → Board → esp8266 (Arduino IDE 2) / ESP8266 Boards (Arduino IDE 1.8) → NodeMCU 1.0 (ESP-12E Module)**.
10. Hubungkan NodeMCU ke komputer menggunakan kabel USB data.
11. Pilih port NodeMCU melalui menu **Tools → Port**.
12. Buka **Tools → Serial Monitor** dan pilih kecepatan **115200 baud**.

Jika port tidak muncul, periksa chip USB pada NodeMCU.
Pasang driver **CH340** atau **CP2102** sesuai chip yang digunakan.
Gunakan kabel USB data karena sebagian kabel hanya dapat mengisi daya.

Program hanya menggunakan fungsi bawaan paket board ESP8266.
Tidak ada pustaka tambahan yang perlu dipasang.

### B. Merangkai Sensor

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan HC-SR04 pada breadboard dengan pemancar dan penerima menghadap ke depan.
3. Hubungkan VCC sensor ke VIN NodeMCU.
4. Hubungkan GND sensor ke GND NodeMCU.
5. Hubungkan TRIG sensor ke D5.
6. Hubungkan ECHO sensor ke salah satu kaki resistor 1 kΩ.
7. Hubungkan kaki lain resistor 1 kΩ ke D6.
8. Hubungkan D6 ke GND melalui resistor 2 kΩ.
9. Cocokkan rangkaian dengan gambar dan tabel koneksi.
10. Periksa kembali pembagi tegangan sebelum menghubungkan USB.

> **💡 Tips**
>
> Gunakan pita warna pada badan resistor untuk membedakan nilainya.
> Ukur resistor dengan multimeter bila tersedia.
> Pastikan tidak ada kabel yang menghubungkan ECHO langsung ke D6 tanpa melalui resistor 1 kΩ.

### C. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Simpan sketch dengan nama `JS08_Ultrasonik_HCSR04`.
4. Periksa bahwa pin pada program sesuai dengan rangkaian, yaitu D5 untuk TRIG dan D6 untuk ECHO.

### D. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah pemeriksaan berhasil.
6. Buka Serial Monitor dengan kecepatan **115200 baud**.
7. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### E. Menguji Pengukuran Jarak

1. Letakkan sensor di tepi meja dengan arah pemancar dan penerima menghadap benda.
2. Letakkan penggaris lurus di depan sensor.
3. Posisi 0 cm dihitung dari bagian depan sensor.
4. Letakkan buku atau papan tegak lurus terhadap arah sensor pada jarak 10 cm.
5. Catat jarak yang tampil pada Serial Monitor setelah angka relatif stabil.
6. Ulangi pengukuran pada jarak 20, 30, 50, dan 100 cm.
7. Hitung selisih antara jarak pada penggaris dan hasil pengukuran.
8. Coba miringkan benda, lalu amati perubahan hasilnya.
9. Isi tabel pengamatan berdasarkan hasil pengujian.

> **💡 Tips**
>
> Gunakan benda yang cukup lebar dan memiliki permukaan rata.
> Usahakan permukaan benda tegak lurus terhadap arah gelombang suara.
> Hindari mengukur benda yang sangat dekat dengan sensor karena jarak minimumnya sekitar 2 cm.

## 7. Kode Program Lengkap

```cpp
const int PIN_TRIG = D5;  // TRIG sensor terhubung ke D5 atau GPIO14
const int PIN_ECHO = D6;  // ECHO terhubung ke D6 melalui pembagi tegangan

const unsigned long JEDA_BACA = 500;         // Jarak dibaca setiap 500 ms
unsigned long waktuBacaSebelumnya = 0;       // Menyimpan waktu pembacaan terakhir

void setup() {
  Serial.begin(115200);       // Memulai komunikasi dengan Serial Monitor
  delay(500);                 // Memberi waktu agar Serial Monitor siap
  pinMode(PIN_TRIG, OUTPUT);  // Mengatur TRIG sebagai keluaran
  pinMode(PIN_ECHO, INPUT);   // Mengatur ECHO sebagai masukan
  digitalWrite(PIN_TRIG, LOW);  // Memastikan TRIG rendah saat awal

  Serial.println("Pengukuran Jarak HC-SR04");
  Serial.println("Letakkan benda datar di depan sensor.");
}

void loop() {
  unsigned long waktuSekarang = millis();  // Membaca waktu sejak NodeMCU menyala

  if (waktuSekarang - waktuBacaSebelumnya >= JEDA_BACA) {
    waktuBacaSebelumnya = waktuSekarang;  // Menyimpan waktu pembacaan sekarang

    digitalWrite(PIN_TRIG, LOW);   // Menyiapkan kondisi awal TRIG
    delayMicroseconds(2);          // Menjaga TRIG rendah selama 2 mikrodetik
    digitalWrite(PIN_TRIG, HIGH);  // Memulai pulsa pemicu
    delayMicroseconds(10);         // Menjaga TRIG tinggi selama 10 mikrodetik
    digitalWrite(PIN_TRIG, LOW);   // Mengakhiri pulsa pemicu

    // Mengukur pulsa ECHO dengan batas tunggu 30.000 mikrodetik
    unsigned long durasi = pulseIn(PIN_ECHO, HIGH, 30000UL);

    if (durasi == 0) {
      Serial.println("Di luar jangkauan");  // Tidak ada pantulan yang terukur
    } else {
      float jarakCm = durasi * 0.0343 / 2.0;  // Menghitung jarak pergi-pulang
      Serial.print("Jarak: ");
      Serial.print(jarakCm, 1);  // Menampilkan satu angka di belakang koma
      Serial.println(" cm");
    }
  }
}
```

### Cara Kerja Program

1. Program mengatur D5 sebagai keluaran TRIG dan D6 sebagai masukan ECHO.
2. Fungsi `millis()` mengatur pembacaan sensor setiap 500 ms.
3. TRIG diberi pulsa HIGH selama 10 µs untuk memulai pengukuran.
4. Fungsi `pulseIn()` mengukur lama pulsa HIGH pada ECHO.
5. Batas waktu 30 ms mencegah program menunggu pantulan terlalu lama.
6. Jika hasil `pulseIn()` adalah 0, program menampilkan "Di luar jangkauan".
7. Jika pulsa diterima, durasi diubah menjadi jarak dengan rumus `durasi × 0,0343 / 2`.
8. Hasil ditampilkan dalam sentimeter dengan satu angka di belakang koma.

## 8. Tabel Pengamatan

Ukur setiap jarak sebanyak tiga kali, lalu catat hasil yang paling sering muncul.
Selisih dihitung dengan rumus berikut.

```text
Selisih = |jarak penggaris − jarak sensor|
```

Tanda garis tegak berarti selisih selalu ditulis sebagai bilangan positif.

| No | Jarak penggaris (cm) | Jarak sensor (cm) | Selisih (cm) | Keterangan hasil |
|---:|---:|---:|---:|---|
| 1 | 10 |  |  |  |
| 2 | 20 |  |  |  |
| 3 | 30 |  |  |  |
| 4 | 50 |  |  |  |
| 5 | 100 |  |  |  |

Apa yang terjadi saat permukaan benda dimiringkan?

................................................................................

## 9. Pertanyaan

1. Apa fungsi pin TRIG dan ECHO pada HC-SR04?
2. Mengapa pin ECHO tidak boleh terhubung langsung ke GPIO ESP8266?
3. Mengapa waktu tempuh gelombang suara harus dibagi dua dalam rumus jarak?
4. Berapa jarak yang terukur jika durasi pulsa ECHO adalah 2.000 µs? Tunjukkan perhitungannya.
5. Mengapa benda yang lunak atau miring dapat menghasilkan pengukuran yang kurang tepat?

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan dan hasil praktikum.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

**Troubleshooting** adalah cara mencari penyebab masalah dan memperbaikinya.

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| Port NodeMCU tidak muncul | Driver USB belum terpasang atau kabel hanya untuk pengisian daya | Pasang driver CH340 atau CP2102 sesuai chip, lalu coba kabel USB data lain |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |
| Sensor tidak memberikan hasil sama sekali | VCC, GND, TRIG, atau ECHO terpasang salah | Lepaskan USB, lalu periksa seluruh koneksi berdasarkan tabel |
| Selalu muncul "Di luar jangkauan" | Benda terlalu dekat, terlalu jauh, miring, atau tidak memantulkan suara dengan baik | Gunakan benda datar pada jarak 10–100 cm dan hadapkan tegak lurus ke sensor |
| HC-SR04 selalu menampilkan "Di luar jangkauan" pada NodeMCU v3 LoLin | VIN melewati dioda sehingga hanya sekitar 4,6 V atau VIN tidak tersambung ke USB | Lepaskan USB, lalu pindahkan VCC sensor dari VIN ke VU yang menyediakan 5 V langsung dari USB |
| Hasil jarak berubah-ubah | Benda bergerak, sensor goyang, atau ada penghalang lain di sekitar | Tahan sensor dan benda pada posisi tetap, lalu jauhkan penghalang |
| Hasil jauh berbeda dari penggaris | Titik nol penggaris tidak berada di bagian depan sensor | Ukur jarak dari bagian depan pemancar dan penerima sensor |
| NodeMCU sering mengalami reset | Catu daya atau kabel USB kurang baik | Gunakan port USB dan kabel data yang baik, lalu periksa rangkaian dari hubungan singkat |
| Nilai tetap tidak masuk akal setelah kabel diperiksa | Susunan atau nilai resistor pembagi tidak sesuai | Lepaskan USB, lalu pastikan urutannya ECHO–1 kΩ–D6–2 kΩ–GND |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 NodeMCU with HC-SR04 Ultrasonic Sensor:
https://randomnerdtutorials.com/esp8266-nodemcu-hc-sr04-ultrasonic-arduino/
