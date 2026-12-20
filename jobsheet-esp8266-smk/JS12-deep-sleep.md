# JS12 — Hemat Daya dengan Deep Sleep

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai LED dan koneksi pembangkit pada NodeMCU.
2. Menjelaskan kegunaan mode deep sleep untuk menghemat daya.
3. Membangunkan ESP8266 secara otomatis melalui pin D0 dan RST.
4. Menyimpan penghitung bangun menggunakan RTC memory.
5. Mengamati bahwa program dimulai lagi dari `setup()` setelah bangun.

## 3. Dasar Teori Singkat

### Deep Sleep

**Deep sleep** adalah mode tidur ketika sebagian besar bagian ESP8266 dimatikan untuk menghemat daya.
Bayangkan HP yang dimatikan, lalu dinyalakan kembali oleh alarm.
ESP8266 dapat diberi waktu tidur, kemudian bangun sendiri setelah waktunya selesai.

Saat bangun dari deep sleep, ESP8266 mengalami proses seperti reset.
Program tidak melanjutkan baris terakhir, tetapi mulai lagi dari `setup()`.
Variabel biasa di RAM juga kehilangan isinya.

Pada praktikum ini, NodeMCU tidur selama 10 detik.
Setelah bangun, LED berkedip tiga kali dan nomor urutan bangun ditampilkan pada Serial Monitor.
Setelah itu, NodeMCU tidur lagi.

Chip ESP8266 dapat menggunakan arus sekitar **20 µA** saat deep sleep.
Namun, papan NodeMCU lengkap masih menggunakan arus beberapa miliampere.
Regulator tegangan, chip USB, dan komponen lain pada papan tetap memerlukan daya.
Karena itu, konsumsi papan NodeMCU tidak sama dengan konsumsi chip ESP8266 saja.

Lama tidur maksimum bergantung pada perangkat dan kondisi kalibrasi, yaitu sekitar **3,5 jam**.
Fungsi `ESP.deepSleepMax()` dapat digunakan untuk mengetahui batas tersebut dalam mikrodetik.
Satu mikrodetik sama dengan sepersatu juta detik.

### Pin D0 dan RST

**RST** adalah pin reset yang digunakan untuk memulai ulang ESP8266.
Pin ini aktif pada logika LOW, sehingga pulsa LOW dapat memicu reset.

D0 atau GPIO16 dapat memberi pulsa LOW ke RST saat waktu deep sleep berakhir.
Karena itu, D0 dan RST harus dihubungkan dengan kabel jumper.
Tanpa koneksi ini, chip dapat tidur tetapi tidak dapat bangun pada waktu yang ditentukan.

Jangan mengatur D0 sebagai `OUTPUT` dalam program saat D0 terhubung ke RST.
Jika D0 diberi logika HIGH lalu tombol RST ditekan, arus dapat mengalir berlawanan dan berisiko menimbulkan korslet.
Fungsi pembangkit sudah ditangani oleh perintah `ESP.deepSleep()`.

> **⚠️ Hati-hati**
>
> Lepaskan kabel D0–RST saat mengunggah program.
> Koneksi tersebut dapat membuat upload gagal atau chip reset terus-menerus.
> Pasang kembali jumper setelah proses upload selesai.

### RTC Memory

**RTC memory** adalah bagian kecil memori yang isinya dapat bertahan selama deep sleep.
RTC adalah singkatan dari *Real-Time Clock*.
Pada praktikum ini, RTC memory dipakai untuk menyimpan jumlah bangun, bukan untuk menyimpan jam.

Program menyimpan dua data, yaitu penanda dan hitungan.
Penanda adalah angka khusus untuk mengetahui apakah isi RTC memory sudah pernah disiapkan oleh program.
Hitungan bertambah satu setiap kali ESP8266 bangun.
Jika penanda tidak cocok, hitungan dimulai lagi dari awal.

### LED dan GPIO

**GPIO** adalah kaki pin yang dapat diatur sebagai masukan atau keluaran.
LED pada praktikum ini dihubungkan ke D1 atau GPIO5.
Resistor 220 Ω dipasang seri dengan LED untuk membatasi arus.

> **⚠️ Hati-hati**
>
> Arus maksimum tiap GPIO ESP8266 sekitar 12 mA.
> GPIO ESP8266 tidak tahan tegangan 5 V.
> Gunakan resistor 220 Ω dan jangan berikan tegangan 5 V ke GPIO.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama |
| 2 | LED | 1 | Indikator saat NodeMCU bangun |
| 3 | Resistor 220 Ω | 1 | Pembatas arus LED |
| 4 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 5 | Kabel jumper | Secukupnya | Termasuk 1 kabel khusus untuk D0–RST |
| 6 | Kabel USB data | 1 | Pemrograman dan catu daya |
| 7 | Komputer | 1 | Terpasang Arduino IDE |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS12-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Anoda LED melalui resistor 220 Ω | D1 (GPIO5) | Keluaran untuk kedipan LED |
| 2 | Katoda LED | GND | Kaki pendek LED |
| 3 | D0 (GPIO16) | RST | Jalur pulsa untuk membangunkan chip |

Susunan LED adalah **D1 → resistor 220 Ω → anoda LED → katoda LED → GND**.
Kabel D0–RST berfungsi untuk membangunkan chip, bukan untuk menyalakan LED.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Jangan memasang jumper D0–RST saat program akan diunggah.
> Periksa tabel koneksi agar D0 tidak tertukar dengan D1.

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
12. Atur Serial Monitor ke **115200 baud**.

Praktikum ini hanya memakai fungsi bawaan paket board ESP8266.
Tidak ada pustaka tambahan yang perlu dipasang.

Jika port tidak muncul, pasang driver **CH340** atau **CP2102** sesuai chip USB pada NodeMCU.
Coba kabel USB data lain jika port tetap tidak terlihat.

### B. Merangkai LED

1. Lepaskan kabel USB dari NodeMCU.
2. Pastikan jumper D0–RST belum terpasang.
3. Letakkan LED dan resistor pada breadboard.
4. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
5. Hubungkan kaki resistor lainnya ke anoda LED.
6. Hubungkan katoda LED ke GND.
7. Cocokkan rangkaian LED dengan gambar dan tabel koneksi.
8. Biarkan jumper D0–RST terlepas sampai upload selesai.

> **💡 Tips**
>
> Anoda LED biasanya berkaki panjang, sedangkan katoda berkaki pendek.
> Sisi badan LED yang datar juga menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard.
> Gunakan kabel jumper female-to-male bila diperlukan.

### C. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Perhatikan bagian yang membaca dan menulis RTC memory.
4. Perhatikan perintah `ESP.deepSleep(10000000ULL)` yang mengatur waktu tidur.
5. Simpan sketch dengan nama `JS12_Deep_Sleep`.

Nilai `10000000ULL` berarti 10.000.000 mikrodetik atau 10 detik.
Bagian `ULL` memastikan nilai diperlakukan sebagai bilangan bulat besar, bukan bilangan desimal.
Tidak ada isian WiFi yang perlu diubah pada program ini.

### D. Mengunggah Program

1. Pastikan jumper D0–RST masih terlepas.
2. Hubungkan NodeMCU ke komputer dengan kabel USB data.
3. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
4. Pastikan port yang dipilih sesuai dengan NodeMCU.
5. Klik **Verify** untuk memeriksa kesalahan program.
6. Klik **Upload** setelah pemeriksaan berhasil.
7. Tunggu sampai proses unggah selesai.
8. Lepaskan kabel USB dari NodeMCU.
9. Pasang satu kabel jumper dari D0 ke RST.
10. Hubungkan kembali kabel USB untuk memberi catu daya.
11. Buka Serial Monitor dengan kecepatan **115200 baud**.
12. Tekan tombol **RST** satu kali jika pesan awal belum terlihat.

> **💡 Tips**
>
> Jika program akan diubah dan diunggah ulang, lepaskan USB lalu lepaskan jumper D0–RST terlebih dahulu.
> Pasang kembali jumper setelah upload berikutnya selesai.
> Buka Serial Monitor terlebih dahulu sebelum mencolok USB agar pesan bangun pertama tidak terlewat.
> Jika Serial Monitor dibuka terlambat lalu tombol RST ditekan, hitungan pertama yang terlihat dapat mulai dari 2.
> Hal ini wajar karena bangun pertama sudah tersimpan di RTC memory.

### E. Menguji Deep Sleep

1. Amati pesan penyebab reset pada Serial Monitor.
2. Catat nomor pada pesan `Bangun ke-N`.
3. Hitung kedipan LED setelah NodeMCU bangun.
4. Perhatikan pesan bahwa NodeMCU akan tidur selama 10 detik.
5. Tunggu sampai NodeMCU bangun kembali.
6. Periksa apakah nomor bangun bertambah satu.
7. Amati sedikitnya tiga siklus bangun dan tidur.
8. Tekan tombol **RST**, lalu periksa bahwa hitungan tetap berlanjut.
9. Lepaskan kabel USB, pasang kembali, lalu amati hitungan kembali ke satu.
10. Isi tabel pengamatan berdasarkan hasil pengujian.

Tombol **RST** tidak menghapus RTC memory karena catu daya chip tetap tersambung.
Mencabut dan memasang kembali kabel USB memutus catu daya sehingga isi RTC memory tidak lagi diandalkan dan hitungan dimulai dari satu.

> **💡 Tips**
>
> Karakter aneh dapat muncul di Serial Monitor saat NodeMCU bangun.
> Itu adalah pesan boot ROM yang dikirim pada kecepatan 74880 baud.
> Kejadian tersebut wajar; pesan program berikutnya tetap dibaca pada 115200 baud.
> Serial Monitor juga dapat terputus pada sebagian komputer saat reset, lalu perlu dibuka kembali.

## 7. Kode Program Lengkap

```cpp
const int PIN_LED = D1;  // LED dihubungkan ke D1 atau GPIO5

struct DataRTC {
  uint32_t penanda;   // Angka khusus untuk memeriksa keabsahan data
  uint32_t hitungan;  // Jumlah ESP8266 bangun
};

const uint32_t PENANDA_VALID = 0xC0FFEE42;  // Penanda data buatan program

DataRTC data;  // Menyiapkan tempat untuk data RTC

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(500);            // Memberi waktu agar Serial Monitor siap

  pinMode(PIN_LED, OUTPUT);   // Mengatur D1 sebagai keluaran
  digitalWrite(PIN_LED, LOW); // Memastikan LED mati saat awal

  Serial.println();
  Serial.print("Penyebab reset: ");
  Serial.println(ESP.getResetReason());  // Menampilkan alasan ESP8266 mulai ulang

  bool rtcTerbaca = ESP.rtcUserMemoryRead(
    0,                       // Membaca mulai dari blok RTC pertama
    (uint32_t*)&data,        // Menunjuk ke tempat penyimpanan struct
    sizeof(data)             // Jumlah byte yang dibaca
  );

  if (!rtcTerbaca || data.penanda != PENANDA_VALID) {
    data.penanda = PENANDA_VALID;  // Mengisi penanda sebelum data ditulis
    data.hitungan = 0;             // Mengulang hitungan jika data belum valid
  }

  data.hitungan++;  // Menambah satu setiap kali bangun

  bool rtcTersimpan = ESP.rtcUserMemoryWrite(
    0,                       // Menulis mulai dari blok RTC pertama
    (uint32_t*)&data,        // Mengambil data dari struct
    sizeof(data)             // Jumlah byte yang ditulis
  );

  if (!rtcTerbaca) {
    Serial.println("RTC memory gagal dibaca.");
  }
  if (!rtcTersimpan) {
    Serial.println("RTC memory gagal ditulis.");
  }

  for (int kedip = 0; kedip < 3; kedip++) {
    digitalWrite(PIN_LED, HIGH);  // Menyalakan LED
    delay(200);                   // Menahan LED menyala selama 200 milidetik
    digitalWrite(PIN_LED, LOW);   // Mematikan LED
    delay(200);                   // Menahan LED mati selama 200 milidetik
  }

  Serial.printf("Bangun ke-%lu, tidur 10 detik...\n", (unsigned long)data.hitungan);
  Serial.flush();  // Menunggu pesan serial selesai dikirim sebelum tidur

  ESP.deepSleep(10000000ULL);  // Tidur selama 10.000.000 mikrodetik atau 10 detik
}

void loop() {
  // Bagian ini tidak dijalankan karena deep sleep dimulai dari setup().
  // Setelah bangun, ESP8266 reset dan menjalankan setup() lagi.
}
```

### Cara Kerja Program

1. Program menampilkan penyebab reset melalui Serial Monitor.
2. Program membaca struct `DataRTC` dari RTC memory.
3. Jika penanda tidak sesuai, `data.penanda` diisi `PENANDA_VALID` dan hitungan diatur ke nol.
4. Hitungan ditambah satu, lalu penanda dan hitungan ditulis kembali.
5. LED berkedip tiga kali sebagai tanda NodeMCU sedang bangun.
6. Pesan `Bangun ke-N` menampilkan jumlah bangun yang tersimpan.
7. `ESP.deepSleep(10000000ULL)` membuat chip tidur selama 10 detik.
8. Saat waktu habis, D0 memberi pulsa LOW ke RST.
9. ESP8266 reset dan menjalankan `setup()` dari awal.
10. Data hitungan tetap ada karena disimpan di RTC memory.

## 8. Tabel Pengamatan

Isi tabel berikut berdasarkan hasil praktikum.

| No | Kejadian yang diamati | Penyebab reset pada Serial | Nomor bangun | Jumlah kedipan LED | Keterangan |
|---:|---|---|---:|---:|---|
| 1 | Awal setelah upload dan reset |  |  |  |  |
| 2 | Bangun otomatis pertama |  |  |  |  |
| 3 | Bangun otomatis kedua |  |  |  |  |
| 4 | Bangun otomatis ketiga |  |  |  |  |
| 5 | Setelah tombol RST ditekan |  |  |  |  |
| 6 | Setelah USB dicabut dan dipasang kembali |  |  |  |  |

Perkiraan waktu antara satu bangun dan bangun berikutnya: ......................

Apakah nomor bangun tetap bertambah setelah deep sleep? ..........................

## 9. Pertanyaan

1. Mengapa deep sleep dapat menghemat penggunaan daya?
2. Apa fungsi kabel jumper yang menghubungkan D0 dan RST?
3. Mengapa program menjalankan `setup()` lagi setelah bangun dari deep sleep?
4. Mengapa jumlah bangun disimpan di RTC memory, bukan hanya dalam variabel biasa?
5. Bagian kode apa yang perlu diubah agar NodeMCU tidur selama 30 detik, dan apa nilai yang harus ditulis?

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
| Upload gagal atau chip reset berulang | Jumper D0–RST masih terpasang | Lepaskan USB, lepaskan jumper D0–RST, lalu ulangi upload |
| NodeMCU tidur tetapi tidak bangun | Jumper D0–RST belum dipasang atau longgar | Lepaskan USB, periksa koneksi D0 ke RST, lalu beri catu daya kembali |
| LED tidak berkedip | LED terbalik, resistor tidak terhubung seri, atau kabel longgar | Lepaskan USB, lalu periksa arah LED dan tabel koneksi |
| Serial Monitor menampilkan tulisan acak | Baud tidak sesuai atau muncul pesan boot ROM | Gunakan 115200 baud; karakter aneh singkat dari boot ROM 74880 baud adalah wajar |
| Nomor bangun selalu kembali ke satu | Data RTC gagal ditulis atau NodeMCU kehilangan catu daya | Periksa pesan RTC pada Serial dan pastikan catu daya stabil |
| Pesan bangun hanya muncul sekali | Serial Monitor terputus saat reset | Tutup lalu buka kembali Serial Monitor tanpa melepas jumper D0–RST |
| NodeMCU bangun terlalu cepat atau terlalu lambat | Nilai waktu deep sleep diubah atau satuan waktu salah paham | Gunakan `10000000ULL` untuk 10 detik dan ingat bahwa satuannya mikrodetik |

## 12. Sumber Inspirasi

Random Nerd Tutorials — ESP8266 Deep Sleep with Arduino IDE:
https://randomnerdtutorials.com/esp8266-deep-sleep-with-arduino-ide/
