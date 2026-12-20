# JS07 — PWM: Atur Kecerahan LED lewat Slider Web

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai LED dengan resistor pembatas arus pada NodeMCU.
2. Menjelaskan hubungan duty cycle PWM dengan kecerahan LED.
3. Menghubungkan ESP8266 ke WiFi dalam mode station.
4. Membuat halaman web dengan slider untuk mengatur nilai PWM.
5. Mengamati perubahan nilai PWM melalui halaman web dan Serial Monitor.

## 3. Dasar Teori Singkat

### LED dan GPIO

NodeMCU adalah papan pengembangan berbasis mikrokontroler ESP8266.
Mikrokontroler adalah komputer kecil yang dapat membaca masukan dan mengatur keluaran.

**GPIO** adalah kaki pin yang dapat diatur sebagai masukan atau keluaran.
Nama pin pada papan NodeMCU berbeda dari nomor GPIO pada chip ESP8266.
Pada praktikum ini, pin D1 sama dengan GPIO5 dan digunakan untuk mengatur LED.

LED memiliki anoda berupa kaki panjang dan katoda berupa kaki pendek.
Resistor 220 Ω dipasang seri dengan LED agar arus yang mengalir tidak berlebihan.

> **⚠️ Hati-hati**
>
> Arus maksimum tiap GPIO ESP8266 sekitar 12 mA.
> GPIO ESP8266 tidak tahan tegangan 5 V.
> Gunakan resistor 220 Ω dan jangan menghubungkan LED langsung tanpa resistor.

### PWM dan Duty Cycle

**PWM** adalah singkatan dari *Pulse Width Modulation* atau pengaturan lebar pulsa.
PWM dapat diibaratkan seperti menyalakan dan mematikan lampu sangat cepat.
Mata kita melihat hasil rata-ratanya sebagai tingkat kecerahan, bukan kedipan.

**Duty cycle** adalah perbandingan waktu sinyal menyala terhadap satu periode pulsa.
Duty cycle 0 % berarti LED selalu mati.
Duty cycle 100 % berarti LED mendapat sinyal menyala terus sehingga tampak paling terang.

Pada program ini, nilai PWM ditulis dengan angka 0 sampai 255.
Nilai 0 menghasilkan duty cycle 0 %, sedangkan nilai 255 menghasilkan duty cycle 100 %.
Nilai di antaranya menghasilkan tingkat kecerahan antara mati dan terang penuh.

ESP8266 menghasilkan PWM melalui perangkat lunak.
Semua GPIO dapat digunakan untuk PWM, kecuali D0 atau GPIO16.

### Slider dan Web Server

**Web server** adalah program yang menerima permintaan browser lalu mengirim jawaban.
Web server dapat diibaratkan seperti warung yang melayani pesanan pelanggan.
Pada praktikum ini, NodeMCU menjadi web server dan browser menampilkan slider.

**Slider** adalah penggeser pada halaman web untuk memilih sebuah nilai.
Saat slider digeser, angka pada halaman langsung berubah.
Setelah penggeseran selesai, browser mengirim nilai tersebut ke NodeMCU.

Alamat `/` disebut **route** halaman utama.
Route `/atur` dipakai untuk menerima nilai PWM dari browser.

### WiFi Station dan Alamat IP

Mode **station (STA)** membuat ESP8266 bergabung ke WiFi dari router atau hotspot HP.
ESP8266 hanya mendukung WiFi **2,4 GHz**.
ESP8266 tidak dapat terhubung ke jaringan yang hanya memakai 5 GHz.

**Alamat IP** adalah alamat perangkat di dalam jaringan.
Alamat ini digunakan browser untuk membuka halaman kontrol pada NodeMCU.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama dengan WiFi |
| 2 | LED | 1 | Warna bebas |
| 3 | Resistor 220 Ω | 1 | Pembatas arus LED |
| 4 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 5 | Kabel jumper | Secukupnya | Penghubung antarbagian rangkaian |
| 6 | Kabel USB data | 1 | Pemrograman dan catu daya NodeMCU |
| 7 | Komputer | 1 | Terpasang Arduino IDE |
| 8 | HP atau laptop | 1 | Membuka halaman slider |
| 9 | Router WiFi atau hotspot HP | 1 | Jaringan 2,4 GHz |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS07-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Anoda LED melalui resistor 220 Ω | D1 (GPIO5) | Keluaran PWM |
| 2 | Katoda LED | GND | Kaki pendek LED |

Susunan rangkaian adalah **D1 → resistor 220 Ω → anoda LED → katoda LED → GND**.
Resistor harus terpasang seri dengan LED.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Pastikan arah LED dan sambungan GND sudah benar sebelum memberi catu daya.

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

Pustaka `ESP8266WiFi.h` dan `ESP8266WebServer.h` sudah tersedia dalam paket board ESP8266.
Tidak ada pustaka tambahan yang perlu dipasang.

### B. Merangkai LED

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan LED dan resistor pada breadboard.
3. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
4. Hubungkan kaki resistor lainnya ke anoda LED.
5. Hubungkan katoda LED ke GND.
6. Cocokkan rangkaian dengan gambar dan tabel koneksi.
7. Periksa kembali arah LED sebelum memberi catu daya.

> **💡 Tips**
>
> Sisi datar pada badan LED menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard.
> Gunakan kabel jumper female-to-male bila pin NodeMCU sulit dijangkau.

### C. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi 2,4 GHz yang digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi tersebut.
5. Periksa huruf besar dan kecil pada nama serta kata sandi WiFi.
6. Simpan sketch dengan nama `JS07_PWM_Slider_Web`.

### D. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah pemeriksaan berhasil.
6. Buka Serial Monitor dengan kecepatan **115200 baud**.
7. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### E. Menguji Slider PWM

1. Tunggu sampai Serial Monitor menampilkan alamat IP NodeMCU.
2. Hubungkan HP atau laptop ke WiFi yang sama dengan NodeMCU.
3. Buka browser pada HP atau laptop.
4. Ketik `http://` diikuti alamat IP dari Serial Monitor.
5. Amati keadaan LED saat halaman pertama kali dibuka.
6. Geser slider perlahan dan amati angka nilai serta persentasenya.
7. Lepaskan slider dan amati perubahan kecerahan LED.
8. Uji nilai 0, 64, 128, 192, dan 255.
9. Amati nilai PWM yang ditampilkan pada Serial Monitor.
10. Isi tabel pengamatan berdasarkan hasil pengujian.

> **💡 Tips**
>
> NodeMCU dan perangkat yang membuka browser harus berada pada jaringan yang sama.
> Gunakan alamat IP yang tampil di Serial Monitor, bukan alamat contoh.
> Nonaktifkan data seluler sementara pada HP bila halaman tidak dapat dibuka.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>       // Pustaka untuk koneksi WiFi ESP8266
#include <ESP8266WebServer.h>  // Pustaka untuk membuat web server

const char* NAMA_WIFI = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* PASSWORD_WIFI = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi

const int PIN_LED = D1;  // LED terhubung ke D1 atau GPIO5
int nilaiPWM = 0;        // Nilai awal PWM adalah 0 agar LED mulai dalam keadaan mati

ESP8266WebServer server(80);  // Web server menggunakan port HTTP 80

void kirimBeranda() {
  int persen = (nilaiPWM * 100 + 127) / 255;  // Mengubah nilai 0–255 menjadi persentase

  String html = "<!DOCTYPE html><html lang='id'>";
  html += "<head><meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Slider PWM NodeMCU</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;text-align:center;background:#f4f6f8;}";
  html += ".kartu{background:white;padding:24px;margin:24px auto;max-width:420px;border-radius:12px;}";
  html += "input[type=range]{width:100%;margin:24px 0;}";
  html += ".nilai{font-size:24px;font-weight:bold;color:#175cd3;}";
  html += "</style></head><body>";
  html += "<div class='kartu'><h1>Pengatur Kecerahan LED</h1>";
  html += "<p>Geser slider untuk mengubah nilai PWM.</p>";
  html += "<input id='slider' type='range' min='0' max='255' value='";
  html += String(nilaiPWM);
  html += "' oninput='tampilkanNilai(this.value)' onchange='kirimNilai(this.value)'>";
  html += "<p class='nilai' id='tampilan'>Nilai: " + String(nilaiPWM);
  html += " | " + String(persen) + " %</p>";
  html += "<p id='status'>Siap diatur.</p>";
  html += "</div>";
  html += "<script>";
  html += "function tampilkanNilai(v){";
  html += "let p=Math.round(v*100/255);";
  html += "document.getElementById('tampilan').textContent='Nilai: '+v+' | '+p+' %';";
  html += "}";
  html += "function kirimNilai(v){";
  html += "document.getElementById('status').textContent='Mengirim...';";
  html += "fetch('/atur?nilai='+v).then(function(jawaban){";
  html += "if(!jawaban.ok){throw new Error('Permintaan gagal');}";
  html += "document.getElementById('status').textContent='Nilai PWM tersimpan.';";
  html += "}).catch(function(){";
  html += "document.getElementById('status').textContent='Gagal menghubungi NodeMCU.';";
  html += "});}";
  html += "</script></body></html>";

  server.send(200, "text/html; charset=UTF-8", html);  // Mengirim halaman ke browser
}

void aturPWM() {
  if (!server.hasArg("nilai")) {
    server.send(400, "text/plain", "Argumen nilai tidak ditemukan");
    return;  // Menghentikan fungsi karena nilai tidak tersedia
  }

  int nilaiMasuk = server.arg("nilai").toInt();  // Mengubah teks menjadi bilangan
  nilaiPWM = constrain(nilaiMasuk, 0, 255);      // Membatasi nilai agar tetap 0–255
  analogWrite(PIN_LED, nilaiPWM);                 // Mengatur kecerahan LED

  Serial.print("Nilai PWM: ");
  Serial.print(nilaiPWM);
  Serial.print(" | Duty cycle: ");
  Serial.print((nilaiPWM * 100 + 127) / 255);
  Serial.println(" %");

  server.send(200, "text/plain", "OK");  // Memberi jawaban bahwa perintah berhasil
}

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(1000);           // Memberi waktu agar Serial Monitor siap

  pinMode(PIN_LED, OUTPUT);  // Mengatur D1 sebagai keluaran
  analogWriteRange(255);     // Menetapkan rentang PWM dari 0 sampai 255
  analogWrite(PIN_LED, 0);   // Memastikan LED mati saat awal

  WiFi.mode(WIFI_STA);                 // Mengatur ESP8266 sebagai station
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);  // Mulai menghubungkan ke WiFi
  Serial.print("Menghubungkan ke WiFi");

  int jumlahPercobaan = 0;
  while (WiFi.status() != WL_CONNECTED && jumlahPercobaan < 40) {
    delay(500);          // Menunggu setengah detik
    Serial.print(".");  // Menampilkan tanda proses koneksi
    jumlahPercobaan++;   // Menambah jumlah percobaan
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

  server.on("/", HTTP_GET, kirimBeranda);  // Route untuk membuka halaman utama
  server.on("/atur", HTTP_GET, aturPWM);   // Route untuk menerima nilai slider

  server.begin();  // Menjalankan web server
  Serial.println("Web server siap digunakan.");
}

void loop() {
  server.handleClient();  // Memeriksa dan melayani permintaan browser
}
```

### Cara Kerja Program

1. Program mengatur D1 sebagai keluaran dan menetapkan rentang PWM 0–255.
2. LED dimatikan pada awal program dengan nilai PWM 0.
3. NodeMCU terhubung ke WiFi lalu menampilkan alamat IP pada Serial Monitor.
4. Route `/` mengirim halaman yang berisi slider dan nilai PWM saat ini.
5. Fungsi `tampilkanNilai()` memperbarui angka di layar selama slider digeser.
6. Fungsi `kirimNilai()` mengirim nilai ke route `/atur` setelah penggeseran selesai.
7. Route `/atur` memeriksa argumen, membatasi nilai, lalu menjalankan `analogWrite()`.
8. Nilai yang diterima juga dicetak pada Serial Monitor.

## 8. Tabel Pengamatan

Isi tabel berdasarkan hasil praktikum.

| No | Nilai slider (0–255) | Perkiraan duty cycle | Kecerahan LED yang teramati | Nilai di Serial Monitor |
|---:|---:|---:|---|---:|
| 1 | 0 | 0 % |  |  |
| 2 | 64 | 25 % |  |  |
| 3 | 128 | 50 % |  |  |
| 4 | 192 | 75 % |  |  |
| 5 | 255 | 100 % |  |  |

Alamat IP NodeMCU: ........................................................

Jaringan WiFi yang digunakan: ................................................

## 9. Pertanyaan

1. Apa fungsi resistor 220 Ω pada rangkaian LED?
2. Berapa nilai PWM untuk membuat LED mati dan terang penuh?
3. Mengapa perubahan nilai PWM dapat mengubah kecerahan LED?
4. Apa perbedaan tugas `oninput` dan `onchange` pada slider?
5. Mengapa nilai dari browser perlu dibatasi dengan `constrain()` sebelum digunakan oleh `analogWrite()`?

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
| Pustaka ESP8266 tidak ditemukan saat kompilasi | Paket board ESP8266 belum dipasang | Pasang `esp8266 by ESP8266 Community` melalui Boards Manager |
| WiFi gagal terhubung | Nama atau sandi salah, atau jaringan hanya memakai 5 GHz | Periksa nama dan sandi, lalu gunakan WiFi 2,4 GHz |
| Halaman tidak dapat dibuka | Alamat IP salah atau perangkat berada di jaringan berbeda | Gunakan IP dari Serial Monitor dan samakan jaringan browser dengan NodeMCU |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |
| LED tidak menyala pada semua nilai | LED terbalik, kabel longgar, atau rangkaian belum sesuai | Lepaskan USB, lalu periksa arah LED, resistor, dan koneksi GND |
| Angka berubah tetapi LED tidak berubah | Perintah `fetch()` gagal mencapai NodeMCU | Periksa pesan status halaman, koneksi WiFi, dan nilai pada Serial Monitor |
| Browser menampilkan galat 400 | Route `/atur` dibuka tanpa argumen `nilai` | Gunakan slider atau buka alamat seperti `/atur?nilai=128` |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 NodeMCU Web Server Slider PWM:
https://randomnerdtutorials.com/esp8266-nodemcu-web-server-slider-pwm/
