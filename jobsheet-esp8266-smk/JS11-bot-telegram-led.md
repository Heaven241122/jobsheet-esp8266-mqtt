# JS11 — Kontrol LED lewat Bot Telegram

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 2 × 45 menit |
| Nama/NIS | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai LED pada NodeMCU dengan resistor pembatas arus.
2. Membuat bot Telegram dan menyiapkan token serta Chat ID.
3. Menghubungkan NodeMCU ke internet melalui WiFi 2,4 GHz.
4. Mengendalikan LED menggunakan perintah dari aplikasi Telegram.
5. Membatasi pengguna bot berdasarkan Chat ID.

## 3. Dasar Teori Singkat

### NodeMCU, GPIO, dan LED

NodeMCU adalah papan pengembangan berbasis mikrokontroler ESP8266.
Mikrokontroler adalah komputer kecil yang dapat menjalankan program untuk membaca masukan dan mengatur keluaran.

**GPIO** adalah kaki pin yang dapat diatur sebagai masukan atau keluaran.
Pada praktikum ini, D1 atau GPIO5 diatur sebagai keluaran untuk LED.
Nama D1 adalah nama pin pada papan NodeMCU, sedangkan GPIO5 adalah nama pin pada chip ESP8266.

LED memiliki anoda dan katoda.
Anoda biasanya berkaki panjang, sedangkan katoda berkaki pendek.
Resistor 220 Ω dipasang seri dengan LED untuk membatasi arus.

> **⚠️ Hati-hati**
>
> Arus maksimum tiap GPIO ESP8266 sekitar 12 mA.
> GPIO ESP8266 tidak tahan tegangan 5 V.
> Gunakan resistor 220 Ω dan jangan menghubungkan GPIO ke sumber 5 V.

### Bot Telegram

**Bot** adalah akun otomatis yang dapat menerima pesan dan memberi balasan melalui program.
Pada praktikum ini, bot menjadi perantara antara HP dan NodeMCU.
Kamu mengirim perintah di Telegram, lalu NodeMCU membaca perintah tersebut dan mengatur LED.

Bot dibuat melalui **@BotFather**, yaitu bot resmi Telegram untuk mengelola bot lain.
Setelah bot dibuat, BotFather memberikan **token**.
Token adalah kunci rahasia yang dipakai program untuk mengakses bot.

> **⚠️ Hati-hati**
>
> Token seperti kunci rumah bot.
> Jangan dibagikan, jangan difoto, dan jangan diunggah ke GitHub atau tempat umum.
> Jika token terlanjur tersebar, segera buat token baru melalui @BotFather.

**Chat ID** adalah nomor identitas percakapan di Telegram.
Program menggunakan Chat ID agar hanya pengguna yang diizinkan yang dapat mengendalikan LED.
Chat ID bukan token dan bukan kata sandi WiFi.

NodeMCU dan HP tidak harus memakai jaringan WiFi yang sama.
Keduanya berkomunikasi melalui server Telegram selama sama-sama terhubung ke internet.

### Polling dan HTTPS

**Polling** adalah kegiatan memeriksa pesan baru secara berulang.
Program pada praktikum ini memeriksa pesan setiap 1.000 milidetik atau 1 detik.

NodeMCU berkomunikasi dengan Telegram menggunakan **HTTPS**.
HTTPS adalah komunikasi internet yang dienkripsi agar isi data tidak mudah dibaca pihak lain.
Pemeriksaan sertifikat HTTPS memerlukan tanggal dan waktu yang benar.
Karena itu, program menyamakan waktu melalui **NTP**, yaitu layanan internet untuk sinkronisasi waktu.

NodeMCU hanya mendukung WiFi **2,4 GHz**.
Hotspot HP kadang menggunakan 5 GHz secara bawaan, sehingga pengaturannya perlu diubah ke 2,4 GHz.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | NodeMCU ESP8266 | 1 | Papan utama dengan WiFi |
| 2 | LED | 1 | Warna bebas |
| 3 | Resistor 220 Ω | 1 | Pembatas arus LED |
| 4 | Breadboard | 1 | Tempat merangkai tanpa solder |
| 5 | Kabel jumper | Secukupnya | Penghubung rangkaian |
| 6 | Kabel USB data | 1 | Pemrograman dan catu daya |
| 7 | Komputer | 1 | Terpasang Arduino IDE |
| 8 | HP dengan aplikasi Telegram | 1 | Untuk membuat dan menguji bot |
| 9 | WiFi yang terhubung ke internet | 1 | Harus mendukung 2,4 GHz |

## 5. Skema Rangkaian

![Skema rangkaian](gambar/JS11-rangkaian.svg)

### Tabel Koneksi Pin

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Anoda LED melalui resistor 220 Ω | D1 (GPIO5) | Keluaran untuk menyalakan LED |
| 2 | Katoda LED | GND | Kaki pendek LED |

Susunan rangkaian adalah **D1 → resistor 220 Ω → anoda LED → katoda LED → GND**.
Resistor boleh dipasang di antara D1 dan anoda seperti susunan tersebut.

> **⚠️ Hati-hati**
>
> Lepaskan kabel USB sebelum merangkai atau mengubah kabel.
> Periksa arah LED dan sambungan resistor sebelum memberi catu daya.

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
10. Buka **Sketch → Include Library → Manage Libraries**.
11. Cari **UniversalTelegramBot** karya Brian Lough.
12. Pilih versi **1.3.0 atau lebih baru**, lalu pasang pustaka tersebut.
13. Cari **ArduinoJson** karya Benoit Blanchon.
14. Pilih versi **6.x**, misalnya **6.21.5**, lalu pasang pustaka tersebut.
15. Hubungkan NodeMCU ke komputer menggunakan kabel USB data.
16. Pilih port NodeMCU melalui menu **Tools → Port**.
17. Atur Serial Monitor ke **115200 baud**.

Jika port tidak muncul, pasang driver **CH340** atau **CP2102** sesuai chip USB pada NodeMCU.
Periksa juga kabel USB karena sebagian kabel hanya dapat mengisi daya.

> **💡 Tips**
>
> Jika muncul error ArduinoJson saat kompilasi, periksa kembali versi pustaka yang dipasang.
> Gunakan ArduinoJson **6.x**, misalnya **6.21.5**, dan UniversalTelegramBot **1.3.0 atau lebih baru**.
> Versi dapat dipilih dari daftar pada halaman pustaka di Library Manager.

### B. Membuat Bot dan Mencatat Chat ID

1. Buka aplikasi Telegram pada HP.
2. Cari akun **@BotFather** dan pastikan akun tersebut memiliki tanda verifikasi.
3. Tekan **Start** untuk memulai percakapan.
4. Kirim perintah `/newbot`.
5. Masukkan nama bot sesuai petunjuk BotFather.
6. Masukkan username bot yang diakhiri kata `bot`.
7. Salin token yang diberikan BotFather ke tempat yang aman.
8. Buka percakapan dengan bot yang baru dibuat melalui username-nya.
9. Tekan **Start** pada bot tersebut.
10. Cari bot **@userinfobot** di Telegram.
11. Jika bot tersebut tidak merespons, gunakan alternatif **@myidbot**.
12. Tekan **Start** atau ikuti petunjuk bot untuk melihat informasi akunmu.
13. Catat angka pada bagian **Id** sebagai `CHAT_ID`.

> **💡 Tips**
>
> Token biasanya berisi angka, titik dua, huruf, angka lain, dan tanda hubung.
> Salin seluruh token tanpa menambahkan spasi.
> Chat ID cukup ditulis sebagai angka tanpa tanda `@`.

### C. Merangkai LED

1. Lepaskan kabel USB dari NodeMCU.
2. Letakkan LED dan resistor pada breadboard.
3. Hubungkan D1 ke salah satu kaki resistor 220 Ω.
4. Hubungkan kaki resistor lainnya ke anoda LED.
5. Hubungkan katoda LED ke GND.
6. Cocokkan rangkaian dengan gambar dan tabel koneksi.
7. Periksa kembali arah LED sebelum memberi catu daya.

> **💡 Tips**
>
> Sisi badan LED yang datar menandai katoda.
> NodeMCU v3 (LoLin) terlalu lebar untuk sebagian breadboard.
> Gunakan kabel jumper female-to-male bila NodeMCU tidak dapat dipasang dengan aman.

### D. Menulis Kode Program

1. Buat sketch baru di Arduino IDE.
2. Salin seluruh kode pada bagian **7. Kode Program Lengkap**.
3. Ganti `NAMA_WIFI` dengan nama WiFi 2,4 GHz yang digunakan.
4. Ganti `PASSWORD_WIFI` dengan kata sandi WiFi.
5. Ganti `ISI_TOKEN_BOT` dengan token dari BotFather.
6. Ganti `ISI_CHAT_ID` dengan Chat ID yang sudah dicatat.
7. Biarkan tanda kutip pada semua isian tersebut.
8. Simpan sketch dengan nama `JS11_Bot_Telegram_LED`.

> **⚠️ Hati-hati**
>
> Jangan mengunggah sketch yang masih berisi token atau kata sandi asli ke tempat umum.
> Hapus informasi rahasia tersebut sebelum membagikan kode untuk keperluan lain.

### E. Mengunggah Program

1. Hubungkan NodeMCU ke komputer dengan kabel USB data.
2. Pastikan board yang dipilih adalah **NodeMCU 1.0 (ESP-12E Module)**.
3. Pastikan port yang dipilih sesuai dengan NodeMCU.
4. Klik **Verify** untuk memeriksa kesalahan program.
5. Klik **Upload** setelah pemeriksaan berhasil.
6. Tunggu sampai proses unggah selesai.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.
8. Pastikan muncul pesan bahwa WiFi dan waktu NTP berhasil disiapkan.
9. Tekan tombol **RST** pada NodeMCU bila pesan awal belum terlihat.

### F. Menguji Bot Telegram

1. Pastikan HP dapat mengakses internet.
2. Buka percakapan dengan bot yang dibuat.
3. Kirim perintah `/start`.
4. Periksa apakah bot membalas dengan daftar perintah.
5. Kirim perintah `/led_on`.
6. Amati LED dan balasan dari bot.
7. Kirim perintah `/status` untuk memeriksa keadaan LED.
8. Kirim perintah `/led_off`.
9. Kirim kembali `/status` dan amati perubahannya.
10. Jika memungkinkan, minta akun Telegram lain mengirim `/led_on`.
11. Periksa apakah akun tersebut ditolak dan LED tetap pada keadaan semula.
12. Isi tabel pengamatan berdasarkan hasil pengujian.

> **💡 Tips**
>
> Gunakan perintah persis seperti yang tertulis, termasuk garis miring dan garis bawah.
> Balasan dapat terlambat beberapa saat karena NodeMCU memeriksa pesan setiap 1 detik.
> HP boleh memakai data seluler karena komunikasi berlangsung melalui server Telegram.

## 7. Kode Program Lengkap

```cpp
#include <ESP8266WiFi.h>         // Pustaka untuk koneksi WiFi ESP8266
#include <WiFiClientSecure.h>    // Pustaka untuk koneksi HTTPS yang aman
#include <UniversalTelegramBot.h> // Pustaka untuk berkomunikasi dengan bot Telegram
#include <ArduinoJson.h>         // Pustaka untuk membaca data pesan Telegram
#include <time.h>                // Pustaka untuk memeriksa waktu dari NTP

const char* NAMA_WIFI = "NAMA_WIFI";          // Ganti dengan nama WiFi 2,4 GHz
const char* PASSWORD_WIFI = "PASSWORD_WIFI";  // Ganti dengan kata sandi WiFi
const char* BOT_TOKEN = "ISI_TOKEN_BOT";      // Ganti dengan token dari BotFather
const char* CHAT_ID = "ISI_CHAT_ID";          // Ganti dengan Chat ID yang diizinkan

const int PIN_LED = D1;  // LED dihubungkan ke D1 atau GPIO5
bool ledMenyala = false; // Menyimpan keadaan LED

X509List cert(TELEGRAM_CERTIFICATE_ROOT);  // Menyiapkan sertifikat root Telegram
WiFiClientSecure client;                   // Membuat koneksi HTTPS
UniversalTelegramBot bot(BOT_TOKEN, client); // Menghubungkan token bot dengan koneksi HTTPS

unsigned long waktuPollingSebelumnya = 0;  // Mencatat waktu pemeriksaan pesan terakhir
const unsigned long JEDA_POLLING = 1000;   // Pesan diperiksa setiap 1.000 milidetik

void kirimDaftarPerintah(const String& chatId) {
  String teks = "Bot LED NodeMCU siap.\n";
  teks += "/led_on - Menyalakan LED\n";
  teks += "/led_off - Mematikan LED\n";
  teks += "/status - Melihat keadaan LED\n";
  teks += "/start - Menampilkan daftar perintah";
  bot.sendMessage(chatId, teks, "");  // Mengirim daftar perintah ke pengguna
}

void prosesPesan(int jumlahPesan) {
  for (int i = 0; i < jumlahPesan; i++) {
    String chatId = bot.messages[i].chat_id;  // Mengambil identitas pengirim pesan
    String perintah = bot.messages[i].text;   // Mengambil isi pesan

    if (chatId != CHAT_ID) {
      bot.sendMessage(chatId, "Maaf, kamu tidak diizinkan.", "");
      continue;  // Mengabaikan perintah dari Chat ID lain
    }

    if (perintah == "/start") {
      kirimDaftarPerintah(chatId);
    } else if (perintah == "/led_on") {
      digitalWrite(PIN_LED, HIGH);  // Memberi logika HIGH pada D1
      ledMenyala = true;            // Memperbarui status LED
      bot.sendMessage(chatId, "LED menyala.", "");
    } else if (perintah == "/led_off") {
      digitalWrite(PIN_LED, LOW);  // Memberi logika LOW pada D1
      ledMenyala = false;          // Memperbarui status LED
      bot.sendMessage(chatId, "LED mati.", "");
    } else if (perintah == "/status") {
      String status = ledMenyala ? "LED sedang MENYALA." : "LED sedang MATI.";
      bot.sendMessage(chatId, status, "");
    } else {
      bot.sendMessage(chatId, "Perintah tidak dikenal. Kirim /start.", "");
    }
  }
}

void setup() {
  Serial.begin(115200);  // Memulai komunikasi dengan Serial Monitor
  delay(1000);           // Memberi waktu agar Serial Monitor siap

  pinMode(PIN_LED, OUTPUT);   // Mengatur D1 sebagai keluaran
  digitalWrite(PIN_LED, LOW); // Memastikan LED mati saat awal

  WiFi.mode(WIFI_STA);                  // Mengatur ESP8266 sebagai perangkat station
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI); // Mulai menghubungkan ke WiFi
  Serial.print("Menghubungkan ke WiFi");

  int jumlahPercobaan = 0;
  while (WiFi.status() != WL_CONNECTED && jumlahPercobaan < 40) {
    delay(500);        // Menunggu setengah detik
    Serial.print("."); // Menampilkan tanda proses koneksi
    jumlahPercobaan++; // Menambah jumlah percobaan
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi gagal terhubung. Periksa nama, sandi, dan jaringan 2,4 GHz.");
    while (true) {
      delay(1000);  // Menghentikan proses tanpa memicu reset berulang
    }
  }

  Serial.println("WiFi berhasil terhubung.");
  Serial.print("Alamat IP NodeMCU: ");
  Serial.println(WiFi.localIP());

  configTime(0, 0, "pool.ntp.org", "id.pool.ntp.org");  // Menyiapkan dua server NTP
  Serial.print("Menunggu sinkronisasi waktu NTP");
  int percobaanWaktu = 0;
  while (time(nullptr) <= 1700000000 && percobaanWaktu < 100) {
    delay(200);        // Memberi waktu untuk menerima waktu dari server NTP
    Serial.print(".");
    percobaanWaktu++;  // Batas 100 × 200 milidetik atau sekitar 20 detik
  }
  Serial.println();

  if (time(nullptr) <= 1700000000) {
    Serial.println("Waktu NTP gagal diperoleh. Periksa internet dan port UDP 123.");
    while (true) {
      delay(1000);
    }
  }

  client.setTrustAnchors(&cert);  // Memakai sertifikat setelah waktu sistem valid
  Serial.println("Waktu berhasil disinkronkan. Bot siap digunakan.");
}

void loop() {
  if (millis() - waktuPollingSebelumnya >= JEDA_POLLING) {
    waktuPollingSebelumnya = millis();  // Menyimpan waktu polling terbaru

    int jumlahPesan = bot.getUpdates(bot.last_message_received + 1);
    while (jumlahPesan) {
      prosesPesan(jumlahPesan);  // Memproses semua pesan yang baru diterima
      jumlahPesan = bot.getUpdates(bot.last_message_received + 1);
    }
  }
}
```

### Cara Kerja Program

1. Program mengatur D1 sebagai keluaran dan mematikan LED pada awal.
2. NodeMCU terhubung ke WiFi dalam mode station.
3. Program menjalankan `configTime()` dengan dua server NTP.
4. Program menunggu sampai `time(nullptr)` lebih dari `1700000000` dengan batas sekitar 20 detik.
5. Setelah waktu valid, sertifikat dipasang melalui `client.setTrustAnchors()`.
6. Setiap 1 detik, `bot.getUpdates()` memeriksa pesan baru.
7. Program membandingkan Chat ID pengirim dengan `CHAT_ID` yang diizinkan.
8. Perintah `/led_on` dan `/led_off` mengubah keluaran D1.
9. Perintah `/status` mengirim keadaan LED tanpa mengubah keluaran.
10. Perintah dari Chat ID lain ditolak dan tidak mengubah LED.

## 8. Tabel Pengamatan

Isi tabel berikut berdasarkan hasil praktikum.

| No | Perintah atau kegiatan | Balasan bot | Keadaan LED | Keterangan |
|---:|---|---|---|---|
| 1 | `/start` dari akun yang diizinkan |  |  |  |
| 2 | `/led_on` dari akun yang diizinkan |  |  |  |
| 3 | `/status` setelah LED dinyalakan |  |  |  |
| 4 | `/led_off` dari akun yang diizinkan |  |  |  |
| 5 | `/status` setelah LED dimatikan |  |  |  |
| 6 | Perintah selain daftar yang tersedia |  |  |  |
| 7 | `/led_on` dari akun lain |  |  |  |

Nama WiFi yang digunakan: ....................................................

Perkiraan waktu sampai bot membalas: ...........................................

## 9. Pertanyaan

1. Apa fungsi resistor 220 Ω pada rangkaian LED?
2. Apa perbedaan kegunaan token bot dan Chat ID?
3. Mengapa NodeMCU perlu memeriksa pesan Telegram secara berulang?
4. Mengapa HP dan NodeMCU dapat berkomunikasi walaupun memakai jaringan internet yang berbeda?
5. Bagaimana cara mengubah program agar ada dua Chat ID yang diizinkan mengendalikan LED?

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
| Pustaka bot tidak ditemukan saat kompilasi | UniversalTelegramBot belum dipasang | Pasang pustaka karya Brian Lough melalui Library Manager |
| Muncul error ArduinoJson | Versi pustaka tidak sesuai dengan pustaka bot | Pasang ArduinoJson versi 6.x, lalu kompilasi ulang |
| WiFi gagal terhubung | Nama atau sandi salah, atau jaringan hanya memakai 5 GHz | Periksa isian WiFi dan gunakan jaringan 2,4 GHz |
| Waktu NTP gagal diperoleh | Internet tidak tersambung atau port NTP **UDP 123** diblokir WiFi sekolah | Periksa internet, lalu coba hotspot HP jika WiFi sekolah memblokir UDP 123 |
| Bot tidak membalas | Token salah, waktu belum sinkron, atau bot belum ditekan Start | Periksa token dan Serial Monitor, lalu tekan Start pada bot |
| Perintah diterima, tetapi dibalas tidak diizinkan | Chat ID pada kode tidak sesuai | Periksa kembali angka Chat ID dari @userinfobot atau gunakan alternatif @myidbot |
| Bot membalas, tetapi LED tidak menyala | LED terbalik, kabel longgar, atau resistor tidak terhubung seri | Lepaskan USB, lalu periksa arah LED dan tabel koneksi |

## 12. Sumber Inspirasi

Random Nerd Tutorials — Control ESP32/ESP8266 Outputs using Telegram:
https://randomnerdtutorials.com/telegram-control-esp32-esp8266-nodemcu-outputs/
