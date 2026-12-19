# JS02 — Web Server Suhu dan Kelembapan DHT11

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa dapat:

1. Merangkai modul DHT11 dengan NodeMCU ESP8266 secara benar.
2. Membaca suhu dan kelembapan udara memakai library DHT.
3. Menghubungkan NodeMCU ke jaringan WiFi 2,4 GHz.
4. Menampilkan data sensor pada halaman web melalui browser.
5. Mengenali pembacaan sensor yang gagal dan melakukan pemeriksaan sederhana.

## 3. Dasar Teori Singkat

### DHT11

DHT11 adalah sensor digital untuk mengukur suhu dan kelembapan udara.

Kelembapan relatif menunjukkan perbandingan uap air di udara terhadap jumlah maksimum yang dapat ditampung udara pada suhu tersebut.

DHT11 umumnya mengukur suhu sekitar 0–50 °C dan kelembapan sekitar 20–90% RH.

RH berarti *relative humidity* atau kelembapan relatif.

Hasil DHT11 tidak seteliti sensor laboratorium, tetapi cukup untuk belajar monitoring lingkungan.

Sensor ini memerlukan waktu antarpembacaan sehingga program tidak boleh membacanya terus-menerus tanpa jeda.

Library DHT Adafruit hanya mau membaca sensor paling cepat setiap 2 detik. Karena itu, praktikum ini memberi jarak aman dengan membaca data setiap 3 detik.

### Web server

Web server adalah program yang menerima permintaan dari browser lalu mengirimkan halaman web sebagai jawaban.

Bayangkan web server seperti warung: browser memesan halaman, lalu server menyiapkan dan mengirim pesanan tersebut.

NodeMCU akan menjadi web server kecil yang menyajikan data suhu dan kelembapan.

Browser pada HP atau laptop berperan sebagai *client*, yaitu pihak yang meminta halaman.

Perangkat tersebut harus tersambung ke jaringan WiFi yang sama dengan NodeMCU.

### Alamat IP

Alamat IP adalah alamat perangkat di dalam sebuah jaringan.

Setelah NodeMCU tersambung ke WiFi, alamat IP-nya ditampilkan melalui Serial Monitor.

Alamat itu kemudian diketik di browser untuk membuka halaman monitoring.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 buah | Board dengan chip ESP8266 |
| 2 | Modul DHT11 3 pin | 1 buah | Sudah dilengkapi resistor pull-up |
| 3 | Breadboard | 1 buah | Opsional untuk modul 3 pin; wajib untuk sensor 4 pin + resistor 10 kΩ |
| 4 | Kabel jumper | 3 buah | Sesuaikan jenis ujung dengan modul |
| 5 | Kabel USB data | 1 buah | Untuk program dan catu daya NodeMCU |
| 6 | Laptop/PC | 1 buah | Sudah terpasang Arduino IDE |
| 7 | Jaringan WiFi 2,4 GHz | 1 | Dapat berasal dari router atau hotspot HP |
| 8 | HP/laptop untuk menguji | 1 buah | Harus tersambung ke WiFi yang sama |

Jika yang tersedia adalah sensor DHT11 4 pin tanpa modul, siapkan juga resistor 10 kΩ.

Resistor itu dipasang antara kaki DATA dan 3V3 sebagai pull-up, yaitu penahan agar sinyal DATA tetap stabil saat tidak dikirim.

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS02-rangkaian.svg)

### Tabel koneksi pin

| Pin DHT11 | Pin NodeMCU | Keterangan |
|---|---|---|
| VCC | 3V3 | Catu daya sensor 3,3 V |
| DATA | D5 (GPIO14) | Jalur data digital sensor |
| GND | GND | Titik 0 V atau ground bersama |

GPIO adalah kaki pin yang dapat diatur sebagai masukan atau keluaran digital.

> ⚠️ **Hati-hati**
>
> Gunakan 3V3 untuk modul DHT11 pada praktikum ini.
>
> GPIO ESP8266 tidak tahan tegangan 5 V.
>
> Jangan menghubungkan DATA ke rangkaian yang memberi tegangan 5 V.
>
> Cabut kabel USB sebelum mengubah susunan kabel.

> 💡 **Tips**
>
> Nama pin modul DHT11 dapat berbeda, misalnya `VCC`, `+`, `OUT`, `DATA`, `S`, atau `GND`.
>
> Ikuti tulisan pada papan modul, bukan hanya urutan kakinya.
>
> Untuk DHT11 4 pin tanpa modul, tambahkan resistor 10 kΩ antara DATA dan 3V3.

## 6. Langkah Kerja

### A. Menyiapkan board ESP8266

1. Buka Arduino IDE.
2. Buka **File > Preferences**.
3. Cari kolom **Additional boards manager URLs**.
4. Masukkan alamat berikut:

   ```text
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```

5. Klik **OK**.
6. Buka **Tools > Board > Boards Manager**.
7. Cari paket **esp8266**.
8. Pasang paket **esp8266 by ESP8266 Community**.
9. Tutup Boards Manager setelah pemasangan selesai.
10. Pilih **Tools → Board → esp8266 (Arduino IDE 2) / ESP8266 Boards (Arduino IDE 1.8) → NodeMCU 1.0 (ESP-12E Module)**.
11. Hubungkan NodeMCU ke komputer dengan kabel USB data.
12. Pilih port NodeMCU melalui menu **Tools > Port**.

Jika port tidak muncul, periksa chip USB pada NodeMCU lalu pasang driver **CH340** atau **CP2102** yang sesuai.

Coba juga kabel USB lain karena sebagian kabel hanya menyalurkan daya.

### B. Memasang library sensor

1. Buka **Sketch > Include Library > Manage Libraries**.
2. Cari **DHT sensor library**.
3. Pilih library buatan **Adafruit**.
4. Klik **Install**.
5. Pilih **Install all** jika Arduino IDE menawarkan dependensi, yaitu library lain yang dibutuhkan agar library utama dapat bekerja.
6. Pastikan **Adafruit Unified Sensor** ikut terpasang.
7. Jika belum terpasang, cari **Adafruit Unified Sensor** lalu pasang secara terpisah.

Program ini memakai `ESP8266WiFi.h` dan `ESP8266WebServer.h` yang sudah tersedia dalam paket board ESP8266.

Kedua library tersebut tidak perlu dipasang terpisah.

### C. Merangkai sensor

1. Cabut kabel USB dari NodeMCU.
2. Hubungkan VCC modul DHT11 ke 3V3 NodeMCU.
3. Hubungkan DATA modul DHT11 ke D5 atau GPIO14.
4. Hubungkan GND modul DHT11 ke GND NodeMCU.
5. Periksa kembali seluruh kabel berdasarkan tabel koneksi.
6. Pastikan tidak ada kabel yang menyentuh pin lain secara tidak sengaja.

### D. Menyalin dan memahami kode

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi yang akan digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi tersebut.
5. Pastikan nama dan kata sandi WiFi ditulis dengan huruf besar-kecil yang tepat.
6. Simpan sketch dengan nama `JS02_Web_Server_DHT11`.

NodeMCU ESP8266 hanya dapat menggunakan WiFi **2,4 GHz**.

Hotspot HP kadang memakai 5 GHz secara bawaan sehingga perlu diubah ke 2,4 GHz melalui pengaturan hotspot.

### E. Mengunggah program

1. Hubungkan NodeMCU ke komputer.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan kode.
5. Klik **Upload** setelah proses pemeriksaan berhasil.
6. Tunggu sampai pesan unggah selesai muncul.
7. Buka Serial Monitor.
8. Atur kecepatan Serial Monitor ke **115200 baud**.
9. Tekan tombol **RST** pada NodeMCU jika pesan awal belum terlihat.

### F. Menguji web server

1. Tunggu sampai Serial Monitor menampilkan alamat IP.
2. Catat alamat IP tersebut pada tabel pengamatan.
3. Hubungkan HP atau laptop ke WiFi yang sama dengan NodeMCU.
4. Buka browser pada perangkat tersebut.
5. Ketik alamat IP NodeMCU, misalnya `http://192.168.1.20`, lalu tekan Enter.
6. Amati nilai suhu dan kelembapan pada halaman.
7. Tunggu lebih dari 10 detik untuk melihat halaman memperbarui dirinya sendiri.
8. Bandingkan data pada halaman dengan pesan di Serial Monitor.
9. Hembuskan napas perlahan ke arah sensor dari jarak beberapa sentimeter.
10. Amati perubahan kelembapan setelah beberapa kali pembaruan.

Halaman diperbarui setiap 10 detik, sedangkan sensor dibaca setiap 3 detik.

Karena itu, angka di halaman tidak selalu berubah tepat saat kondisi udara berubah.

> 💡 **Tips**
>
> Jangan mengetik alamat IP contoh jika Serial Monitor menampilkan alamat yang berbeda.
>
> Jika halaman menampilkan **Sensor error**, tunggu beberapa detik lalu periksa kabel DATA dan catu daya sensor.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>       // Menyediakan fungsi WiFi untuk ESP8266
#include <ESP8266WebServer.h>  // Menyediakan web server sederhana
#include <DHT.h>               // Menyediakan fungsi pembacaan DHT11

#define DHTPIN D5              // DATA sensor terhubung ke D5 (GPIO14)
#define DHTTYPE DHT11          // Jenis sensor yang digunakan adalah DHT11

const char* ssid = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* password = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi

DHT dht(DHTPIN, DHTTYPE);       // Membuat objek sensor sesuai pin dan jenisnya
ESP8266WebServer server(80);    // Web server memakai port HTTP standar, yaitu 80

float suhu = NAN;               // NAN berarti belum ada angka suhu yang valid
float kelembapan = NAN;         // Mencegah tampilan 0% palsu sebelum pembacaan berhasil

unsigned long waktuBacaSebelumnya = 0;  // Menyimpan waktu pembacaan terakhir
const unsigned long JEDA_BACA = 3000;   // Sensor dibaca setiap 3000 ms atau 3 detik

void bacaSensor() {
  float suhuBaru = dht.readTemperature();  // Membaca suhu dalam derajat Celsius
  float kelembapanBaru = dht.readHumidity();  // Membaca kelembapan dalam persen

  if (isnan(suhuBaru) || isnan(kelembapanBaru)) {
    suhu = NAN;               // Menandai data suhu sebagai tidak valid
    kelembapan = NAN;         // Menandai data kelembapan sebagai tidak valid
    Serial.println("Gagal membaca DHT11. Periksa rangkaian sensor.");
    return;                   // Menghentikan fungsi agar data lama tidak dipakai
  }

  suhu = suhuBaru;             // Menyimpan suhu terbaru yang valid
  kelembapan = kelembapanBaru; // Menyimpan kelembapan terbaru yang valid

  Serial.print("Suhu: ");
  Serial.print(suhu, 1);       // Menampilkan satu angka di belakang koma
  Serial.print(" C | Kelembapan: ");
  Serial.print(kelembapan, 1);
  Serial.println(" %");
}

void tampilkanHalaman() {
  String html = "<!DOCTYPE html><html lang='id'>";
  html += "<head>";
  html += "<meta charset='UTF-8'>";  // Menjaga karakter halaman terbaca dengan benar
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='10'>";  // Memuat ulang halaman tiap 10 detik
  html += "<title>Monitoring DHT11</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;text-align:center;background:#eef5f7;color:#20343a;}";
  html += "main{max-width:420px;margin:50px auto;padding:24px;background:white;border-radius:14px;}";
  html += ".data{font-size:32px;font-weight:bold;margin:20px 0;}";
  html += ".label{font-size:16px;color:#52686f;}";
  html += "</style>";
  html += "</head><body><main>";
  html += "<h1>Suhu dan Kelembapan</h1>";
  html += "<p class='label'>Data sensor DHT11 melalui NodeMCU</p>";

  if (isnan(suhu) || isnan(kelembapan)) {
    html += "<p class='data'>Sensor error</p>";  // Tampil jika pembacaan tidak valid
    html += "<p>Periksa kabel DHT11 dan tunggu pembaruan berikutnya.</p>";
  } else {
    html += "<p class='label'>Suhu</p>";
    html += "<p class='data'>" + String(suhu, 1) + " &deg;C</p>";
    html += "<p class='label'>Kelembapan</p>";
    html += "<p class='data'>" + String(kelembapan, 1) + " %</p>";
  }

  html += "<p class='label'>Halaman diperbarui otomatis setiap 10 detik.</p>";
  html += "</main></body></html>";

  server.send(200, "text/html; charset=UTF-8", html);  // Mengirim halaman dengan status berhasil
}

void setup() {
  Serial.begin(115200);       // Menyiapkan komunikasi dengan Serial Monitor
  Serial.println();
  Serial.println("Memulai web server DHT11...");

  dht.begin();                // Mengaktifkan sensor DHT11
  delay(2000);                // Memberi waktu sensor agar siap dibaca

  WiFi.mode(WIFI_STA);        // Mengatur ESP8266 sebagai perangkat yang terhubung ke router
  WiFi.begin(ssid, password); // Mulai menghubungkan ke WiFi
  Serial.print("Menghubungkan ke WiFi");

  int jumlahPercobaan = 0;    // Menghitung lama percobaan koneksi
  while (WiFi.status() != WL_CONNECTED && jumlahPercobaan < 40) {
    delay(500);               // Menunggu setengah detik sebelum memeriksa lagi
    Serial.print(".");
    jumlahPercobaan++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi gagal terhubung. Periksa nama, sandi, dan jaringan 2,4 GHz.");
    while (true) {
      delay(1000);            // Menghentikan proses tanpa membebani mikrokontroler
    }
  }

  Serial.println();
  Serial.print("WiFi terhubung. Buka alamat: http://");
  Serial.println(WiFi.localIP());  // Menampilkan alamat IP untuk browser

  bacaSensor();               // Mengambil data awal setelah sensor dan WiFi siap
  waktuBacaSebelumnya = millis();  // Mencatat waktu pembacaan awal

  server.on("/", tampilkanHalaman);  // Menjalankan fungsi saat halaman utama diminta
  server.begin();             // Mengaktifkan web server
  Serial.println("Web server siap digunakan.");
}

void loop() {
  server.handleClient();      // Memeriksa dan melayani permintaan browser

  if (millis() - waktuBacaSebelumnya >= JEDA_BACA) {
    waktuBacaSebelumnya = millis();  // Mencatat waktu pembacaan sekarang
    bacaSensor();                    // Membaca sensor tanpa delay di loop utama
  }
}
```

### Bagian penting dalam program

`NAN` berarti *Not a Number* atau nilai yang bukan angka.

Nilai awal `NAN` membantu program membedakan sensor yang belum terbaca dari suhu 0 °C yang benar.

Fungsi `isnan()` memeriksa apakah hasil pembacaan bukan angka yang valid.

Fungsi `millis()` memberikan jumlah milidetik sejak NodeMCU dinyalakan.

Selisih waktu dipakai untuk membaca sensor setiap 3 detik tanpa menghentikan pelayanan browser.

Tag `<meta http-equiv='refresh' content='10'>` meminta browser memuat ulang halaman setiap 10 detik.

## 8. Tabel Pengamatan

Alamat IP NodeMCU: ____________________

Nama WiFi yang digunakan: ____________________

| Pengamatan ke | Suhu di web (°C) | Kelembapan di web (%) | Suhu di Serial Monitor (°C) | Kelembapan di Serial Monitor (%) | Keterangan |
|---:|---:|---:|---:|---:|---|
| 1 |  |  |  |  |  |
| 2 |  |  |  |  |  |
| 3 |  |  |  |  |  |
| 4 |  |  |  |  |  |
| 5 |  |  |  |  |  |

Catat kondisi pengujian pada kolom keterangan, misalnya kondisi awal, setelah 5 menit, atau setelah sensor dihembus perlahan.

## 9. Pertanyaan

1. Pin NodeMCU manakah yang digunakan untuk menerima DATA dari DHT11?
2. Mengapa NodeMCU harus memakai jaringan WiFi 2,4 GHz pada praktikum ini?
3. Apa fungsi `millis()` dalam program pembacaan sensor?
4. Mengapa variabel suhu dan kelembapan diberi nilai awal `NAN`, bukan 0?
5. Jika browser menampilkan **Sensor error** tetapi NodeMCU tetap terhubung ke WiFi, uraikan langkah pemeriksaan yang akan kamu lakukan beserta alasannya!

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan hasil pengamatanmu.

______________________________________________________________________________

______________________________________________________________________________

______________________________________________________________________________

______________________________________________________________________________

## 11. Troubleshooting

| Masalah | Kemungkinan penyebab | Solusi |
|---|---|---|
| Port NodeMCU tidak muncul | Driver USB belum terpasang atau kabel hanya untuk daya | Pasang driver CH340/CP2102 sesuai chip dan coba kabel USB data lain |
| Program gagal dikompilasi karena library DHT | Library sensor belum lengkap | Pasang DHT sensor library oleh Adafruit dan Adafruit Unified Sensor |
| WiFi gagal terhubung | Nama/sandi salah atau jaringan memakai 5 GHz | Periksa kembali isian WiFi dan gunakan jaringan 2,4 GHz |
| Halaman tidak dapat dibuka | Perangkat berbeda jaringan atau alamat IP salah | Samakan WiFi perangkat dan salin IP yang tampil di Serial Monitor |
| Halaman menampilkan Sensor error | Kabel DATA longgar, pin salah, atau sensor belum siap | Cabut USB, periksa DATA ke D5 dan catu daya, lalu rangkai kembali dan tunggu beberapa detik |
| Nilai sensor tidak berubah | Halaman belum diperbarui atau pembacaan DHT11 lambat mengikuti perubahan | Tunggu beberapa pembaruan 10 detik dan perhatikan data pada Serial Monitor |
| Angka suhu/kelembapan tidak wajar | Sensor terkena panas board, tertutup, atau rusak | Jauhkan sensor dari panas NodeMCU, beri ruang udara, lalu coba sensor lain jika perlu |
| Serial Monitor menampilkan karakter aneh | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud lalu tekan RST |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 DHT11/DHT22 Temperature and Humidity Web Server with Arduino IDE:

https://randomnerdtutorials.com/esp8266-dht11dht22-temperature-and-humidity-web-server-with-arduino-ide/

Seluruh penjelasan dan kode pada jobsheet ini disusun ulang untuk keperluan pembelajaran.
