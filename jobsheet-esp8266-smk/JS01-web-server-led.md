# JS01 — Web Server Kontrol 2 LED

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai dua LED pada NodeMCU dengan resistor pembatas arus.
2. Menghubungkan ESP8266 ke jaringan WiFi dalam mode station.
3. Membuat web server sederhana menggunakan pustaka bawaan ESP8266.
4. Mengendalikan LED merah dan hijau melalui tombol pada halaman web.
5. Membaca alamat IP dan pesan proses melalui Serial Monitor.

## 3. Dasar Teori Singkat

### NodeMCU dan GPIO

NodeMCU adalah papan pengembangan yang menggunakan mikrokontroler ESP8266.
Mikrokontroler adalah komputer kecil yang dapat membaca masukan dan mengatur keluaran.
NodeMCU dapat diprogram melalui Arduino IDE dan memiliki fitur WiFi.

**GPIO** adalah kaki pin yang dapat diatur sebagai masukan atau keluaran.
Pada praktikum ini, GPIO berfungsi sebagai keluaran untuk menyalakan dan mematikan LED.
Nama pin pada papan, seperti D1 dan D2, berbeda dari nomor GPIO pada ESP8266.

| Nama pin NodeMCU | Nomor GPIO ESP8266 |
|---|---:|
| D1 | GPIO5 |
| D2 | GPIO4 |

LED adalah dioda yang mengeluarkan cahaya saat dialiri arus dengan arah yang benar.
Kaki panjang LED disebut **anoda**, sedangkan kaki pendek disebut **katoda**.
Resistor 220 Ω dipasang seri dengan LED untuk membatasi arus.

> **⚠️ Hati-hati**
>
> Arus maksimum tiap GPIO ESP8266 sekitar 12 mA.
> GPIO ESP8266 juga tidak tahan tegangan 5 V.
> Gunakan resistor 220 Ω pada setiap LED dan jangan berikan tegangan 5 V ke GPIO.

### Web Server

**Web server** adalah program yang menerima permintaan dari browser lalu memberikan jawaban.
Bayangkan web server seperti warung yang melayani pesanan pelanggan.
Browser adalah aplikasi seperti Chrome atau Firefox yang digunakan untuk membuka halaman web.

Pada praktikum ini, web server berjalan di NodeMCU.
Browser meminta halaman utama, lalu NodeMCU mengirim halaman berisi status dan tombol LED.
Saat tombol ditekan, browser membuka alamat khusus untuk mengubah keadaan LED.

Alamat khusus seperti `/led1/on` disebut **route**, yaitu jalur permintaan yang memiliki tugas tertentu.
Setelah perintah dijalankan, server mengarahkan browser kembali ke halaman utama.
Proses pengalihan ini disebut **redirect**.

### WiFi Station dan Alamat IP

Mode **station (STA)** membuat ESP8266 menjadi perangkat yang bergabung ke WiFi lain.
WiFi tersebut dapat berasal dari router atau hotspot HP.
ESP8266 hanya mendukung WiFi **2,4 GHz**, sehingga tidak dapat terhubung ke jaringan yang hanya memakai 5 GHz.

**Alamat IP** adalah alamat perangkat di dalam sebuah jaringan.
Alamat ini ditampilkan pada Serial Monitor setelah NodeMCU terhubung ke WiFi.
Browser memakai alamat IP tersebut untuk membuka halaman kontrol LED.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama dengan WiFi |
| 2 | LED merah | 1 | LED indikator pertama |
| 3 | LED hijau | 1 | LED indikator kedua |
| 4 | Resistor 220 Ω | 2 | Pembatas arus LED |
| 5 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 6 | Kabel jumper | Secukupnya | Penghubung antarbagian rangkaian |
| 7 | Kabel USB data | 1 | Pemrograman dan catu daya NodeMCU |
| 8 | Komputer | 1 | Terpasang Arduino IDE |
| 9 | Router WiFi atau hotspot HP | 1 | Jaringan 2,4 GHz |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS01-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Anoda LED merah melalui resistor 220 Ω | D1 (GPIO5) | Keluaran LED merah |
| 2 | Katoda LED merah | GND | Kaki pendek LED |
| 3 | Anoda LED hijau melalui resistor 220 Ω | D2 (GPIO4) | Keluaran LED hijau |
| 4 | Katoda LED hijau | GND | Kaki pendek LED |

Susunan tiap LED adalah **pin NodeMCU → resistor 220 Ω → anoda LED → katoda LED → GND**.
Resistor boleh dipasang pada sisi anoda seperti susunan di atas.
Yang penting, resistor terpasang seri dengan LED.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Pastikan semua GND terhubung dengan benar.
> Jangan menghubungkan pin GPIO langsung ke GND atau sumber tegangan tanpa beban yang sesuai.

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

**Baud** adalah kecepatan pengiriman data serial.
Kecepatan Serial Monitor harus sama dengan nilai `Serial.begin()` pada program.

Jika port tidak muncul, periksa chip USB pada NodeMCU.
Pasang driver **CH340** atau **CP2102** sesuai chip yang digunakan.
Periksa juga kabel USB karena sebagian kabel hanya mendukung pengisian daya.

Pustaka `ESP8266WiFi.h` dan `ESP8266WebServer.h` sudah tersedia dalam paket board ESP8266.
Tidak ada pustaka tambahan yang perlu dipasang pada praktikum ini.

### B. Merangkai LED

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan NodeMCU dan kedua LED pada breadboard dengan posisi yang sesuai.
3. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
4. Hubungkan kaki resistor lainnya ke anoda LED merah.
5. Hubungkan katoda LED merah ke GND.
6. Hubungkan D2 ke salah satu kaki resistor 220 Ω kedua.
7. Hubungkan kaki resistor lainnya ke anoda LED hijau.
8. Hubungkan katoda LED hijau ke GND.
9. Cocokkan rangkaian dengan gambar dan tabel koneksi.
10. Periksa kembali arah kedua LED sebelum memberi catu daya.

> **💡 Tips**
>
> Kaki panjang LED adalah anoda dan kaki pendek adalah katoda.
> Jika kedua kaki sudah terpotong sama panjang, lihat bagian datar pada sisi badan LED.
> Sisi yang datar menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk breadboard; gunakan kabel jumper female-to-male dari pin NodeMCU ke breadboard.

### C. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi 2,4 GHz yang digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi tersebut.
5. Periksa kembali nama dan kata sandi karena keduanya peka terhadap huruf besar dan kecil.
6. Simpan sketch dengan nama `JS01_Web_Server_LED`.

> **⚠️ Hati-hati**
>
> Jangan membagikan kata sandi WiFi asli saat mengunggah kode ke tempat umum.
> Gunakan hotspot praktikum bila tersedia.

### D. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah proses pemeriksaan berhasil.
6. Tunggu sampai pesan unggah selesai muncul.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.
8. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### E. Menguji Web Server

1. Pastikan Serial Monitor menampilkan pesan bahwa WiFi terhubung.
2. Catat alamat IP yang muncul, misalnya `192.168.1.25`.
3. Hubungkan komputer atau HP ke jaringan WiFi yang sama dengan NodeMCU.
4. Buka browser pada komputer atau HP tersebut.
5. Ketik `http://` diikuti alamat IP NodeMCU, misalnya `http://192.168.1.25`.
6. Tekan **Enter** untuk membuka halaman kontrol.
7. Tekan tombol **ON** pada bagian LED merah.
8. Amati LED merah dan status pada halaman web.
9. Tekan tombol **OFF** pada bagian LED merah.
10. Ulangi pengujian untuk LED hijau.
11. Nyalakan kedua LED bersamaan, lalu matikan kembali.
12. Isi tabel pengamatan berdasarkan hasil pengujian.

> **💡 Tips**
>
> Jangan memakai alamat IP contoh jika alamat pada Serial Monitor berbeda.
> NodeMCU dan perangkat yang membuka browser harus berada pada jaringan yang sama.
> Nonaktifkan data seluler sementara pada HP bila browser tetap membuka jaringan lain.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>       // Pustaka untuk koneksi WiFi ESP8266
#include <ESP8266WebServer.h>  // Pustaka untuk membuat web server

const char* NAMA_WIFI = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* PASSWORD_WIFI = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi

const int PIN_LED_MERAH = D1;  // LED merah dihubungkan ke D1 atau GPIO5
const int PIN_LED_HIJAU = D2;  // LED hijau dihubungkan ke D2 atau GPIO4

bool ledMerahMenyala = false;  // Menyimpan status awal LED merah
bool ledHijauMenyala = false;  // Menyimpan status awal LED hijau

ESP8266WebServer server(80);  // Web server memakai port HTTP standar, yaitu 80

String teksStatus(bool menyala) {
  return menyala ? "MENYALA" : "MATI";  // Mengubah nilai status menjadi tulisan
}

void kirimBeranda() {
  String html = "<!DOCTYPE html><html lang='id'>";
  html += "<head><meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Kontrol LED NodeMCU</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;text-align:center;background:#f4f6f8;}";
  html += ".kartu{background:white;padding:20px;margin:20px auto;max-width:360px;border-radius:12px;}";
  html += ".tombol{display:inline-block;padding:10px 20px;margin:5px;text-decoration:none;border-radius:6px;color:white;}";
  html += ".on{background:#16803c;} .off{background:#b3261e;}";
  html += "</style></head><body>";
  html += "<div class='kartu'><h1>Kontrol 2 LED</h1>";
  html += "<h2>LED Merah</h2>";
  html += "<p>Status: <b>" + teksStatus(ledMerahMenyala) + "</b></p>";
  html += "<a class='tombol on' href='/led1/on'>ON</a>";
  html += "<a class='tombol off' href='/led1/off'>OFF</a>";
  html += "<h2>LED Hijau</h2>";
  html += "<p>Status: <b>" + teksStatus(ledHijauMenyala) + "</b></p>";
  html += "<a class='tombol on' href='/led2/on'>ON</a>";
  html += "<a class='tombol off' href='/led2/off'>OFF</a>";
  html += "</div></body></html>";

  server.send(200, "text/html; charset=UTF-8", html);  // Mengirim halaman ke browser
}

void kembaliKeBeranda() {
  server.sendHeader("Location", "/");  // Menentukan tujuan pengalihan
  server.send(303, "text/plain", ""); // Kode 303 meminta browser membuka halaman utama
}

void ledMerahOn() {
  ledMerahMenyala = true;                    // Memperbarui status LED merah
  digitalWrite(PIN_LED_MERAH, HIGH);         // Memberi logika HIGH pada D1
  kembaliKeBeranda();                        // Mengarahkan browser ke halaman utama
}

void ledMerahOff() {
  ledMerahMenyala = false;                   // Memperbarui status LED merah
  digitalWrite(PIN_LED_MERAH, LOW);          // Memberi logika LOW pada D1
  kembaliKeBeranda();                        // Mengarahkan browser ke halaman utama
}

void ledHijauOn() {
  ledHijauMenyala = true;                    // Memperbarui status LED hijau
  digitalWrite(PIN_LED_HIJAU, HIGH);         // Memberi logika HIGH pada D2
  kembaliKeBeranda();                        // Mengarahkan browser ke halaman utama
}

void ledHijauOff() {
  ledHijauMenyala = false;                   // Memperbarui status LED hijau
  digitalWrite(PIN_LED_HIJAU, LOW);          // Memberi logika LOW pada D2
  kembaliKeBeranda();                        // Mengarahkan browser ke halaman utama
}

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(1000);           // Memberi waktu agar Serial Monitor siap

  pinMode(PIN_LED_MERAH, OUTPUT);  // Mengatur D1 sebagai keluaran
  pinMode(PIN_LED_HIJAU, OUTPUT);  // Mengatur D2 sebagai keluaran
  digitalWrite(PIN_LED_MERAH, LOW);  // Memastikan LED merah mati saat awal
  digitalWrite(PIN_LED_HIJAU, LOW);  // Memastikan LED hijau mati saat awal

  WiFi.mode(WIFI_STA);  // Mengatur ESP8266 sebagai perangkat station
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);  // Mulai menghubungkan ke WiFi
  Serial.print("Menghubungkan ke WiFi");

  int jumlahPercobaan = 0;  // Menghitung waktu menunggu koneksi
  while (WiFi.status() != WL_CONNECTED && jumlahPercobaan < 40) {
    delay(500);             // Menunggu setengah detik
    Serial.print(".");    // Menampilkan tanda proses koneksi
    jumlahPercobaan++;      // Menambah hitungan percobaan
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

  server.on("/", HTTP_GET, kirimBeranda);          // Route halaman utama
  server.on("/led1/on", HTTP_GET, ledMerahOn);     // Route menyalakan LED merah
  server.on("/led1/off", HTTP_GET, ledMerahOff);   // Route mematikan LED merah
  server.on("/led2/on", HTTP_GET, ledHijauOn);     // Route menyalakan LED hijau
  server.on("/led2/off", HTTP_GET, ledHijauOff);   // Route mematikan LED hijau

  server.begin();  // Menjalankan web server
  Serial.println("Web server siap digunakan.");
}

void loop() {
  server.handleClient();  // Memeriksa dan melayani permintaan browser
}
```

### Cara Kerja Program

1. Program mengatur D1 dan D2 sebagai keluaran.
2. Program menghubungkan NodeMCU ke WiFi dalam mode STA.
3. Alamat IP ditampilkan melalui Serial Monitor.
4. Route `/` mengirim halaman utama beserta status kedua LED.
5. Route `/led1/on` dan `/led1/off` mengatur LED merah.
6. Route `/led2/on` dan `/led2/off` mengatur LED hijau.
7. Setiap route kontrol mengubah LED lalu mengirim redirect 303 ke `/`.
8. Fungsi `server.handleClient()` melayani permintaan browser berulang kali.

## 8. Tabel Pengamatan

Isi tabel berikut berdasarkan hasil praktikum.

| No | Perintah dari browser | Keadaan LED merah | Keadaan LED hijau | Status pada halaman web | Keterangan |
|---:|---|---|---|---|---|
| 1 | Halaman pertama kali dibuka |  |  |  |  |
| 2 | LED merah ON |  |  |  |  |
| 3 | LED merah OFF |  |  |  |  |
| 4 | LED hijau ON |  |  |  |  |
| 5 | LED hijau OFF |  |  |  |  |
| 6 | Kedua LED ON |  |  |  |  |
| 7 | Kedua LED OFF |  |  |  |  |

Alamat IP NodeMCU: ........................................................

Jaringan WiFi yang digunakan: ................................................

## 9. Pertanyaan

1. Apa fungsi resistor 220 Ω pada rangkaian LED?
2. Pin NodeMCU apa saja yang digunakan untuk LED merah dan LED hijau?
3. Mengapa komputer atau HP harus terhubung ke WiFi yang sama dengan NodeMCU?
4. Apa yang terjadi pada browser setelah route kontrol LED menjalankan perintahnya?
5. Bagaimana cara mengubah program agar LED hijau justru menyala saat awal, sedangkan LED merah tetap mati? Jelaskan bagian kode yang perlu diubah.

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
| Program gagal dikompilasi karena pustaka tidak ditemukan | Paket board ESP8266 belum dipasang | Pasang `esp8266 by ESP8266 Community` melalui Boards Manager |
| WiFi gagal terhubung | Nama atau sandi salah, atau jaringan hanya memakai 5 GHz | Periksa nama dan sandi, lalu gunakan WiFi 2,4 GHz |
| Halaman tidak dapat dibuka | Alamat IP salah atau perangkat berada di jaringan berbeda | Salin IP dari Serial Monitor dan samakan jaringan browser dengan NodeMCU |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |
| Halaman terbuka, tetapi LED tidak menyala | LED terbalik, kabel longgar, atau sambungan resistor salah | Lepaskan USB, lalu periksa arah LED dan tabel koneksi |
| Tombol ditekan, tetapi halaman menampilkan galat | Alamat route diketik salah | Gunakan tombol pada halaman dan periksa penulisan `/led1/on`, `/led1/off`, `/led2/on`, atau `/led2/off` |
| Status halaman tidak berubah | Browser masih menampilkan halaman lama | Muat ulang halaman dan pastikan redirect kembali ke alamat IP NodeMCU |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 Web Server:
https://randomnerdtutorials.com/esp8266-web-server/
