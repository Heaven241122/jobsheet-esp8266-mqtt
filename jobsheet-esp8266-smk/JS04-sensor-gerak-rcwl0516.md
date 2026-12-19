# JS04 — Sensor Gerak Radar RCWL-0516

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 4 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum ini, siswa diharapkan mampu:

1. Menjelaskan cara kerja dasar sensor gerak radar RCWL-0516.
2. Merangkai modul RCWL-0516 dan LED indikator dengan NodeMCU.
3. Membaca perubahan sinyal digital pada pin OUT sensor.
4. Membuat program yang menyalakan LED saat gerakan terdeteksi.
5. Menguji hasil deteksi dan mengenali penyebab deteksi palsu.

## 3. Dasar Teori Singkat

### 1. Mengenal RCWL-0516

RCWL-0516 adalah modul sensor gerak yang memakai gelombang radio berfrekuensi sekitar 3,2 GHz.

Modul ini memancarkan gelombang radio, lalu menerima pantulannya dari benda di sekitarnya.

Benda yang bergerak menyebabkan perubahan pada gelombang pantul.

Perubahan akibat gerakan ini dikenal sebagai efek Doppler.

Modul mengolah perubahan tersebut untuk menentukan adanya gerakan.

Sensor ini tidak mengambil gambar dan tidak dapat mengenali wajah atau identitas orang.

Sensor hanya memberi tanda bahwa ada gerakan di daerah deteksinya.

### 2. Sinyal keluaran sensor

Pin OUT adalah kaki modul yang mengeluarkan hasil deteksi dalam bentuk sinyal digital.

Sinyal digital hanya memiliki dua keadaan, yaitu LOW dan HIGH.

Saat tidak ada gerakan, OUT berada pada keadaan LOW.

Saat gerakan terdeteksi, OUT berubah menjadi HIGH.

Setelah gerakan terakhir, OUT biasanya tetap HIGH sekitar 2 detik sebelum kembali LOW.

Karena itu, LED masih dapat menyala sebentar walaupun kita sudah berhenti bergerak.

Tegangan logika OUT adalah 3,3 V sehingga aman dihubungkan ke GPIO ESP8266.

GPIO adalah kaki pin mikrokontroler yang dapat diatur sebagai input atau output.

Pada praktikum ini, D6 menjadi input untuk membaca OUT dan D7 menjadi output untuk mengendalikan LED.

### 3. Perbedaan sensor radar dan PIR

PIR adalah sensor gerak yang mendeteksi perubahan pancaran panas dari tubuh makhluk hidup.

Radar RCWL-0516 bekerja dengan pantulan gelombang radio, bukan panas tubuh.

| Perbandingan | RCWL-0516 | PIR |
|---|---|---|
| Dasar deteksi | Pantulan gelombang radio | Perubahan panas inframerah |
| Benda yang dapat dideteksi | Benda bergerak, tidak harus hidup | Terutama manusia dan hewan |
| Menembus penghalang tipis | Dapat menembus plastik atau kayu tipis | Umumnya terhalang penutup |
| Pengaruh logam | Logam dapat memantulkan atau menghalangi gelombang | Tidak bekerja berdasarkan pantulan logam |

Radar dapat mendeteksi gerakan di balik plastik, kayu tipis, atau dinding tipis.

Hasilnya bergantung pada ketebalan dan jenis bahan penghalang.

Jangan menempelkan sensor pada logam karena pantulan gelombang dapat mengganggu deteksi.

### 4. Pengaruh WiFi NodeMCU

NodeMCU juga menggunakan gelombang radio untuk berkomunikasi melalui WiFi.

Radio WiFi yang terlalu dekat dengan RCWL-0516 dapat menyebabkan deteksi palsu.

Deteksi palsu berarti sensor menganggap ada gerakan padahal tidak ada gerakan yang kita maksud.

Pada praktikum ini, radio WiFi dimatikan melalui program karena hanya pembacaan sensor yang dibutuhkan.

Sensor juga perlu diletakkan sekitar 10–20 cm dari antena NodeMCU.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 buah | Papan mikrokontroler |
| 2 | Modul RCWL-0516 | 1 buah | Sensor gerak radar |
| 3 | LED | 1 buah | Warna bebas sebagai indikator |
| 4 | Resistor 220 Ω | 1 buah | Membatasi arus LED |
| 5 | Breadboard | 1 buah | Tempat merangkai tanpa solder |
| 6 | Kabel jumper | Secukupnya | Gunakan jenis yang sesuai dengan pin modul |
| 7 | Kabel USB data | 1 buah | Menghubungkan NodeMCU ke komputer |
| 8 | Komputer | 1 unit | Sudah terpasang Arduino IDE |

> **💡 Tips**
>
> Modul RCWL-0516 sering dijual tanpa pin header.
>
> Jika pin header belum terpasang, mintalah bantuan guru untuk menyoldernya.
>
> Jangan menyolder sambil modul terhubung ke sumber tegangan.

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS04-rangkaian.svg)

### 1. Tabel koneksi pin

| Komponen | Pin komponen | Tujuan pada NodeMCU | Keterangan |
|---|---|---|---|
| RCWL-0516 | VIN | VIN | Sumber sekitar 5 V dari USB |
| RCWL-0516 | GND | GND | Menyamakan titik nol tegangan |
| RCWL-0516 | OUT | D6 (GPIO12) | Sinyal digital hasil deteksi |
| RCWL-0516 | 3V3 | Tidak dihubungkan | Keluaran regulator pada modul |
| RCWL-0516 | CDS | Tidak dihubungkan | Tidak digunakan pada praktikum ini |
| LED + resistor 220 Ω | Anoda LED (melalui resistor 220 Ω) | D7 (GPIO13) | Pembatas arus dan jalur sinyal LED |
| LED | Katoda | GND | Kaki LED yang lebih pendek |

Anoda adalah kaki positif LED yang biasanya lebih panjang.

Katoda adalah kaki negatif LED yang biasanya lebih pendek dan berada di sisi badan LED yang datar.

Resistor 220 Ω dipasang berurutan dengan LED untuk membatasi arus.

> **⚠️ Hati-hati**
>
> Hubungkan VIN modul RCWL-0516 ke VIN NodeMCU, bukan ke pin 3V3 NodeMCU.
>
> Sensor membutuhkan tegangan masukan 4–28 V sehingga tidak dapat diberi daya dari 3V3.
>
> Pin 3V3 pada modul RCWL-0516 adalah keluaran regulator modul.
>
> Jangan menghubungkan pin tersebut ke pin 3V3 NodeMCU.
>
> GPIO ESP8266 tidak tahan tegangan 5 V dan arus maksimumnya sekitar 12 mA per pin.
>
> Gunakan resistor pada LED dan jangan menambahkan buzzer langsung ke GPIO.

### 2. Posisi pemasangan

Letakkan RCWL-0516 sekitar 10–20 cm dari antena NodeMCU.

Arahkan bagian antena sensor ke daerah yang akan diuji.

Jangan meletakkan sensor menempel pada benda logam.

Usahakan kabel tidak menutupi bagian antena pada modul.

## 6. Langkah Kerja

### 1. Menyiapkan Arduino IDE

1. Buka Arduino IDE di komputer.
2. Pilih menu **File > Preferences**.
3. Isi **Additional boards manager URLs** dengan alamat berikut.

   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`

4. Klik **OK** untuk menyimpan pengaturan.
5. Buka **Tools > Board > Boards Manager**.
6. Cari paket **esp8266** dari **ESP8266 Community**.
7. Pasang paket tersebut, lalu tunggu sampai selesai.
8. Pilih **Tools → Board → esp8266 (Arduino IDE 2) / ESP8266 Boards (Arduino IDE 1.8) → NodeMCU 1.0 (ESP-12E Module)**.
9. Hubungkan NodeMCU ke komputer menggunakan kabel USB data.
10. Pilih port NodeMCU melalui menu **Tools > Port**.

Library tambahan tidak diperlukan pada praktikum ini.

File `ESP8266WiFi.h` sudah tersedia saat paket board ESP8266 dipasang.

Library tersebut digunakan untuk mematikan radio WiFi NodeMCU.

> **💡 Tips**
>
> Jika port tidak muncul, periksa apakah kabel USB mendukung transfer data.
>
> Pasang driver USB CH340 atau CP2102 sesuai chip USB yang terdapat pada NodeMCU.
>
> Jika masih ragu, tunjukkan bagian chip USB NodeMCU kepada guru.

### 2. Merangkai komponen

1. Cabut kabel USB agar NodeMCU tidak mendapat daya.
2. Pasang LED dan resistor 220 Ω pada breadboard, lalu letakkan NodeMCU dan komponen pada tempat yang tidak mudah bergeser.
3. Hubungkan VIN modul RCWL-0516 ke VIN NodeMCU.
4. Hubungkan GND modul RCWL-0516 ke GND NodeMCU.
5. Hubungkan OUT modul RCWL-0516 ke D6 atau GPIO12.
6. Biarkan pin 3V3 dan CDS pada modul tidak terhubung.
7. Hubungkan D7 atau GPIO13 ke salah satu kaki resistor 220 Ω.
8. Hubungkan kaki resistor yang lain ke anoda LED.
9. Hubungkan katoda LED ke GND NodeMCU.
10. Periksa kembali semua sambungan berdasarkan tabel koneksi.
11. Letakkan sensor sekitar 10–20 cm dari antena NodeMCU.
12. Pastikan sensor tidak menempel pada logam.

### 3. Menulis kode program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Baca komentar pada kode untuk memahami fungsi setiap bagian.
4. Simpan sketch dengan nama `JS04_RCWL0516`.

### 4. Mengunggah program

1. Hubungkan kabel USB ke NodeMCU dan komputer.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik tombol **Verify** untuk memeriksa kode.
5. Klik tombol **Upload** setelah tidak ada pesan kesalahan.
6. Tunggu sampai muncul keterangan bahwa unggahan selesai.
7. Buka **Tools > Serial Monitor**.
8. Atur kecepatan Serial Monitor menjadi **115200 baud**.
9. Tekan tombol **RST** jika pesan awal belum muncul di Serial Monitor.

### 5. Menguji rangkaian

1. Diam sejenak dan jauhkan tangan dari sensor selama beberapa detik.
2. Amati pesan awal pada Serial Monitor dan keadaan LED.
3. Gerakkan tangan di depan sensor tanpa menyentuh modul.
4. Amati pesan `Gerakan terdeteksi!` dan LED yang menyala.
5. Hentikan gerakan dan tunggu sekitar 2 detik.
6. Amati pesan `Gerakan berhenti` dan LED yang padam.
7. Ulangi gerakan beberapa kali dari arah yang berbeda.
8. Uji sensor dari balik plastik atau kayu tipis dengan pengawasan guru.
9. Isi tabel pengamatan berdasarkan hasil yang benar-benar terlihat.

> **💡 Tips**
>
> Pesan hanya muncul ketika keadaan OUT berubah.
>
> Serial Monitor memang tidak mencetak pesan terus-menerus selama keadaan sensor tetap sama.
>
> Jika OUT masih HIGH setelah kita berhenti bergerak, tunggu sekitar 2 detik.
>
> Saat baru menyala, sensor kadang bernilai HIGH selama ±2 detik sehingga pesan pertama bisa `Gerakan berhenti`. Hal ini normal.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>  // Library bawaan untuk mengatur radio WiFi ESP8266

const int PIN_SENSOR = D6;  // OUT sensor masuk ke D6 atau GPIO12
const int PIN_LED = D7;     // LED indikator terhubung ke D7 atau GPIO13

int statusSebelumnya = LOW;  // Menyimpan keadaan OUT pada pemeriksaan sebelumnya

void setup() {
  Serial.begin(115200);  // Menyiapkan komunikasi dengan Serial Monitor
  delay(500);            // Memberi waktu Serial Monitor siap

  WiFi.mode(WIFI_OFF);      // Mematikan mode WiFi agar tidak mengganggu sensor
  WiFi.forceSleepBegin();   // Menidurkan radio WiFi NodeMCU
  delay(1);                 // Memberi waktu singkat untuk proses mematikan radio

  pinMode(PIN_SENSOR, INPUT);   // Mengatur D6 sebagai input sinyal sensor
  pinMode(PIN_LED, OUTPUT);     // Mengatur D7 sebagai output menuju LED
  digitalWrite(PIN_LED, LOW);   // Memastikan LED mati pada awal program

  statusSebelumnya = digitalRead(PIN_SENSOR);  // Membaca keadaan awal OUT
  digitalWrite(PIN_LED, statusSebelumnya);     // Menyamakan LED dengan keadaan awal

  Serial.println();                       // Membuat baris kosong agar mudah dibaca
  Serial.println("Uji sensor RCWL-0516"); // Menampilkan judul pengujian
  Serial.println("Gerakkan tangan di depan sensor.");
}

void loop() {
  int statusSekarang = digitalRead(PIN_SENSOR);  // Membaca keadaan OUT terbaru

  if (statusSekarang != statusSebelumnya) {  // Memeriksa apakah keadaan berubah
    if (statusSekarang == HIGH) {            // Perubahan dari LOW ke HIGH
      Serial.println("Gerakan terdeteksi!");
      digitalWrite(PIN_LED, HIGH);           // Menyalakan LED indikator
    } else {                                 // Perubahan dari HIGH ke LOW
      Serial.println("Gerakan berhenti");
      digitalWrite(PIN_LED, LOW);            // Mematikan LED indikator
    }

    statusSebelumnya = statusSekarang;  // Menyimpan keadaan terbaru
  }

  delay(20);  // Jeda singkat agar pembacaan tidak terlalu rapat
}
```

### Penjelasan bagian penting program

`WiFi.mode(WIFI_OFF)` dan `WiFi.forceSleepBegin()` mematikan radio WiFi yang tidak diperlukan.

ESP8266 dapat menyimpan setelan WiFi dari program sebelumnya di memori flash.

Akibatnya, radio dapat menyala saat NodeMCU baru dinyalakan walaupun program ini tidak memakai WiFi.

Kedua perintah di atas membantu mengurangi deteksi palsu akibat radio tersebut.

Variabel `statusSebelumnya` menyimpan hasil baca sebelumnya.

Program membandingkannya dengan `statusSekarang` untuk mengenali perubahan LOW ke HIGH atau HIGH ke LOW.

Cara ini disebut deteksi perubahan keadaan.

Tanpa perbandingan tersebut, pesan yang sama akan tercetak berulang-ulang selama OUT tidak berubah.

## 8. Tabel Pengamatan

Isi kolom hasil berdasarkan pengamatan selama praktikum.

| No | Kegiatan pengujian | Pesan pada Serial Monitor | Keadaan LED | Hasil dan catatan |
|---:|---|---|---|---|
| 1 | Tidak ada gerakan selama beberapa detik |  |  |  |
| 2 | Tangan digerakkan di depan sensor |  |  |  |
| 3 | Gerakan dihentikan selama lebih dari 2 detik |  |  |  |
| 4 | Tangan digerakkan dari sisi lain sensor |  |  |  |
| 5 | Gerakan dilakukan di balik plastik atau kayu tipis |  |  |  |

Jarak gerakan terhadap sensor saat pengujian: ........................ cm.

Bahan penghalang yang digunakan: ........................................................

Kondisi di sekitar sensor: ....................................................................

## 9. Pertanyaan

1. Berapa keadaan logika pin OUT saat gerakan terdeteksi?
2. Apa fungsi resistor 220 Ω yang dipasang berurutan dengan LED?
3. Mengapa VIN modul RCWL-0516 tidak boleh dihubungkan ke pin 3V3 NodeMCU?
4. Mengapa program membandingkan `statusSekarang` dengan `statusSebelumnya`?
5. Sebuah RCWL-0516 dipasang menempel pada kotak logam dan radio WiFi NodeMCU tetap aktif di dekatnya. Jelaskan dua gangguan yang mungkin terjadi serta cara memperbaikinya.

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan praktikum dan hasil pengamatanmu.

........................................................................................................................

........................................................................................................................

........................................................................................................................

........................................................................................................................

........................................................................................................................

## 11. Troubleshooting

Gunakan tabel berikut jika rangkaian belum bekerja sesuai harapan.

| Masalah | Kemungkinan penyebab | Solusi |
|---|---|---|
| Sensor tidak pernah mendeteksi gerakan | VIN sensor dihubungkan ke 3V3 NodeMCU | Matikan daya, lalu pindahkan sambungan VIN sensor ke VIN NodeMCU |
| LED tidak menyala, tetapi pesan deteksi muncul | Anoda dan katoda LED terbalik | Matikan daya, lalu periksa dan betulkan arah pemasangan LED |
| LED menyala terus tanpa pesan perubahan baru | OUT tetap HIGH sekitar 2 detik atau masih ada gerakan | Berhenti bergerak, tunggu, lalu amati perubahan pesan |
| Deteksi sering muncul tanpa gerakan yang jelas | Sensor terlalu dekat dengan antena NodeMCU | Matikan WiFi melalui kode dan jauhkan sensor sekitar 10–20 cm dari antena |
| Hasil deteksi tidak stabil di dekat benda logam | Gelombang radar terpantul atau terhalang logam | Pindahkan sensor ke tempat yang tidak menempel atau berdekatan dengan logam |
| Serial Monitor kosong atau tulisannya tidak terbaca | Kecepatan baud tidak sesuai atau port salah | Pilih 115200 baud dan pastikan port NodeMCU sudah benar |
| Program tidak dapat diunggah | Board, port, driver, atau kabel USB bermasalah | Pilih NodeMCU 1.0, periksa port, pasang driver CH340/CP2102, dan gunakan kabel USB data |
| Sambungan modul longgar | Modul belum memiliki pin header atau kabel kurang pas | Matikan daya dan mintalah guru memeriksa pin header serta sambungan kabel |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 NodeMCU with RCWL-0516 Microwave Radar Proximity Sensor:

https://randomnerdtutorials.com/esp8266-nodemcu-rcwl-0516-arduino/
