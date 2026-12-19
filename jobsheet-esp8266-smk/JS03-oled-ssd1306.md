# JS03 — Menampilkan Teks di OLED 0,96 Inci SSD1306

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 4 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Menjelaskan fungsi layar OLED dan komunikasi I2C secara sederhana.
2. Merangkai modul OLED SSD1306 dengan NodeMCU ESP8266.
3. Memasang library OLED melalui Arduino IDE.
4. Menampilkan teks, angka penghitung, dan bentuk sederhana pada layar OLED.
5. Mencari alamat I2C modul dengan program I2C scanner.

## 3. Dasar Teori Singkat

### A. Layar OLED

OLED adalah singkatan dari *Organic Light-Emitting Diode*.

Layar ini tersusun dari banyak titik cahaya kecil yang disebut piksel.

Setiap piksel dapat menghasilkan cahaya sendiri sehingga layar OLED tidak memerlukan lampu latar.

Modul yang digunakan berukuran 0,96 inci dengan resolusi 128 × 64 piksel.

Artinya, layar memiliki 128 piksel ke samping dan 64 piksel ke bawah.

Modul ini memakai pengendali SSD1306.

Pengendali adalah chip yang mengatur piksel berdasarkan perintah dari NodeMCU.

Posisi piksel ditulis dengan koordinat `(x, y)`.

Titik `(0, 0)` berada di sudut kiri atas layar.

Nilai `x` bertambah ke kanan, sedangkan nilai `y` bertambah ke bawah.

### B. Komunikasi I2C

I2C adalah cara berkomunikasi antarperangkat menggunakan dua jalur data.

SDA adalah jalur untuk mengirim dan menerima data.

SCL adalah jalur clock atau denyut yang mengatur waktu pengiriman data.

Pada NodeMCU, SDA berada di D2 dan SCL berada di D1.

Setiap perangkat I2C mempunyai alamat agar NodeMCU dapat memilih tujuan komunikasi.

Alamat OLED SSD1306 umumnya `0x3C`, tetapi beberapa modul memakai `0x3D`.

Tulisan `0x` menunjukkan bahwa angka tersebut menggunakan bilangan heksadesimal.

### C. Library dan buffer layar

Library adalah kumpulan kode siap pakai untuk mempermudah pekerjaan tertentu.

Praktikum ini menggunakan Adafruit GFX untuk fungsi gambar dan Adafruit SSD1306 untuk mengendalikan layar.

Perintah menggambar tidak langsung terlihat di OLED.

Perintah tersebut lebih dahulu disimpan di buffer, yaitu penampung sementara gambar layar di memori.

Buffer dapat diibaratkan seperti kertas gambar sementara sebelum hasilnya dipindahkan ke papan pajangan.

Fungsi `display.clearDisplay()` membersihkan buffer.

Fungsi `display.display()` mengirim isi buffer agar tampil di layar.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 buah | Papan mikrokontroler |
| 2 | Modul OLED 0,96 inci SSD1306 | 1 buah | Resolusi 128 × 64, I2C, 4 pin |
| 3 | Kabel micro-USB | 1 buah | Mendukung transfer data |
| 4 | Kabel jumper | 4 buah | Sesuaikan jenis ujung dengan modul |
| 5 | Breadboard | 1 buah | Opsional untuk memasang modul |
| 6 | Komputer | 1 unit | Terpasang Arduino IDE |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS03-rangkaian.svg)

Hubungkan pin sesuai tabel berikut.

| Pin OLED | Pin NodeMCU | Keterangan |
|---|---|---|
| VCC | 3V3 | Sumber tegangan 3,3 V |
| GND | GND | Jalur ground atau negatif |
| SCL | D1 (GPIO5) | Jalur clock I2C |
| SDA | D2 (GPIO4) | Jalur data I2C |

> **⚠️ Hati-hati**
>
> Urutan pin modul OLED ada dua versi, yaitu GND–VCC–SCL–SDA dan VCC–GND–SCL–SDA.
>
> Ikuti tulisan label pada PCB modul, bukan urutan fisik pin pada gambar atau tabel.
>
> Gunakan VCC 3,3 V dan cabut kabel USB sebelum merangkai.

> **💡 Tips**
>
> GPIO adalah kaki pin yang dapat diatur oleh program.
>
> Label D1 dan D2 adalah nama pin pada papan NodeMCU, sedangkan GPIO5 dan GPIO4 adalah nama pin pada chip ESP8266.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE

1. Buka Arduino IDE.
2. Pilih menu **File > Preferences**.
3. Masukkan alamat berikut pada **Additional Boards Manager URLs**.

   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`

4. Klik **OK**.
5. Buka **Tools > Board > Boards Manager**.
6. Cari **esp8266**.
7. Pasang paket **ESP8266 by ESP8266 Community**.
8. Pilih **Tools → Board → esp8266 (Arduino IDE 2) / ESP8266 Boards (Arduino IDE 1.8) → NodeMCU 1.0 (ESP-12E Module)**.
9. Hubungkan NodeMCU ke komputer dengan kabel USB data.
10. Pilih port NodeMCU melalui menu **Tools > Port**.
11. Pasang driver USB CH340 atau CP2102 sesuai chip pada NodeMCU jika port tidak muncul.
12. Atur kecepatan Serial Monitor ke **115200 baud**.

### B. Memasang library OLED

1. Buka **Sketch > Include Library > Manage Libraries**.
2. Cari **Adafruit SSD1306**.
3. Klik **Install**.
4. Pilih **Install all** ketika Arduino IDE menawarkan library pendukung.
5. Pastikan **Adafruit GFX Library** dan **Adafruit BusIO** ikut terpasang.
6. Tutup Library Manager setelah pemasangan selesai.

### C. Merangkai modul

1. Cabut kabel USB dari NodeMCU.
2. Periksa label VCC, GND, SCL, dan SDA pada PCB OLED.
3. Hubungkan VCC OLED ke 3V3 NodeMCU.
4. Hubungkan GND OLED ke GND NodeMCU.
5. Hubungkan SCL OLED ke D1 NodeMCU.
6. Hubungkan SDA OLED ke D2 NodeMCU.
7. Periksa kembali seluruh sambungan sebelum menghubungkan USB.

### D. Menulis dan mengunggah program

1. Buat sketch baru di Arduino IDE.
2. Salin kode program lengkap pada bagian 7.
3. Ganti isi `NAMA_SISWA` dengan nama kamu.
4. Simpan sketch dengan nama `JS03_OLED`.
5. Klik **Verify** untuk memeriksa kode.
6. Klik **Upload** untuk mengunggah program ke NodeMCU.
7. Tunggu sampai muncul pesan bahwa unggahan selesai.

### E. Menguji hasil

1. Amati tulisan judul berukuran besar di bagian atas layar.
2. Amati nama siswa di bawah judul.
3. Amati angka detik yang bertambah setiap satu detik.
4. Amati kotak yang mengelilingi judul.
5. Buka Serial Monitor dan pilih **115200 baud**.
6. Pastikan muncul pesan bahwa OLED berhasil disiapkan. Tekan tombol **RST** pada NodeMCU jika pesan awal belum muncul di Serial Monitor.
7. Isi tabel pengamatan setelah pengujian selesai.
8. Gunakan I2C scanner pada subbab **Sketch I2C Scanner** di bagian 7 jika layar tidak menampilkan apa pun.

## 7. Kode Program Lengkap

```cpp
#include <Wire.h>                 // Menyediakan fungsi komunikasi I2C
#include <Adafruit_GFX.h>         // Menyediakan fungsi teks dan gambar
#include <Adafruit_SSD1306.h>     // Menyediakan fungsi pengendali OLED

const int LEBAR_LAYAR = 128;      // Jumlah piksel layar ke samping
const int TINGGI_LAYAR = 64;      // Jumlah piksel layar ke bawah

// Reset -1 karena modul tidak memakai pin reset dari NodeMCU
Adafruit_SSD1306 display(LEBAR_LAYAR, TINGGI_LAYAR, &Wire, -1);

const char* NAMA_SISWA = "Tulis nama kamu";  // Ganti dengan nama sendiri

unsigned long waktuSebelumnya = 0;  // Menyimpan waktu perubahan terakhir
unsigned long penghitungDetik = 0;  // Menyimpan jumlah detik

void tampilkanLayar() {
  display.clearDisplay();           // Membersihkan isi buffer layar

  display.setTextColor(SSD1306_WHITE);  // Menyalakan piksel teks
  display.drawRect(0, 0, 128, 18, SSD1306_WHITE);  // Membuat kotak judul

  display.setTextSize(2);           // Memakai teks berukuran dua kali
  display.setCursor(4, 2);          // Menempatkan awal teks judul
  display.println("OLED");          // Menulis judul ke buffer

  display.setTextSize(1);           // Mengembalikan teks ke ukuran kecil
  display.setCursor(0, 21);         // Menempatkan awal nama siswa
  display.println(NAMA_SISWA);      // Menulis nama ke buffer

  display.setCursor(0, 34);         // Menempatkan awal label waktu
  display.println("Detik:");        // Menulis label penghitung

  display.setTextSize(2);           // Membesarkan angka penghitung
  display.setCursor(0, 45);         // Menempatkan awal angka
  display.println(penghitungDetik); // Menulis jumlah detik ke buffer

  display.display();                // Mengirim buffer ke layar OLED
}

void setup() {
  Serial.begin(115200);             // Menyiapkan komunikasi Serial Monitor
  delay(500);                       // Memberi waktu Serial Monitor siap
  Wire.begin();                     // Memakai SDA di D2 dan SCL di D1

  // Alamat 0x3C adalah alamat yang umum dipakai modul ini
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Buffer OLED gagal disiapkan.");
    while (true) {
      delay(1000);                  // Menghentikan program dengan aman
    }
  }

  Serial.println("OLED berhasil disiapkan.");
  tampilkanLayar();                 // Menampilkan tampilan awal
}

void loop() {
  unsigned long waktuSekarang = millis();  // Membaca waktu sejak board menyala

  // Selisih waktu diperiksa agar program tidak perlu delay satu detik
  if (waktuSekarang - waktuSebelumnya >= 1000) {
    waktuSebelumnya += 1000;        // Mencatat jadwal detik berikutnya
    penghitungDetik++;              // Menambah angka sebanyak satu
    tampilkanLayar();               // Memperbarui isi layar
  }
}
```

### Penjelasan bagian penting

`Wire.begin()` mengaktifkan I2C dengan SDA pada D2 dan SCL pada D1.

Objek `display` memakai reset `-1` karena reset OLED tidak dihubungkan ke GPIO NodeMCU.

Jangan memakai contoh lama yang menempatkan reset pada GPIO4 karena GPIO4 adalah D2 yang digunakan sebagai SDA.

`millis()` memberikan waktu dalam milidetik sejak NodeMCU menyala.

Program membandingkan selisih waktu dengan 1000 milidetik agar angka bertambah setiap detik.

`penghitungDetik++` berarti menambah nilai variabel sebanyak satu.

Semua teks dan bentuk lebih dahulu ditulis ke buffer, lalu `display.display()` menampilkannya.

> **💡 Tips**
>
> Gunakan nama panggilan maksimal 21 karakter agar tidak menimpa tulisan Detik.
>
> Jika I2C scanner menemukan alamat `0x3D`, ubah `0x3C` pada `display.begin()` menjadi `0x3D`.

> **⚠️ Hati-hati**
>
> `display.begin()` pada kode ini memeriksa keberhasilan penyediaan buffer di memori.
>
> Fungsi tersebut tidak mendeteksi kabel lepas atau alamat I2C yang salah.
>
> Karena itu, layar dapat tetap kosong walaupun pesan "OLED berhasil disiapkan" muncul.
>
> Gunakan I2C scanner untuk memeriksa apakah modul merespons dan alamat berapa yang dipakai.

### Sketch I2C Scanner

I2C scanner adalah program kecil untuk mencari perangkat yang terhubung ke jalur I2C.

Gunakan sketch ini secara terpisah jika layar tidak menyala.

Unggah kode berikut, lalu buka Serial Monitor dengan kecepatan 115200 baud.

```cpp
#include <Wire.h>                  // Menyediakan fungsi komunikasi I2C

void setup() {
  Serial.begin(115200);            // Menyiapkan komunikasi Serial Monitor
  Wire.begin();                    // Memakai SDA di D2 dan SCL di D1
  Serial.println();
  Serial.println("Pencarian perangkat I2C dimulai.");
}

void loop() {
  byte jumlahPerangkat = 0;        // Menyimpan jumlah perangkat yang ditemukan

  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);  // Mencoba menghubungi sebuah alamat
    byte hasil = Wire.endTransmission();  // Membaca hasil percobaan

    if (hasil == 0) {              // Nilai 0 berarti perangkat merespons
      Serial.print("Perangkat ditemukan di alamat 0x");
      if (alamat < 16) {
        Serial.print("0");         // Menambah nol agar alamat mudah dibaca
      }
      Serial.println(alamat, HEX); // Menampilkan alamat dalam heksadesimal
      jumlahPerangkat++;
    }
  }

  if (jumlahPerangkat == 0) {
    Serial.println("Tidak ada perangkat I2C yang ditemukan.");
  }

  Serial.println("Pencarian selesai.");
  delay(5000);                     // Mengulang pencarian setiap 5 detik
}
```

Jika OLED terpasang dengan benar, biasanya muncul alamat `0x3C`.

Sebagian modul dapat menampilkan alamat `0x3D`.

Jika tidak ada perangkat yang ditemukan, cabut USB dan periksa kembali sambungan VCC, GND, SDA, serta SCL.

## 8. Tabel Pengamatan

| No | Bagian yang diamati | Hasil yang diharapkan | Hasil pengamatan |
|---:|---|---|---|
| 1 | Judul "OLED" | Tampil dengan teks ukuran 2 |  |
| 2 | Nama siswa | Tampil sesuai nama yang ditulis |  |
| 3 | Angka penghitung | Bertambah setiap satu detik |  |
| 4 | Kotak judul | Tampil mengelilingi judul |  |
| 5 | Serial Monitor | Menampilkan pesan keberhasilan |  |
| 6 | Alamat I2C (opsional, isi jika menjalankan I2C scanner) | Terdeteksi oleh scanner |  |

## 9. Pertanyaan

1. Apa fungsi pin SDA dan SCL pada modul OLED?
2. Mengapa VCC OLED dihubungkan ke pin 3V3 NodeMCU?
3. Apa perbedaan fungsi `display.clearDisplay()` dan `display.display()`?
4. Mengapa program penghitung menggunakan `millis()` dan selisih waktu 1000 milidetik?
5. Serial Monitor menampilkan "OLED berhasil disiapkan", tetapi layar kosong dan scanner tidak menemukan perangkat. Jelaskan langkah pemeriksaan yang kamu lakukan beserta alasannya.

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan hasil praktikum kamu.

.....................................................................................................

.....................................................................................................

.....................................................................................................

## 11. Troubleshooting

| Masalah | Penyebab | Solusi |
|---|---|---|
| Port NodeMCU tidak muncul | Kabel hanya untuk mengisi daya atau driver USB belum terpasang | Ganti kabel USB data dan pasang driver CH340 atau CP2102 sesuai chip |
| Kode gagal dikompilasi karena library tidak ditemukan | Library OLED belum lengkap | Pasang Adafruit SSD1306 dengan pilihan Install all agar GFX dan BusIO ikut terpasang |
| Layar benar-benar kosong | VCC atau GND terbalik atau longgar | Cabut USB, ikuti label PCB, lalu periksa daya 3,3 V dan ground |
| Scanner tidak menemukan perangkat | SDA atau SCL tertukar, lepas, atau salah pin | Hubungkan SDA ke D2 dan SCL ke D1, lalu periksa kembali kabel |
| Layar kosong, tetapi scanner menemukan `0x3D` | Alamat pada program belum sesuai | Ganti alamat `0x3C` menjadi `0x3D` pada `display.begin()` |
| Muncul pesan buffer gagal disiapkan | Memori untuk buffer OLED tidak berhasil disediakan | Jalankan ulang NodeMCU dan kurangi pemakaian memori jika kode ditambah bagian lain |
| Angka atau tulisan tidak berubah | Perintah `display.display()` tidak dijalankan setelah buffer diubah | Pastikan fungsi tersebut dipanggil pada akhir `tampilkanLayar()` |
| Teks bertumpuk dengan tampilan sebelumnya | Buffer tidak dibersihkan sebelum menggambar | Panggil `display.clearDisplay()` pada awal `tampilkanLayar()` |

## 12. Sumber Inspirasi

- Random Nerd Tutorials, "ESP8266 0.96 inch OLED Display with Arduino IDE": https://randomnerdtutorials.com/esp8266-0-96-inch-oled-display-with-arduino-ide/
