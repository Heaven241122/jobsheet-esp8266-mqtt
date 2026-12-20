# JS06 — Input Analog: Potensiometer pada A0

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai potensiometer sebagai pembagi tegangan pada NodeMCU.
2. Membaca nilai analog melalui pin A0 dengan resolusi 10 bit.
3. Menghitung perkiraan tegangan dan persentase posisi potensiometer.
4. Mengurangi perubahan bacaan kecil menggunakan rata-rata 10 sampel.
5. Mengendalikan LED berdasarkan nilai posisi potensiometer.

## 3. Dasar Teori Singkat

### Sinyal Digital dan Analog

Sinyal digital hanya memiliki dua keadaan, misalnya hidup dan mati.
Sinyal ini seperti saklar lampu yang hanya dapat ditekan pada dua posisi.

Sinyal analog memiliki banyak nilai dalam suatu rentang.
Sinyal ini seperti keran air yang dapat dibuka sedikit, setengah, atau penuh.
Putaran potensiometer mengubah tegangan secara bertahap sehingga dapat dibaca sebagai masukan analog.

### Potensiometer

**Potensiometer** adalah resistor yang nilai hambatannya dapat diubah dengan memutar poros.
Komponen ini memiliki tiga kaki.
Dua kaki luar dihubungkan ke ujung hambatan tetap, sedangkan kaki tengah disebut **wiper**.

Wiper adalah kontak yang bergerak mengikuti putaran poros.
Pada praktikum ini, potensiometer bekerja sebagai **pembagi tegangan**, yaitu rangkaian yang menghasilkan sebagian tegangan dari tegangan masukannya.
Kaki luar dihubungkan ke 3V3 dan GND, sedangkan wiper mengirim tegangan antara 0 V sampai sekitar 3,3 V ke A0.

Potensiometer yang digunakan bernilai 10 kΩ dan bertipe linear B10K.
Linear berarti perubahan hambatannya mengikuti putaran secara sebanding.
Kedua kaki luar boleh ditukar, tetapi arah kenaikan nilai saat diputar juga akan terbalik.

### ADC pada NodeMCU

**ADC (Analog-to-Digital Converter)** adalah bagian mikrokontroler yang mengubah tegangan analog menjadi angka digital.
ESP8266 hanya memiliki satu pin masukan analog, yaitu **A0**.

ADC ESP8266 memiliki resolusi **10 bit**.
Resolusi adalah tingkat kerincian pengukuran dalam bentuk angka.
Dengan 10 bit, hasil pembacaan `analogRead()` berada pada rentang 0–1023.
Pada ESP8266 Arduino Core, pembacaan kadang dapat mencapai 1024 saat ADC jenuh di ujung atas.
Program membatasi nilai tersebut ke 1023 dengan `constrain()` sebelum menghitung tegangan dan persentase.
Nilai 0 menunjukkan tegangan sekitar 0 V, sedangkan 1023 menunjukkan tegangan sekitar batas maksimum.

Chip ESP8266 sebenarnya hanya menerima tegangan 0–1 V pada masukan ADC-nya.
Namun, papan NodeMCU memiliki pembagi tegangan sehingga pin **A0 pada NodeMCU** dapat menerima 0–3,3 V.
Pembagi pada papan menurunkan tegangan tersebut sebelum sampai ke chip.

> **⚠️ Hati-hati**
>
> Jangan berikan tegangan lebih dari 3,3 V pada pin A0 NodeMCU.
> Jangan menghubungkan A0 ke 5 V atau VIN.
> GPIO ESP8266 juga tidak tahan 5 V dan arus maksimum tiap GPIO sekitar 12 mA.
> Lepaskan USB sebelum merangkai atau mengubah kabel.

Perkiraan tegangan pada A0 dihitung dengan rumus:

```text
Tegangan = nilai ADC × 3,3 / 1023
```

Angka 3,3 V adalah acuan ideal untuk perhitungan pada praktikum.
Hasil pengukuran dapat sedikit berbeda karena toleransi komponen dan catu daya.

### Rata-rata Pembacaan dan Batas LED

Bacaan ADC ESP8266 dapat sedikit bergetar walaupun posisi potensiometer tidak berubah.
Program mengambil 10 sampel lalu menghitung rata-ratanya agar angka yang tampil lebih stabil.

**Rata-rata** diperoleh dengan menjumlahkan seluruh sampel, lalu membaginya dengan jumlah sampel.
Program juga mengubah nilai 0–1023 menjadi posisi 0–100 % menggunakan fungsi `map()`.

LED menggunakan batas posisi 50 %:

- Posisi lebih dari 50 %: LED menyala.
- Posisi 50 % atau kurang: LED mati.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama |
| 2 | Potensiometer 10 kΩ linear | 1 | Tipe B10K sebagai pembagi tegangan |
| 3 | LED | 1 | Indikator posisi di atas 50 % |
| 4 | Resistor 220 Ω | 1 | Pembatas arus LED |
| 5 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 6 | Kabel jumper | Secukupnya | Penghubung rangkaian |
| 7 | Kabel USB data | 1 | Pemrograman dan catu daya |
| 8 | Komputer | 1 | Terpasang Arduino IDE |

Praktikum ini tidak memerlukan pustaka tambahan atau koneksi WiFi.

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS06-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Kaki luar pertama potensiometer | 3V3 | Salah satu ujung hambatan |
| 2 | Kaki luar kedua potensiometer | GND | Ujung hambatan lainnya |
| 3 | Kaki tengah (wiper) potensiometer | A0 | Masukan analog |
| 4 | Anoda LED melalui resistor 220 Ω | D1 (GPIO5) | Keluaran indikator |
| 5 | Katoda LED | GND | Kaki pendek LED |

Susunan LED adalah **D1 → resistor 220 Ω → anoda LED → katoda LED → GND**.
Pastikan kaki tengah potensiometer benar-benar terhubung ke A0.
Jika kaki luar tertukar, rangkaian tetap dapat bekerja, tetapi arah putaran untuk menaikkan nilai menjadi terbalik.

> **⚠️ Hati-hati**
>
> Gunakan hanya **3V3**, bukan VIN atau 5 V, pada kaki luar potensiometer.
> Kesalahan ini dapat mengirim tegangan berlebih ke A0.
> Pastikan resistor 220 Ω terpasang seri dengan LED.

> **💡 Tips**
>
> Jika potensiometer memiliki tiga kaki sejajar, kaki tengah biasanya adalah wiper.
> Periksa badan komponen untuk memastikan tulisan `B103` atau `B10K`, yang menunjukkan nilai 10 kΩ.
> Jika kaki sudah dipotong atau susunannya berbeda, lihat datasheet komponen.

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

### B. Merangkai Potensiometer dan LED

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan potensiometer pada breadboard.
3. Hubungkan satu kaki luar potensiometer ke 3V3.
4. Hubungkan kaki luar lainnya ke GND.
5. Hubungkan kaki tengah atau wiper ke A0.
6. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
7. Hubungkan kaki resistor lainnya ke anoda LED.
8. Hubungkan katoda LED ke GND.
9. Cocokkan rangkaian dengan gambar dan tabel koneksi.
10. Periksa kembali bahwa tidak ada kabel dari potensiometer menuju 5 V atau VIN.

> **💡 Tips**
>
> Kaki panjang LED adalah anoda dan kaki pendek adalah katoda.
> Sisi badan LED yang datar juga menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard; gunakan kabel jumper female-to-male dari pin NodeMCU ke breadboard.

### C. Menulis dan Mengunggah Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Simpan sketch dengan nama `JS06_Potensiometer_ADC`.
4. Pastikan board **NodeMCU 1.0 (ESP-12E Module)** sudah dipilih.
5. Pastikan port NodeMCU sudah dipilih.
6. Klik **Verify** untuk memeriksa kesalahan program.
7. Klik **Upload** setelah pemeriksaan berhasil.
8. Tunggu sampai proses unggah selesai.
9. Buka Serial Monitor dengan kecepatan **115200 baud**.

### D. Menguji Pembacaan ADC

1. Putar poros potensiometer perlahan ke salah satu ujung.
2. Amati nilai ADC, tegangan, dan persentase posisi pada Serial Monitor.
3. Putar poros perlahan ke ujung sebaliknya.
4. Catat nilai terkecil dan terbesar yang muncul.
5. Atur posisi hingga nilainya mendekati 25 %.
6. Amati keadaan LED dan catat hasilnya.
7. Atur posisi hingga mendekati 50 %.
8. Naikkan sedikit sampai posisi lebih dari 50 %.
9. Amati saat LED berubah dari mati menjadi menyala.
10. Atur posisi hingga mendekati 75 % dan 100 %, lalu catat hasilnya.
11. Tahan poros pada satu posisi dan amati perubahan kecil pada nilai ADC.

Contoh tampilan Serial Monitor:

```text
ADC: 512 | Tegangan: 1.65 V | Posisi: 50 %
```

> **💡 Tips**
>
> Nilai maksimum yang muncul mungkin hanya sekitar 1020-an dan nilai minimum mungkin tidak tepat 0.
> Hal tersebut wajar karena toleransi rangkaian dan karakteristik ADC.
> Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

## 7. Kode Program Lengkap

```cpp
const int PIN_ADC = A0;  // Wiper potensiometer dihubungkan ke A0
const int PIN_LED = D1;  // LED dihubungkan ke D1 melalui resistor 220 ohm

const int JUMLAH_SAMPEL = 10;             // Banyaknya pembacaan untuk dirata-rata
const unsigned long JEDA_TAMPIL = 500;    // Jeda tampilan dalam milidetik
unsigned long waktuTampilSebelumnya = 0;  // Menyimpan waktu tampilan terakhir

void setup() {
  Serial.begin(115200);        // Memulai komunikasi dengan Serial Monitor
  delay(500);                  // Memberi waktu agar Serial Monitor siap
  pinMode(PIN_LED, OUTPUT);    // Mengatur D1 sebagai keluaran
  digitalWrite(PIN_LED, LOW);  // Memastikan LED mati pada keadaan awal
  Serial.println("Pembacaan potensiometer siap.");
}

void loop() {
  unsigned long waktuSekarang = millis();  // Membaca waktu sejak NodeMCU menyala

  if (waktuSekarang - waktuTampilSebelumnya >= JEDA_TAMPIL) {
    waktuTampilSebelumnya = waktuSekarang;  // Mencatat waktu pembacaan ini

    long total = 0;  // Menyiapkan penampung jumlah seluruh sampel

    for (int i = 0; i < JUMLAH_SAMPEL; i++) {
      total += analogRead(PIN_ADC);  // Membaca ADC lalu menambahkannya ke total
      delay(2);                      // Memberi jeda singkat antarpembacaan
    }

    int nilai = total / JUMLAH_SAMPEL;        // Menghitung rata-rata 10 sampel
    nilai = constrain(nilai, 0, 1023);        // Membatasi nilai jika ADC mencapai 1024
    float tegangan = nilai * 3.3 / 1023.0;   // Mengubah nilai ADC menjadi volt
    int persen = map(nilai, 0, 1023, 0, 100);  // Mengubah nilai menjadi persen

    Serial.print("ADC: ");          // Menampilkan hasil rata-rata ADC
    Serial.print(nilai);
    Serial.print(" | Tegangan: ");
    Serial.print(tegangan, 2);       // Menampilkan dua angka di belakang koma
    Serial.print(" V | Posisi: ");
    Serial.print(persen);           // Menampilkan posisi dalam persen
    Serial.println(" %");

    if (persen > 50) {               // Memeriksa apakah posisi melewati 50 persen
      digitalWrite(PIN_LED, HIGH);   // Menyalakan LED jika posisi lebih dari 50 persen
    } else {
      digitalWrite(PIN_LED, LOW);    // Mematikan LED jika posisi 50 persen atau kurang
    }
  }
}
```

Cara kerja program:

1. Program memeriksa waktu dengan `millis()` tanpa menghentikan pekerjaan lain selama 500 ms.
2. Setiap 500 ms, program membaca ADC sebanyak 10 kali dengan jeda 2 ms antarpembacaan.
3. Seluruh hasil dijumlahkan, lalu dibagi 10 untuk mendapatkan rata-rata.
4. Fungsi `constrain()` membatasi rata-rata ke rentang 0–1023 jika ADC menghasilkan 1024.
5. Nilai rata-rata diubah menjadi perkiraan tegangan dan persentase posisi.
6. Hasil ditampilkan melalui Serial Monitor.
7. LED menyala hanya jika persentase posisi lebih besar dari 50 %.

Pembagian menggunakan `1023.0` karena 1023 adalah batas atas yang dipakai setelah `constrain()`.
Penulisan angka desimal memastikan perhitungan tegangan dilakukan sebagai bilangan pecahan.

## 8. Tabel Pengamatan

Isi tabel berdasarkan hasil praktikum.

| No | Perkiraan posisi putaran | Nilai ADC rata-rata | Tegangan (V) | Posisi (%) | Keadaan LED |
|---:|---|---:|---:|---:|---|
| 1 | Ujung minimum |  |  |  |  |
| 2 | Sekitar 25 % |  |  |  |  |
| 3 | Sekitar 50 % |  |  |  |  |
| 4 | Sedikit di atas 50 % |  |  |  |  |
| 5 | Sekitar 75 % |  |  |  |  |
| 6 | Ujung maksimum |  |  |  |  |

Nilai ADC terkecil yang teramati: ...........................................

Nilai ADC terbesar yang teramati: ..........................................

Perubahan nilai saat poros ditahan diam: ....................................

## 9. Pertanyaan

1. Berapa jumlah pin masukan analog pada ESP8266 dan apa nama pinnya?
2. Mengapa hasil `analogRead()` memiliki rentang 0–1023?
3. Mengapa kaki luar potensiometer tidak boleh dihubungkan ke 5 V?
4. Apa tujuan pengambilan rata-rata dari 10 sampel ADC?
5. Bagaimana cara mengubah program agar LED menyala saat posisi kurang dari 25 %?

### Tugas Pengembangan

Rancang pembacaan cahaya menggunakan satu LDR dan satu resistor 10 kΩ.
**LDR (Light Dependent Resistor)** adalah resistor yang hambatannya berubah mengikuti kuat cahaya.
Susun LDR dan resistor 10 kΩ sebagai pembagi tegangan antara 3V3 dan GND, lalu hubungkan titik tengahnya ke A0.
Amati perubahan nilai ADC saat LDR terkena cahaya dan saat ditutup.
Tuliskan susunan rangkaian serta jelaskan mengapa arah perubahan nilai dapat terbalik jika posisi LDR dan resistor ditukar.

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
| Nilai ADC selalu 0 | Wiper tidak terhubung ke A0 atau GND terlepas | Lepaskan USB, lalu periksa kaki tengah dan semua koneksi GND |
| Nilai ADC selalu mendekati maksimum | Wiper terhubung langsung ke 3V3 atau kabel A0 salah posisi | Periksa kembali bahwa wiper menuju A0 dan hanya kaki luar yang menuju 3V3 |
| Nilai tidak berubah saat poros diputar | Kaki luar dan wiper tertukar atau potensiometer rusak | Periksa kaki tengah, sambungan 3V3/GND, lalu coba potensiometer lain |
| Nilai berubah sedikit saat poros diam | ADC ESP8266 memang memiliki sedikit gangguan bacaan | Gunakan rata-rata 10 sampel dan pastikan kabel tidak longgar |
| LED tidak menyala di atas 50 % | LED terbalik, resistor salah sambung, atau koneksi D1 longgar | Periksa arah LED, resistor 220 Ω, dan kabel D1 |
| Serial Monitor menampilkan tulisan acak | Kecepatan baud tidak sesuai | Ubah Serial Monitor ke 115200 baud |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 ADC: Reading Analog Values with NodeMCU:
https://randomnerdtutorials.com/esp8266-adc-reading-analog-values-with-nodemcu/
