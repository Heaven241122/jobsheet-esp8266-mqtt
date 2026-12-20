# JS09 — Web Server Suhu DS18B20

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai sensor DS18B20 dengan resistor pull-up yang tepat.
2. Membaca suhu dalam satuan Celsius menggunakan protokol 1-Wire.
3. Menampilkan suhu Celsius, Fahrenheit, minimum, dan maksimum pada halaman web.
4. Menangani pembacaan sensor yang gagal tanpa menampilkan suhu palsu.
5. Membaca alamat IP dan hasil pengukuran melalui Serial Monitor.

## 3. Dasar Teori Singkat

### Sensor DS18B20 dan Protokol 1-Wire

DS18B20 adalah sensor suhu digital.
Sensor ini mengirim hasil pengukuran dalam bentuk data, bukan tegangan analog.
Rentang pengukurannya adalah -55 °C sampai 125 °C.

**Protokol 1-Wire** adalah cara berkomunikasi yang hanya memerlukan satu kabel data dan GND.
Bayangkan satu kabel data seperti satu jalan yang dapat dipakai beberapa sensor.
Setiap DS18B20 memiliki alamat unik agar data dari tiap sensor dapat dibedakan.
Pada praktikum ini hanya digunakan satu sensor dengan indeks `0`.

DS18B20 memerlukan waktu untuk mengubah suhu menjadi data digital.
Pada resolusi 12 bit, proses ini memerlukan waktu sekitar 750 ms.
**Resolusi** adalah tingkat ketelitian hasil pengukuran digital.

Sensor memerlukan resistor 4,7 kΩ antara kabel data dan 3V3.
Resistor ini disebut **pull-up**, yaitu resistor yang menjaga kabel data berada pada logika HIGH saat tidak sedang dikirimi data.

### Web Server dan WiFi Station

**Web server** adalah program yang menerima permintaan dari browser lalu mengirim jawaban.
Pada praktikum ini, NodeMCU menjadi web server yang menampilkan data suhu.
Halaman akan memuat ulang dirinya setiap 10 detik agar data yang terlihat diperbarui.

Mode **station (STA)** membuat ESP8266 bergabung ke jaringan WiFi yang sudah ada.
ESP8266 hanya mendukung WiFi **2,4 GHz**.
Jaringan yang hanya memakai 5 GHz tidak dapat digunakan.

**Alamat IP** adalah alamat NodeMCU di dalam jaringan.
Alamat ini diketik pada browser HP atau komputer untuk membuka halaman suhu.

### Suhu Minimum dan Maksimum

Program menyimpan suhu terendah dan tertinggi sejak NodeMCU dinyalakan.
Setiap pembacaan yang berhasil dibandingkan dengan kedua nilai tersebut.
Jika sensor gagal dibaca, nilai suhu saat ini ditandai sebagai error.
Nilai minimum dan maksimum dari pembacaan sebelumnya tetap disimpan.

> **⚠️ Hati-hati**
>
> GPIO ESP8266 tidak tahan tegangan 5 V.
> Gunakan VDD 3,3 V sesuai rangkaian praktikum ini.
> Kaki DS18B20 yang terpasang terbalik dapat membuat sensor menjadi panas dan rusak.
> Segera cabut USB jika badan sensor terasa panas.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama dengan WiFi |
| 2 | Sensor DS18B20 | 1 | Bentuk TO-92 atau kabel waterproof |
| 3 | Resistor 4,7 kΩ | 1 | Pull-up antara DQ dan 3V3 |
| 4 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 5 | Kabel jumper | Secukupnya | Penghubung antarbagian rangkaian |
| 6 | Kabel USB data | 1 | Pemrograman dan catu daya NodeMCU |
| 7 | Komputer | 1 | Terpasang Arduino IDE |
| 8 | Router WiFi atau hotspot HP | 1 | Jaringan 2,4 GHz |
| 9 | HP atau komputer untuk browser | 1 | Terhubung ke WiFi yang sama |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS09-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian DS18B20 | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | GND | GND NodeMCU | Kaki atau kabel hitam |
| 2 | DQ atau data | D5 (GPIO14) | Jalur data 1-Wire |
| 3 | VDD | 3V3 NodeMCU | Catu daya sensor 3,3 V |
| 4 | Resistor 4,7 kΩ | Antara DQ dan 3V3 | Resistor pull-up data |

Untuk DS18B20 bentuk **TO-92**, hadapkan sisi datar sensor ke arah kita dengan tiga kaki menghadap ke bawah.
Urutan kaki dari kiri ke kanan adalah **GND, DQ, VDD**.
TO-92 adalah bentuk badan sensor kecil yang menyerupai transistor dengan tiga kaki.

Untuk versi kabel **waterproof**, warna yang umum digunakan adalah merah untuk VDD, hitam untuk GND, dan kuning untuk DQ.
Waterproof berarti sensor dilapisi pelindung agar tahan air.
Warna kabel dapat berbeda pada produk lain, sehingga tetap periksa datasheet atau keterangan dari penjual.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Jangan hanya mengandalkan bentuk atau warna tanpa memeriksa keterangan sensor.
> Jangan menukar posisi VDD dan GND.

> **💡 Tips**
>
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard.
> Gunakan kabel jumper female-to-male dari pin NodeMCU ke breadboard jika diperlukan.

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

### B. Memasang Pustaka Sensor

**Pustaka** adalah kumpulan kode siap pakai untuk membantu program berkomunikasi dengan perangkat tertentu.

1. Buka **Sketch → Include Library → Manage Libraries** pada Arduino IDE 1.8 atau **Tools → Manage Libraries** pada Arduino IDE 2.
2. Ketik `OneWire` pada kolom pencarian.
3. Pasang pustaka **OneWire** karya **Paul Stoffregen dkk.**.
4. Ketik `DallasTemperature` pada kolom pencarian.
5. Pasang pustaka **DallasTemperature** karya **Miles Burton**.
6. Tutup Library Manager setelah pemasangan selesai.

Pustaka `ESP8266WiFi.h` dan `ESP8266WebServer.h` sudah tersedia dalam paket board ESP8266.

### C. Merangkai Sensor

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan DS18B20 pada breadboard.
3. Hubungkan kaki GND sensor ke GND NodeMCU.
4. Hubungkan kaki DQ sensor ke D5.
5. Hubungkan kaki VDD sensor ke 3V3.
6. Pasang resistor 4,7 kΩ antara jalur DQ dan jalur 3V3.
7. Cocokkan rangkaian dengan gambar dan tabel koneksi.
8. Periksa kembali urutan kaki sensor sebelum memberi catu daya.

### D. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi 2,4 GHz yang digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi tersebut.
5. Periksa kembali nama dan kata sandi karena keduanya peka terhadap huruf besar dan kecil.
6. Simpan sketch dengan nama `JS09_Web_Server_DS18B20`.

> **⚠️ Hati-hati**
>
> Jangan membagikan kata sandi WiFi asli saat mengunggah kode ke tempat umum.
> Gunakan hotspot praktikum bila tersedia.

### E. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah proses pemeriksaan berhasil.
6. Tunggu sampai pesan unggah selesai muncul.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.
8. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### F. Menguji Web Server

1. Pastikan Serial Monitor menampilkan pesan bahwa WiFi terhubung.
2. Catat alamat IP yang muncul, misalnya `192.168.1.25`.
3. Hubungkan HP atau komputer ke jaringan WiFi yang sama dengan NodeMCU.
4. Buka browser, lalu ketik `http://` diikuti alamat IP NodeMCU.
5. Amati suhu Celsius, Fahrenheit, minimum, dan maksimum pada halaman.
6. Tunggu sekitar 10 detik dan perhatikan halaman dimuat ulang secara otomatis.
7. Pegang ujung sensor dengan lembut selama beberapa saat.
8. Amati kenaikan suhu dan perubahan nilai maksimum.
9. Lepaskan pegangan, lalu amati suhu kembali turun perlahan.
10. Cabut kabel data sensor hanya setelah kabel USB dilepas untuk mencoba kondisi error.
11. Hubungkan USB kembali dan amati tulisan **Sensor error** setelah jadwal pembacaan berikutnya.
12. Matikan catu daya sebelum memasang kembali kabel data, lalu isi tabel pengamatan.

> **💡 Tips**
>
> Pembacaan sensor dilakukan setiap 5 detik, sedangkan halaman dimuat ulang setiap 10 detik.
> Jangan memakai alamat IP contoh jika alamat pada Serial Monitor berbeda.
> Nonaktifkan data seluler sementara pada HP bila browser tetap membuka jaringan lain.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>       // Pustaka untuk koneksi WiFi ESP8266
#include <ESP8266WebServer.h>  // Pustaka untuk membuat web server
#include <OneWire.h>           // Pustaka untuk komunikasi 1-Wire
#include <DallasTemperature.h> // Pustaka untuk membaca DS18B20

const char* NAMA_WIFI = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* PASSWORD_WIFI = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi

const int PIN_DS18B20 = D5;             // Data sensor dihubungkan ke D5 atau GPIO14
const unsigned long INTERVAL_BACA = 5000;  // Sensor dibaca setiap 5000 ms atau 5 detik

OneWire oneWire(PIN_DS18B20);          // Membuat jalur 1-Wire pada pin D5
DallasTemperature sensors(&oneWire);   // Menghubungkan pustaka sensor ke jalur 1-Wire
ESP8266WebServer server(80);           // Web server memakai port HTTP standar, yaitu 80

float suhuC = NAN;    // NAN berarti belum ada angka suhu yang valid
float suhuMin = NAN;  // Menyimpan suhu terendah sejak NodeMCU menyala
float suhuMax = NAN;  // Menyimpan suhu tertinggi sejak NodeMCU menyala

unsigned long waktuBacaSebelumnya = 0;  // Menyimpan waktu pembacaan terakhir

String angkaSuhu(float nilai) {
  if (isnan(nilai)) {
    return "--";  // Tanda strip dipakai jika belum ada pembacaan yang berhasil
  }
  return String(nilai, 1);  // Menampilkan suhu dengan satu angka di belakang koma
}

void bacaSuhu() {
  sensors.requestTemperatures();             // Meminta sensor mengukur suhu
  float hasil = sensors.getTempCByIndex(0);  // Membaca sensor pertama dengan indeks 0

  if (hasil == DEVICE_DISCONNECTED_C || isnan(hasil)) {
    suhuC = NAN;  // Menandai bahwa pembacaan saat ini gagal
    Serial.println("Sensor error. Periksa rangkaian DS18B20.");
    return;       // Keluar agar nilai minimum dan maksimum tidak berubah
  }

  suhuC = hasil;  // Menyimpan hasil pembacaan yang valid

  if (isnan(suhuMin) || suhuC < suhuMin) {
    suhuMin = suhuC;  // Memperbarui suhu minimum
  }
  if (isnan(suhuMax) || suhuC > suhuMax) {
    suhuMax = suhuC;  // Memperbarui suhu maksimum
  }

  Serial.print("Suhu: ");
  Serial.print(suhuC, 1);
  Serial.print(" C | Minimum: ");
  Serial.print(suhuMin, 1);
  Serial.print(" C | Maksimum: ");
  Serial.print(suhuMax, 1);
  Serial.println(" C");
}

void kirimBeranda() {
  String html = "<!DOCTYPE html><html lang='id'>";
  html += "<head><meta charset='UTF-8'>";
  html += "<meta http-equiv='refresh' content='10'>";  // Memuat ulang halaman tiap 10 detik
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Monitor Suhu DS18B20</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;text-align:center;background:#eef5f7;}";
  html += ".kartu{background:white;padding:20px;margin:20px auto;max-width:380px;border-radius:12px;}";
  html += ".suhu{font-size:42px;color:#087e8b;margin:12px;}";
  html += ".error{color:#b3261e;font-weight:bold;}";
  html += ".rinci{display:inline-block;text-align:left;line-height:1.8;}";
  html += "</style></head><body>";
  html += "<div class='kartu'><h1>Monitor Suhu</h1>";
  html += "<p>Sensor DS18B20</p>";

  if (isnan(suhuC)) {
    html += "<p class='error'>Sensor error</p>";  // Jangan menampilkan angka suhu palsu
  } else {
    float suhuF = suhuC * 9.0 / 5.0 + 32.0;  // Mengubah Celsius menjadi Fahrenheit
    html += "<p class='suhu'>" + String(suhuC, 1) + " &deg;C</p>";
    html += "<p>" + String(suhuF, 1) + " &deg;F</p>";
  }

  html += "<div class='rinci'>";
  html += "Minimum: <b>" + angkaSuhu(suhuMin) + " &deg;C</b><br>";
  html += "Maksimum: <b>" + angkaSuhu(suhuMax) + " &deg;C</b>";
  html += "</div>";
  html += "<p><small>Halaman diperbarui otomatis setiap 10 detik.</small></p>";
  html += "</div></body></html>";

  server.send(200, "text/html; charset=UTF-8", html);  // Mengirim halaman ke browser
}

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(1000);           // Memberi waktu agar Serial Monitor siap

  sensors.begin();  // Menyiapkan komunikasi dengan DS18B20
  Serial.println("Sensor DS18B20 disiapkan.");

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
    while (true) {
      delay(1000);  // Menghentikan proses tanpa memicu reset berulang
    }
  }

  Serial.println("WiFi berhasil terhubung.");
  Serial.print("Buka alamat: http://");
  Serial.println(WiFi.localIP());  // Menampilkan alamat IP NodeMCU

  bacaSuhu();                       // Membaca sensor pertama kali sebelum server dijalankan
  waktuBacaSebelumnya = millis();  // Pembacaan berikutnya dilakukan 5 detik kemudian

  server.on("/", HTTP_GET, kirimBeranda);  // Route halaman utama
  server.begin();                         // Menjalankan web server
  Serial.println("Web server siap digunakan.");
}

void loop() {
  server.handleClient();  // Memeriksa dan melayani permintaan browser

  unsigned long waktuSekarang = millis();  // Membaca waktu sejak NodeMCU menyala
  if (waktuSekarang - waktuBacaSebelumnya >= INTERVAL_BACA) {
    waktuBacaSebelumnya = waktuSekarang;  // Mencatat jadwal pembacaan berikutnya
    bacaSuhu();                          // Membaca dan memperbarui data suhu
  }
}
```

### Cara Kerja Program

1. Pustaka OneWire dan DallasTemperature membantu NodeMCU berkomunikasi dengan DS18B20.
2. Variabel suhu diawali `NAN`, artinya belum tersedia angka yang sah.
3. Program menghubungkan NodeMCU ke WiFi dalam mode STA dengan batas percobaan sekitar 20 detik.
4. Fungsi `bacaSuhu()` dipanggil sekali di `setup()` agar data awal sudah tersedia sebelum halaman dibuka.
5. Hasil `DEVICE_DISCONNECTED_C`, yaitu -127 °C, dianggap sebagai error.
6. Pembacaan yang berhasil dipakai untuk memperbarui suhu minimum dan maksimum.
7. Fungsi `millis()` mengatur pembacaan setiap 5 detik tanpa memakai `delay()` panjang.
8. Halaman utama menampilkan data suhu dan dimuat ulang setiap 10 detik.

## 8. Tabel Pengamatan

Isi tabel berikut berdasarkan hasil praktikum.

| No | Kondisi pengujian | Suhu (°C) | Suhu (°F) | Minimum (°C) | Maksimum (°C) | Keterangan |
|---:|---|---:|---:|---:|---:|---|
| 1 | Pembacaan pertama yang berhasil |  |  |  |  |  |
| 2 | Sensor dibiarkan selama 1 menit |  |  |  |  |  |
| 3 | Sensor dipegang dengan lembut |  |  |  |  |  |
| 4 | Sensor dilepas kembali selama 1 menit |  |  |  |  |  |
| 5 | Kabel data dilepas saat tanpa daya lalu diuji |  |  |  |  |  |

Alamat IP NodeMCU: ........................................................

Jaringan WiFi yang digunakan: ................................................

Waktu halaman dimuat ulang: ..................................................

## 9. Pertanyaan

1. Apa fungsi resistor 4,7 kΩ pada rangkaian DS18B20?
2. Mengapa kabel data DS18B20 dihubungkan ke D5 dan catu dayanya ke 3V3?
3. Apa fungsi `millis()` pada program pembacaan suhu?
4. Mengapa nilai -127 °C tidak boleh ditampilkan sebagai hasil pengukuran yang benar?
5. Bagaimana cara mengubah program agar suhu minimum dan maksimum kembali kosong setiap hari tanpa mematikan NodeMCU? Jelaskan ide langkahnya.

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
| Pustaka OneWire atau DallasTemperature tidak ditemukan | Pustaka sensor belum dipasang | Pasang OneWire karya Paul Stoffregen dkk. dan DallasTemperature karya Miles Burton |
| WiFi gagal terhubung | Nama atau sandi salah, atau jaringan hanya memakai 5 GHz | Periksa nama dan sandi, lalu gunakan WiFi 2,4 GHz |
| Halaman tidak dapat dibuka | Alamat IP salah atau perangkat berada di jaringan berbeda | Salin IP dari Serial Monitor dan samakan jaringan browser dengan NodeMCU |
| Halaman menampilkan Sensor error | Kabel longgar, urutan kaki salah, atau pull-up belum terpasang | Lepaskan USB, lalu periksa GND, DQ, VDD, dan resistor 4,7 kΩ |
| Bacaan macet di 85,0 °C | Kabel longgar atau suplai tidak stabil sehingga sensor menampilkan nilai awal registernya | Lepaskan USB, kencangkan sambungan, dan periksa catu 3,3 V serta resistor pull-up |
| Sensor menjadi panas | VDD dan GND kemungkinan terbalik | Segera cabut USB, lalu periksa urutan kaki atau warna kabel sensor |
| Suhu tidak berubah saat sensor dipegang | Perubahan belum sempat terbaca atau halaman belum dimuat ulang | Tunggu beberapa siklus pembacaan dan muat ulang halaman |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 DS18B20 Temperature Sensor Web Server with Arduino IDE:
https://randomnerdtutorials.com/esp8266-ds18b20-temperature-sensor-web-server-with-arduino-ide/
