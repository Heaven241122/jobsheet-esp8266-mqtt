# JS05 — Input Digital: Tombol dan LED

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai push button dan LED pada NodeMCU dengan benar.
2. Membaca kondisi tombol menggunakan masukan digital dan pull-up internal.
3. Menjelaskan mengapa tombol yang ditekan menghasilkan logika `LOW`.
4. Mengendalikan LED secara langsung dan dengan mode toggle.
5. Menerapkan deteksi tepi dan debounce untuk membaca satu kali penekanan tombol.

## 3. Dasar Teori Singkat

### Masukan dan Keluaran Digital

Sinyal digital hanya memiliki dua keadaan, yaitu `HIGH` dan `LOW`.
Keadaan tersebut dapat dibayangkan seperti saklar lampu yang hanya memiliki posisi hidup dan mati.

**GPIO** adalah kaki pin yang dapat diatur sebagai masukan atau keluaran.
Pada praktikum ini, D5 menjadi masukan untuk membaca tombol dan D1 menjadi keluaran untuk mengendalikan LED.

| Nama pin NodeMCU | Nomor GPIO ESP8266 | Fungsi pada praktikum |
|---|---:|---|
| D5 | GPIO14 | Masukan tombol |
| D1 | GPIO5 | Keluaran LED |

Push button adalah tombol yang menghubungkan kontak saat ditekan.
Saat dilepas, kontak kembali terbuka.
Tombol tactile empat kaki memiliki dua pasang kaki yang masing-masing sudah terhubung di dalam tombol.

LED adalah dioda yang mengeluarkan cahaya saat dialiri arus dengan arah yang benar.
Kaki panjang LED disebut **anoda**, sedangkan kaki pendek disebut **katoda**.
Resistor 220 Ω dipasang seri dengan LED untuk membatasi arus.

> **⚠️ Hati-hati**
>
> Arus maksimum tiap GPIO ESP8266 sekitar 12 mA.
> GPIO ESP8266 juga tidak tahan tegangan 5 V.
> Gunakan resistor 220 Ω pada LED dan jangan hubungkan GPIO ke sumber 5 V.

### Pull-up Internal dan Logika Terbalik

**Pull-up** adalah hubungan ke tegangan positif yang menjaga masukan tetap berada pada logika `HIGH` saat tombol tidak ditekan.
ESP8266 memiliki pull-up internal sehingga kita tidak perlu memasang resistor pull-down atau pull-up tambahan.

Pengaturan `INPUT_PULLUP` membuat kondisi tombol sebagai berikut:

| Kondisi tombol | Hubungan D5 dengan GND | Hasil `digitalRead()` |
|---|---|---|
| Tidak ditekan | Terputus | `HIGH` |
| Ditekan | Terhubung | `LOW` |

Keadaan ini disebut **logika terbalik** karena menekan tombol justru menghasilkan `LOW`.
Bayangkan pintu yang biasanya tertutup, lalu terbuka saat didorong.
Keadaan berubah karena ada tindakan, bukan karena nilainya harus selalu `HIGH`.

### Toggle, Deteksi Tepi, dan Bouncing

**Toggle** berarti mengubah keadaan setiap tombol ditekan.
Satu kali tekan menyalakan LED, tekan berikutnya mematikannya, dan seterusnya.

**Deteksi tepi** adalah cara mendeteksi saat suatu sinyal berubah.
Program B menunggu perubahan dari `HIGH` ke `LOW`, yaitu saat tombol mulai ditekan.
Dengan cara ini, LED tidak berubah berulang kali ketika tombol ditahan.

Kontak logam di dalam tombol dapat memantul sangat cepat saat ditekan atau dilepas.
Peristiwa ini disebut **bouncing**, seperti bola yang memantul beberapa kali sebelum diam.
Akibatnya, satu kali tekan dapat terbaca sebagai beberapa perubahan singkat.

**Debounce** adalah cara menyaring pantulan tersebut.
Program B menunggu selama 50 ms sampai bacaan stabil sebelum menerima perubahan sebagai penekanan yang sah.
Fungsi `millis()` memberikan waktu sejak NodeMCU menyala dalam satuan milidetik.
Pemakaian `millis()` membuat pemeriksaan waktu tidak menghentikan seluruh program seperti `delay()`.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama |
| 2 | Push button tactile 4 kaki | 1 | Masukan digital |
| 3 | LED | 1 | Indikator keluaran |
| 4 | Resistor 220 Ω | 1 | Pembatas arus LED |
| 5 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 6 | Kabel jumper | Secukupnya | Penghubung rangkaian |
| 7 | Kabel USB data | 1 | Pemrograman dan catu daya |
| 8 | Komputer | 1 | Terpasang Arduino IDE |

Praktikum ini tidak memerlukan resistor pull-down.
Praktikum ini juga tidak memerlukan pustaka tambahan atau koneksi WiFi.

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS05-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Salah satu sisi tombol | D5 (GPIO14) | Masukan dengan pull-up internal |
| 2 | Sisi tombol yang berseberangan secara diagonal | GND | Tombol ditekan menghubungkan D5 ke GND |
| 3 | Anoda LED melalui resistor 220 Ω | D1 (GPIO5) | Keluaran LED |
| 4 | Katoda LED | GND | Kaki pendek LED |

Pasang tombol **melintasi celah tengah breadboard**.
Dua kaki pada sisi yang sama berada di jalur breadboard yang berbeda karena adanya celah tersebut.
Pilih dua kaki yang berseberangan secara diagonal untuk dihubungkan ke D5 dan GND.
Sepasang kaki diagonal pasti terputus saat tombol dilepas dan tersambung saat ditekan.

Susunan LED adalah **D1 → resistor 220 Ω → anoda LED → katoda LED → GND**.
Jangan menggunakan D3, D4, atau D8 untuk tombol karena ketiganya merupakan pin khusus saat NodeMCU boot.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Pastikan LED terpasang seri dengan resistor.
> Jangan menghubungkan D5 ke 5 V.

> **💡 Tips**
>
> Jika arah kaki tombol membingungkan, gunakan multimeter pada mode kontinuitas.
> Dua kaki diagonal hanya berbunyi saat tombol ditekan.
> Jika tidak ada multimeter, pemasangan melintasi celah tengah dan pemilihan kaki diagonal adalah cara paling aman.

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

**Baud** adalah kecepatan pengiriman data serial.
Kecepatan Serial Monitor harus sama dengan nilai `Serial.begin()` pada program.

### B. Merangkai Tombol dan LED

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan push button melintasi celah tengah breadboard.
3. Hubungkan satu kaki tombol ke D5.
4. Hubungkan kaki yang berseberangan secara diagonal ke GND.
5. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
6. Hubungkan kaki resistor lainnya ke anoda LED.
7. Hubungkan katoda LED ke GND.
8. Cocokkan rangkaian dengan gambar dan tabel koneksi.
9. Periksa kembali arah LED dan posisi kaki tombol.

> **💡 Tips**
>
> Kaki panjang LED adalah anoda dan kaki pendek adalah katoda.
> Sisi badan LED yang datar juga menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard; gunakan kabel jumper female-to-male dari pin NodeMCU ke breadboard.

### C. Mengunggah dan Menguji Program A

1. Buat sketch baru di Arduino IDE.
2. Salin **Program A** pada bagian 7.
3. Simpan sketch dengan nama `JS05_Program_A`.
4. Pastikan board **NodeMCU 1.0 (ESP-12E Module)** dan port yang benar sudah dipilih.
5. Klik **Verify** untuk memeriksa program.
6. Klik **Upload** setelah pemeriksaan berhasil.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.
8. Tekan tombol dan tahan selama satu detik.
9. Amati LED selama tombol ditekan.
10. Lepaskan tombol dan amati LED kembali.
11. Catat hasilnya pada tabel pengamatan.

### D. Mengunggah dan Menguji Program B

1. Buat sketch baru di Arduino IDE.
2. Salin **Program B** pada bagian 7.
3. Simpan sketch dengan nama `JS05_Program_B`.
4. Klik **Verify**, lalu klik **Upload**.
5. Buka Serial Monitor dengan kecepatan **115200 baud**.
6. Tekan dan lepaskan tombol satu kali.
7. Amati perubahan LED dan jumlah penekanan pada Serial Monitor.
8. Tekan dan lepaskan tombol sekali lagi.
9. Pastikan LED berubah ke keadaan sebaliknya.
10. Tahan tombol selama dua detik, lalu lepaskan.
11. Pastikan satu kali tahan hanya menambah satu hitungan.
12. Ulangi penekanan hingga lima kali dan catat hasilnya.

> **💡 Tips**
>
> Program A dan Program B dijalankan satu per satu, bukan digabung dalam satu sketch.
> Jika pesan awal tidak terlihat, tekan tombol **RST** pada NodeMCU saat Serial Monitor sudah terbuka.

## 7. Kode Program Lengkap

### Program A — Tekan untuk Menyalakan, Lepas untuk Mematikan

```cpp
const int PIN_TOMBOL = D5;  // Tombol dihubungkan antara D5 dan GND
const int PIN_LED = D1;     // LED dihubungkan ke D1 melalui resistor

void setup() {
  Serial.begin(115200);                 // Memulai komunikasi serial
  delay(500);                           // Memberi waktu agar Serial Monitor siap
  pinMode(PIN_TOMBOL, INPUT_PULLUP);   // Mengaktifkan pull-up internal
  pinMode(PIN_LED, OUTPUT);             // Mengatur D1 sebagai keluaran
  digitalWrite(PIN_LED, LOW);           // Memastikan LED mati saat awal
  Serial.println("Program A siap. Tekan tombol untuk menyalakan LED.");
}

void loop() {
  int kondisiTombol = digitalRead(PIN_TOMBOL);  // Membaca kondisi tombol

  if (kondisiTombol == LOW) {   // Tombol ditekan menghubungkan D5 ke GND
    digitalWrite(PIN_LED, HIGH);  // Menyalakan LED
  } else {                        // Tombol dilepas membuat D5 kembali HIGH
    digitalWrite(PIN_LED, LOW);   // Mematikan LED
  }
}
```

Program A membaca tombol terus-menerus.
LED mengikuti kondisi tombol saat itu sehingga langsung mati ketika tombol dilepas.

### Program B — Toggle dengan Deteksi Tepi dan Debounce

```cpp
const int PIN_TOMBOL = D5;  // Tombol dihubungkan antara D5 dan GND
const int PIN_LED = D1;     // LED dihubungkan ke D1 melalui resistor

const unsigned long WAKTU_DEBOUNCE = 50;  // Waktu stabil yang dipersyaratkan: 50 ms

bool ledMenyala = false;          // Menyimpan keadaan LED saat toggle
int bacaanStabil = HIGH;           // Bacaan tombol terakhir yang sudah stabil
int bacaanTerakhir = HIGH;         // Bacaan tombol pada pemeriksaan sebelumnya
unsigned long waktuBerubah = 0;    // Waktu saat bacaan mulai berubah
unsigned long jumlahTekan = 0;     // Menghitung penekanan yang sudah diterima

void setup() {
  Serial.begin(115200);                 // Memulai komunikasi serial
  delay(500);                           // Memberi waktu agar Serial Monitor siap
  pinMode(PIN_TOMBOL, INPUT_PULLUP);   // Mengaktifkan pull-up internal
  pinMode(PIN_LED, OUTPUT);             // Mengatur D1 sebagai keluaran
  digitalWrite(PIN_LED, LOW);           // LED mati pada keadaan awal
  Serial.println("Program B siap. Tekan tombol untuk mengubah LED.");
}

void loop() {
  int bacaanSekarang = digitalRead(PIN_TOMBOL);  // Membaca tombol saat ini

  if (bacaanSekarang != bacaanTerakhir) {
    waktuBerubah = millis();               // Mencatat awal perubahan bacaan
    bacaanTerakhir = bacaanSekarang;       // Menyimpan bacaan untuk pemeriksaan berikutnya
  }

  if ((millis() - waktuBerubah >= WAKTU_DEBOUNCE) &&
      (bacaanSekarang != bacaanStabil)) {
    bacaanStabil = bacaanSekarang;         // Menerima bacaan setelah stabil 50 ms

    if (bacaanStabil == LOW) {            // Hanya tepi HIGH ke LOW yang dihitung
      ledMenyala = !ledMenyala;            // Membalik keadaan LED
      digitalWrite(PIN_LED, ledMenyala);   // Menerapkan keadaan baru ke LED
      jumlahTekan++;                       // Menambah satu untuk setiap penekanan

      Serial.print("Penekanan ke-");       // Menampilkan nomor penekanan
      Serial.print(jumlahTekan);
      Serial.print(" | LED: ");
      Serial.println(ledMenyala ? "MENYALA" : "MATI");
    }
  }
}
```

Cara kerja Program B:

1. Setiap perubahan bacaan memulai pencatatan waktu baru.
2. Perubahan yang belum stabil selama 50 ms dianggap bouncing dan belum diproses.
3. Bacaan stabil `LOW` menunjukkan tepi penekanan dari `HIGH` ke `LOW`.
4. Operator `!` membalik nilai `true` menjadi `false` atau sebaliknya.
5. Saat tombol ditahan, tidak ada tepi baru sehingga hitungan tidak bertambah lagi.

## 8. Tabel Pengamatan

Isi tabel berdasarkan hasil praktikum.

### Program A

| No | Tindakan | Bacaan tombol yang diharapkan | Keadaan LED | Sesuai/tidak sesuai |
|---:|---|---|---|---|
| 1 | Tombol tidak ditekan | HIGH |  |  |
| 2 | Tombol ditekan dan ditahan | LOW |  |  |
| 3 | Tombol dilepas kembali | HIGH |  |  |

### Program B

| No | Tindakan | Keadaan LED | Jumlah pada Serial Monitor | Sesuai/tidak sesuai |
|---:|---|---|---:|---|
| 1 | Keadaan awal |  |  |  |
| 2 | Tekan dan lepas pertama |  |  |  |
| 3 | Tekan dan lepas kedua |  |  |  |
| 4 | Tekan dan tahan 2 detik, lalu lepas |  |  |  |
| 5 | Tekan dan lepas keempat |  |  |  |
| 6 | Tekan dan lepas kelima |  |  |  |

Catatan hasil pengamatan:

................................................................................

................................................................................

## 9. Pertanyaan

1. Mengapa rangkaian tombol pada praktikum ini tidak memerlukan resistor pull-down?
2. Apa hasil `digitalRead(PIN_TOMBOL)` saat tombol ditekan? Jelaskan alasannya.
3. Apa perbedaan cara kerja Program A dan Program B?
4. Mengapa Program B hanya memproses perubahan menuju `LOW`, bukan setiap kondisi `LOW` yang terbaca?
5. Jika satu kali tekan terkadang menambah dua hitungan, bagian program apa yang perlu diperiksa dan bagaimana cara memperbaikinya?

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
| Program gagal dikompilasi | Board yang dipilih bukan NodeMCU atau paket ESP8266 belum terpasang | Pasang paket ESP8266 dan pilih NodeMCU 1.0 (ESP-12E Module) |
| Tombol selalu terbaca ditekan | Kaki tombol yang dipakai selalu terhubung di dalam tombol | Lepaskan USB, lalu gunakan sepasang kaki diagonal dan periksa kabel GND |
| Tombol tidak memengaruhi LED | Tombol salah posisi atau kabel D5 longgar | Pasang tombol melintasi celah breadboard dan periksa koneksi D5 |
| LED tidak pernah menyala | LED terbalik atau resistor tidak terhubung seri | Periksa anoda, katoda, resistor 220 Ω, dan koneksi D1 |
| Satu kali tekan menambah banyak hitungan | Program A masih berjalan atau debounce belum diterapkan dengan benar | Unggah Program B lengkap dan pastikan waktu debounce 50 ms |
| LED berubah saat tombol ditahan | Deteksi tepi tidak bekerja karena bagian kode terlewat | Pastikan perubahan LED hanya berada dalam kondisi `bacaanStabil == LOW` |
| Serial Monitor tidak menampilkan pesan | Baud salah atau sketch Program A sedang berjalan | Pilih 115200 baud dan gunakan Program B untuk melihat jumlah penekanan |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 NodeMCU Digital Inputs and Outputs:
https://randomnerdtutorials.com/esp8266-nodemcu-digital-inputs-outputs-arduino/
