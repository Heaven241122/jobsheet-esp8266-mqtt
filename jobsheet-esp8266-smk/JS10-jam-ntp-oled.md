# JS10 — Jam Digital NTP di OLED

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai OLED SSD1306 pada NodeMCU melalui jalur I2C.
2. Menghubungkan ESP8266 ke WiFi dan mengambil waktu dari server NTP.
3. Mengatur zona waktu Indonesia menggunakan format POSIX.
4. Menampilkan nama hari, tanggal, jam, dan zona waktu pada OLED.
5. Mengenali kegagalan koneksi WiFi atau sinkronisasi waktu.

## 3. Dasar Teori Singkat

### OLED dan Komunikasi I2C

OLED adalah layar yang dapat menampilkan tulisan dan gambar tanpa lampu latar.
Pada praktikum ini digunakan OLED 0,96 inci dengan resolusi 128 × 64 piksel.
Pengendali layarnya adalah SSD1306.

OLED berkomunikasi melalui **I2C**, yaitu jalur komunikasi yang memakai dua kabel sinyal.
SDA adalah kabel data, sedangkan SCL adalah kabel detak yang mengatur waktu pengiriman data.
Pada NodeMCU, SDA berada di D2 dan SCL berada di D1.
Alamat I2C OLED umumnya `0x3C`, tetapi sebagian modul menggunakan `0x3D`.

### NTP dan Zona Waktu

**NTP (Network Time Protocol)** adalah cara mengambil waktu yang tepat melalui internet.
Bayangkan kita menyamakan jam tangan dengan jam di stasiun televisi.
NodeMCU meminta waktu ke server NTP, lalu memakai hasilnya sebagai acuan jam digital.

ESP8266 tidak memiliki jam baterai yang tetap berjalan saat catu daya dilepas.
Karena itu, NodeMCU memerlukan internet saat dinyalakan untuk memperoleh waktu awal.
Setelah sinkron, jam tetap berjalan menggunakan penghitung waktu internal.
Waktu akan hilang jika NodeMCU di-reset atau dimatikan, lalu perlu disinkronkan lagi.

Indonesia memiliki tiga zona waktu:

| Zona | Selisih dari UTC | String zona POSIX |
|---|---:|---|
| WIB | UTC+7 | `WIB-7` |
| WITA | UTC+8 | `WITA-8` |
| WIT | UTC+9 | `WIT-9` |

**UTC** adalah acuan waktu dunia.
String zona pada program memakai aturan POSIX yang penulisan tandanya terbalik dari cara kita biasa membaca zona waktu.
Karena itu, WIB atau UTC+7 ditulis sebagai `WIB-7`, bukan `WIB+7`.

### WiFi Station

Mode **station (STA)** membuat ESP8266 bergabung ke router atau hotspot yang sudah ada.
ESP8266 hanya mendukung WiFi **2,4 GHz**.
Pastikan jaringan yang digunakan terhubung ke internet agar server NTP dapat dihubungi.

> **⚠️ Hati-hati**
>
> GPIO ESP8266 tidak tahan tegangan 5 V.
> Hubungkan OLED ke 3V3 dan ikuti label pin pada PCB modul.
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama dengan WiFi |
| 2 | OLED 0,96 inci SSD1306 | 1 | Layar 128 × 64 piksel, I2C, 4 pin |
| 3 | Breadboard | 1 (opsional) | Jika tidak menghubungkan OLED langsung dengan jumper female-to-female |
| 4 | Kabel jumper | 4 atau secukupnya | Penghubung NodeMCU dan OLED |
| 5 | Kabel USB data | 1 | Pemrograman dan catu daya NodeMCU |
| 6 | Komputer | 1 | Terpasang Arduino IDE |
| 7 | Router WiFi atau hotspot HP | 1 | Jaringan 2,4 GHz dengan internet |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS10-rangkaian.svg)

### Tabel Koneksi Pin

| No | Pin OLED | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | VCC | 3V3 NodeMCU | Catu daya OLED 3,3 V |
| 2 | GND | GND NodeMCU | Jalur ground bersama |
| 3 | SCL | D1 (GPIO5) | Kabel detak I2C |
| 4 | SDA | D2 (GPIO4) | Kabel data I2C |

Modul OLED 0,96 inci memiliki dua versi urutan pin yang umum, yaitu **GND-VCC-SCL-SDA** atau **VCC-GND-SCL-SDA**.
Ikuti tulisan label pada PCB, bukan hanya posisi kabel pada gambar.

> **💡 Tips**
>
> Gunakan kabel jumper female-to-female jika NodeMCU dan OLED dapat dihubungkan langsung.
> Pastikan setiap kabel terpasang kencang dan tidak tertukar.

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
9. Tutup Boards Manager setelah pemasangan selesai.
10. Pilih **Tools → Board → esp8266 (Arduino IDE 2) / ESP8266 Boards (Arduino IDE 1.8) → NodeMCU 1.0 (ESP-12E Module)**.
11. Hubungkan NodeMCU ke komputer menggunakan kabel USB data.
12. Pilih port NodeMCU melalui menu **Tools → Port**.
13. Buka **Tools → Serial Monitor** dan pilih kecepatan **115200 baud**.

Jika port tidak muncul, periksa chip USB pada NodeMCU.
Pasang driver **CH340** atau **CP2102** sesuai chip yang digunakan.
Periksa juga kabel USB karena sebagian kabel hanya mendukung pengisian daya.

### B. Memasang Pustaka OLED

1. Buka **Sketch → Include Library → Manage Libraries** pada Arduino IDE 1.8 atau **Tools → Manage Libraries** pada Arduino IDE 2.
2. Ketik `Adafruit SSD1306` pada kolom pencarian.
3. Pasang pustaka **Adafruit SSD1306**.
4. Pilih **Install all** jika Arduino IDE menawarkan pustaka pendukung.
5. Pastikan **Adafruit GFX Library** dan **Adafruit BusIO** ikut terpasang.
6. Tutup Library Manager setelah pemasangan selesai.

Pustaka `time.h`, `ESP8266WiFi.h`, dan `Wire.h` sudah tersedia dalam paket board ESP8266.
Program ini tidak memerlukan pustaka NTPClient.
Rujuk kembali **JS03** untuk pengenalan OLED dan sketch **I2C scanner** untuk mencari alamat layar.

### C. Merangkai OLED

1. Lepaskan kabel USB dari NodeMCU.
2. Periksa urutan label VCC, GND, SCL, dan SDA pada OLED.
3. Hubungkan VCC OLED ke 3V3 NodeMCU.
4. Hubungkan GND OLED ke GND NodeMCU.
5. Hubungkan SCL OLED ke D1.
6. Hubungkan SDA OLED ke D2.
7. Cocokkan rangkaian dengan gambar dan tabel koneksi.
8. Periksa kembali semua sambungan sebelum memberi catu daya.

### D. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi 2,4 GHz yang digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi tersebut.
5. Pastikan jaringan WiFi memiliki akses internet.
6. Simpan sketch dengan nama `JS10_Jam_NTP_OLED`.

> **⚠️ Hati-hati**
>
> Jangan membagikan kata sandi WiFi asli saat mengunggah kode ke tempat umum.
> Gunakan hotspot praktikum bila tersedia.

> **💡 Tips**
>
> Untuk WITA, ganti `configTime("WIB-7", ...)` menjadi `configTime("WITA-8", ...)` dan tulisan `WIB` menjadi `WITA`.
> Untuk WIT, gunakan `WIT-9` dan tulisan `WIT`.

### E. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah proses pemeriksaan berhasil.
6. Tunggu sampai pesan unggah selesai muncul.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.
8. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### F. Menguji Jam Digital

1. Amati tulisan penghubungan WiFi pada OLED dan Serial Monitor.
2. Tunggu sampai OLED menampilkan **Sinkron NTP...**.
3. Pastikan sinkronisasi selesai dalam waktu sekitar 20 detik.
4. Amati nama hari, tanggal, jam, dan tulisan WIB pada OLED.
5. Bandingkan hasilnya dengan jam pada HP yang waktunya diatur otomatis.
6. Catat perubahan detik selama satu menit.
7. Putuskan internet pada router atau hotspot tanpa mematikan NodeMCU.
8. Amati bahwa jam masih berjalan dari penghitung internal setelah sinkronisasi awal.
9. Reset NodeMCU saat internet masih terputus.
10. Amati pesan gagal sinkronisasi setelah batas waktu habis.
11. Hubungkan internet kembali, lalu reset NodeMCU untuk mengulang sinkronisasi.
12. Isi tabel pengamatan berdasarkan hasil pengujian.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>    // Pustaka untuk koneksi WiFi ESP8266
#include <Wire.h>           // Pustaka untuk komunikasi I2C
#include <Adafruit_GFX.h>   // Pustaka untuk menggambar teks dan bentuk
#include <Adafruit_SSD1306.h> // Pustaka untuk mengendalikan OLED SSD1306
#include <time.h>           // Pustaka bawaan untuk waktu dan NTP

const char* NAMA_WIFI = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* PASSWORD_WIFI = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi

Adafruit_SSD1306 display(128, 64, &Wire, -1);  // Layar 128x64 tanpa pin reset terpisah

const char* NAMA_HARI[] = {
  "Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu"
};

unsigned long waktuTampilSebelumnya = 0;  // Menyimpan waktu pembaruan layar terakhir

void tampilkanPesan(const char* baris1, const char* baris2) {
  display.clearDisplay();                  // Menghapus isi gambar sebelumnya
  display.setTextSize(1);                  // Memakai huruf kecil untuk pesan
  display.setTextColor(SSD1306_WHITE);     // Mengatur warna tulisan menyala
  display.setCursor(0, 16);                // Menentukan posisi baris pertama
  display.println(baris1);                 // Menulis baris pertama
  display.setCursor(0, 32);                // Menentukan posisi baris kedua
  display.println(baris2);                 // Menulis baris kedua
  display.display();                       // Mengirim gambar ke layar OLED
}

void tampilkanJam() {
  time_t sekarang = time(nullptr);  // Membaca jumlah detik waktu saat ini
  struct tm waktuLokal;             // Menyiapkan tempat untuk rincian waktu lokal
  localtime_r(&sekarang, &waktuLokal);  // Mengubah waktu menjadi hari dan jam lokal

  char teksJam[9];      // Cukup untuk HH:MM:SS dan karakter penutup
  char teksTanggal[11]; // Cukup untuk DD/MM/YYYY dan karakter penutup

  snprintf(teksJam, sizeof(teksJam), "%02d:%02d:%02d",
           waktuLokal.tm_hour, waktuLokal.tm_min, waktuLokal.tm_sec);
  snprintf(teksTanggal, sizeof(teksTanggal), "%02d/%02d/%04d",
           waktuLokal.tm_mday, waktuLokal.tm_mon + 1, waktuLokal.tm_year + 1900);

  display.clearDisplay();               // Menghapus tampilan detik sebelumnya
  display.setTextColor(SSD1306_WHITE);  // Mengatur warna tulisan menyala

  display.setTextSize(2);               // Membuat jam lebih besar
  display.setCursor(16, 4);             // Meletakkan jam di bagian atas
  display.print(teksJam);               // Menampilkan HH:MM:SS

  display.drawLine(0, 26, 127, 26, SSD1306_WHITE);  // Garis pemisah layar

  display.setTextSize(1);               // Memakai huruf kecil untuk rincian
  display.setCursor(0, 32);
  display.print("Hari: ");
  display.println(NAMA_HARI[waktuLokal.tm_wday]);  // tm_wday: Minggu = 0

  display.setCursor(0, 43);
  display.print("Tgl : ");
  display.println(teksTanggal);         // Menampilkan DD/MM/YYYY

  display.setCursor(0, 54);
  display.print("Zona: WIB");           // Zona waktu yang dipakai program

  display.display();                    // Menampilkan seluruh gambar ke OLED
}

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(1000);           // Memberi waktu agar Serial Monitor siap

  Wire.begin();  // Memulai I2C dengan SDA = D2 dan SCL = D1

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Buffer OLED gagal dibuat. Periksa pemasangan pustaka.");
    while (true) {
      delay(1000);  // Menghentikan proses tanpa memicu reset berulang
    }
  }

  tampilkanPesan("Menghubungkan WiFi", "Mohon tunggu...");

  WiFi.mode(WIFI_STA);                 // Mengatur ESP8266 sebagai perangkat station
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);  // Mulai menghubungkan ke WiFi
  Serial.print("Menghubungkan ke WiFi");

  int jumlahPercobaan = 0;  // Menghitung waktu menunggu koneksi
  while (WiFi.status() != WL_CONNECTED && jumlahPercobaan < 40) {
    delay(500);         // Menunggu setengah detik
    Serial.print(".");  // Menampilkan tanda proses koneksi
    jumlahPercobaan++;  // Menambah hitungan percobaan
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi gagal terhubung. Periksa nama, sandi, dan jaringan 2,4 GHz.");
    tampilkanPesan("WiFi gagal!", "Cek Serial Monitor");
    while (true) {
      delay(1000);  // Program berhenti karena waktu tidak dapat diambil
    }
  }

  Serial.println("WiFi berhasil terhubung.");
  Serial.print("Alamat IP: ");
  Serial.println(WiFi.localIP());

  // Tanda minus pada WIB-7 mengikuti aturan POSIX untuk UTC+7
  configTime("WIB-7", "pool.ntp.org", "id.pool.ntp.org");

  tampilkanPesan("Sinkron NTP...", "Mohon tunggu");
  Serial.println("Menunggu sinkronisasi NTP...");

  unsigned long mulaiTunggu = millis();  // Mencatat awal waktu tunggu NTP
  while (time(nullptr) <= 1700000000 && millis() - mulaiTunggu < 20000) {
    delay(500);  // Memberi waktu kepada ESP8266 untuk memproses jawaban NTP
  }

  if (time(nullptr) <= 1700000000) {
    Serial.println("Sinkronisasi NTP gagal. Periksa internet dan server NTP.");
    tampilkanPesan("NTP gagal!", "Periksa internet");
    while (true) {
      delay(1000);  // Program berhenti agar tidak menampilkan jam yang salah
    }
  }

  Serial.println("Waktu berhasil disinkronkan.");
  waktuTampilSebelumnya = millis() - 1000;  // Agar jam langsung tampil di loop
}

void loop() {
  unsigned long waktuSekarang = millis();  // Membaca waktu sejak NodeMCU menyala

  if (waktuSekarang - waktuTampilSebelumnya >= 1000) {
    waktuTampilSebelumnya = waktuSekarang;  // Mencatat jadwal pembaruan berikutnya
    tampilkanJam();                         // Memperbarui jam setiap satu detik
  }
}
```

### Cara Kerja Program

1. Objek `display` mengatur OLED 128 × 64 tanpa pin reset terpisah.
2. Fungsi `Wire.begin()` memakai D2 sebagai SDA dan D1 sebagai SCL.
3. Program menghubungkan WiFi dalam mode STA dengan batas percobaan sekitar 20 detik.
4. Fungsi `configTime()` memilih zona WIB dan dua server NTP.
5. Nilai waktu dianggap sudah sah jika lebih besar dari `1700000000`.
6. Program menunggu sinkronisasi paling lama sekitar 20 detik.
7. Fungsi `localtime_r()` mengubah waktu menjadi jam, hari, dan tanggal lokal.
8. Fungsi `snprintf()` menyusun angka dengan format dua digit agar tampilan tetap rapi.
9. Fungsi `millis()` memperbarui OLED setiap satu detik.
10. Array `NAMA_HARI` menerjemahkan nomor hari menjadi nama hari bahasa Indonesia.

> **💡 Tips**
>
> `display.begin()` hanya melaporkan kegagalan jika memori untuk buffer OLED tidak cukup.
> Fungsi ini tidak mendeteksi kabel lepas atau alamat I2C yang salah.
> Gunakan I2C scanner dari JS03 untuk memeriksa alamat OLED bila layar tidak menyala.
> Jika alamat yang ditemukan adalah `0x3D`, ganti `0x3C` pada `display.begin()`.

## 8. Tabel Pengamatan

Isi tabel berikut berdasarkan hasil praktikum.

| No | Kondisi pengujian | Tampilan OLED | Waktu pada HP | Selisih | Keterangan |
|---:|---|---|---|---|---|
| 1 | WiFi dan internet tersedia |  |  |  |  |
| 2 | Setelah jam berjalan 1 menit |  |  |  |  |
| 3 | Internet diputus setelah sinkronisasi |  |  |  |  |
| 4 | NodeMCU di-reset saat internet terputus |  |  |  |  |
| 5 | Internet dihubungkan kembali lalu reset |  |  |  |  |

Zona waktu yang digunakan: ..................................................

Nama hari yang tampil: .......................................................

## 9. Pertanyaan

1. Apa fungsi kabel SDA dan SCL pada OLED?
2. Mengapa NodeMCU memerlukan internet saat jam digital pertama kali dinyalakan?
3. Mengapa WIB atau UTC+7 ditulis sebagai `WIB-7` pada program?
4. Apa fungsi `localtime_r()` dan `snprintf()` dalam menyiapkan tampilan jam?
5. Bagaimana cara mengubah tampilan menjadi format 12 jam dengan keterangan AM atau PM? Jelaskan bagian program yang perlu diubah.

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
| Pustaka OLED tidak ditemukan saat kompilasi | Adafruit SSD1306 atau pustaka pendukung belum terpasang | Pasang Adafruit SSD1306, Adafruit GFX Library, dan Adafruit BusIO |
| OLED tidak menyala | Kabel SDA atau SCL tertukar, kabel longgar, atau urutan VCC dan GND salah | Lepaskan USB, lalu periksa label PCB dan tabel koneksi |
| OLED tetap kosong meski koneksi benar | Alamat I2C modul bukan `0x3C` | Jalankan I2C scanner dari JS03 dan ganti alamat menjadi `0x3D` jika itu yang ditemukan |
| WiFi gagal terhubung | Nama atau sandi salah, atau jaringan hanya memakai 5 GHz | Periksa nama dan sandi, lalu gunakan WiFi 2,4 GHz |
| Pesan NTP gagal tampil | WiFi tidak memiliki internet atau WiFi sekolah/instansi memblokir NTP pada port UDP 123 | Periksa internet; jika sinkronisasi tetap timeout, coba hotspot HP lalu reset NodeMCU |
| Hari atau jam tidak sesuai | Zona waktu belum sesuai daerah | Gunakan `WIB-7`, `WITA-8`, atau `WIT-9` dan sesuaikan tulisan zona pada OLED |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 NodeMCU Date and Time NTP Client Server Arduino IDE:
https://randomnerdtutorials.com/esp8266-nodemcu-date-time-ntp-client-server-arduino/
