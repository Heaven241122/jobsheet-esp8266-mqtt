# JS-M01 — Modbus RTU lewat RS-485: ESP32, XY-MD02, dan MQTT

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 4–6 × 45 menit |
| Nama/NIS | ........................................................ |
| Kelompok | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Menjelaskan perbedaan fungsi Modbus `03` dan `04` serta susunan frame Modbus RTU.
2. Merangkai ESP32 DevKit V1, modul MAX3485/SP3485 3,3 V, dan sensor suhu-kelembapan XY-MD02.
3. Mengatur komunikasi `Serial2` pada 9600 baud, 8 data bit, tanpa paritas, dan 1 stop bit (`8N1`).
4. Mengendalikan pin DE/RE agar modul berganti antara mode kirim dan terima.
5. Membaca input register suhu dan kelembapan dari slave alamat `1` dengan pustaka ModbusMaster.
6. Mengolah data mentah bertanda dan skala pengukuran menjadi satuan °C serta %RH.
7. Mengirim hasil pengukuran dalam format JSON ke broker Mosquitto lokal melalui MQTT.
8. Menguji pemulihan otomatis Wi-Fi dan MQTT tanpa menghentikan pembacaan sensor.
9. Mendiagnosis kesalahan kabel A/B, alamat slave, timeout, dan CRC.

## 3. Dasar Teori Singkat

### RS-485 sebagai jalur komunikasi industri

RS-485 memakai sepasang kabel **A** dan **B**. Data berupa selisih tegangan kedua kabel sehingga lebih tahan gangguan daripada UART TTL dan sesuai untuk lingkungan bermotor atau berinverter. Pasangan ini bekerja secara **half-duplex**: kirim dan terima berlangsung bergantian, sehingga hanya satu perangkat boleh mengirim pada satu waktu.

Susun kabel secara **daisy-chain** dengan twisted pair, bukan bintang atau cabang panjang. Pisahkan dari kabel daya motor pada instalasi panel.

Pasang **terminasi 120 Ω antara A dan B hanya pada kedua ujung fisik bus** untuk menyerap pantulan sinyal. Periksa dahulu karena banyak modul RS-485 sudah memilikinya. Dua terminasi 120 Ω yang terpasang akan terukur sekitar 60 Ω antara A-B saat daya mati. Kabel sangat pendek kadang berfungsi tanpa terminasi, tetapi praktik ini tetap mengajarkan susunan yang benar. Resistor bias bus, jika diperlukan, cukup pada satu titik; terminasi dan bias berlebihan membebani jalur.

### Modbus RTU, master, dan slave

Modbus adalah aturan aplikasi di atas media komunikasi. **RTU** mengirim byte biner. ESP32 menjadi **master** yang meminta data, sedangkan XY-MD02 menjadi **slave** alamat `1` yang menjawab. Keduanya memakai `9600 8N1`. Satu permintaan membaca dua register sekaligus.

Frame permintaan Modbus RTU secara umum tersusun sebagai berikut.

| Bagian | Ukuran | Isi pada praktikum |
|---|---:|---|
| Alamat slave | 1 byte | `01` |
| Kode fungsi | 1 byte | `04` untuk input register |
| Alamat awal | 2 byte | `00 01` |
| Jumlah register | 2 byte | `00 02` |
| CRC | 2 byte | Byte rendah dikirim lebih dahulu |

Contoh frame lengkap permintaan tersebut adalah:

```text
01 04 00 01 00 02 20 0B
```

Jawaban normal berisi alamat slave, fungsi, jumlah byte data, isi register, lalu CRC. Contoh berikut menyatakan suhu mentah `0x00F6` atau 246 dan kelembapan mentah `0x0226` atau 550:

```text
01 04 04 00 F6 02 26 9B 0C
```

Setelah dibagi 10, hasilnya 24,6 °C dan 55,0 %RH. ModbusMaster menangani pembentukan permintaan, waktu tunggu, dan pemeriksaan frame.

### Fungsi 03, fungsi 04, dan penomoran register

Dua kelompok register yang dibahas adalah:

- **Fungsi `03` — Read Holding Registers**: membaca parameter atau konfigurasi.
- **Fungsi `04` — Read Input Registers**: membaca hasil pengukuran.

XY-MD02 pada jobsheet ini dibaca dengan **fungsi `04`**. Fungsi `03` dan `04` mengakses kelompok berbeda meskipun angka alamatnya sama.

| Data | Fungsi | Alamat protokol | Panjang | Skala |
|---|---|---:|---:|---|
| Suhu | `04` | `0x0001` | 1 register | Nilai bertanda dibagi 10, satuan °C |
| Kelembapan | `04` | `0x0002` | 1 register | Nilai dibagi 10, satuan %RH |

Satu register berisi 16 bit. Suhu negatif memakai bilangan **signed 16-bit**, sehingga program mengubah `uint16_t` menjadi `int16_t` sebelum pembagian. Kelembapan dibaca tanpa tanda.

Nomor referensi seperti `30001` berbeda dari alamat protokol `0x0000`; angka depan menunjukkan kelompok register. Periksa manual unit karena produk serupa dapat memiliki peta berbeda. Fungsi `03` untuk parameter alamat/baud hanya boleh mengikuti peta holding register resmi. Penulisan konfigurasi sembarangan dapat membuat slave sulit dihubungi.

### CRC dan kesalahan komunikasi

**CRC (Cyclic Redundancy Check)** mendeteksi perubahan bit. Modbus RTU memakai CRC-16 dengan nilai awal `0xFFFF` dan representasi polinomial `0xA001`. Penerima menghitung ulang CRC lalu membandingkannya dengan CRC yang diterima. **CRC low byte dikirim sebelum high byte**.

Kabel longgar, A/B terbalik, gangguan, serial berbeda, atau jawaban bersamaan dapat merusak CRC sehingga data wajib dibuang. Kode ModbusMaster yang berguna: `0x00` berhasil, `0xE2` timeout, dan `0xE3` CRC salah.

### Peran MAX3485/SP3485, DE/RE, dan Serial2

Modul **MAX3485 atau SP3485 3,3 V** menjadi pilihan utama untuk menerjemahkan UART ESP32 ke RS-485 karena level logikanya sesuai. **DI** menerima data dari TX, **RO** mengeluarkan data ke RX, **DE** mengaktifkan pengirim saat HIGH, dan **RE** mengaktifkan penerima saat LOW.

DE dan RE disatukan ke GPIO4. Callback `preTransmission()` dan `postTransmission()` mengatur arah secara otomatis. Setelah byte terkirim, `Serial2.flush()` menunggu FIFO UART selesai sebelum DE/RE kembali LOW. `Serial2` memakai RX2 GPIO16 dan TX2 GPIO17 pada 9600 baud; Serial Monitor memakai `Serial` 115200 baud agar pesan diagnosis terpisah. GPIO1/3 tidak digunakan karena merupakan UART0.

### MQTT dan JSON

MQTT adalah protokol publish-subscribe. ESP32 **mempublish** pesan ke broker Mosquitto; Node-RED, dashboard, atau `mosquitto_sub` dapat berlangganan. Topik mengikuti kontrak `pabrik/<area>/<perangkat>/<jenis>`, dengan jenis `telemetry`, `state`, `cmd`, `alarm`, atau `status`. Praktikum ini memakai:

- `pabrik/lab/xymd02/telemetry` untuk JSON pengukuran.
- `pabrik/lab/xymd02/status` untuk LWT retained berisi teks `online` atau `offline`.

Contoh telemetry dengan dua nilai ukur:

```json
{"ts_ms":125000,"slave":1,"temp_c":24.6,"rh_pct":55.0,"quality":"good"}
```

`ts_ms` berisi `millis()`, yaitu milidetik sejak ESP32 menyala. Ini cukup untuk praktikum, tetapi bukan waktu sebenarnya. Saat data disimpan ke InfluxDB di capstone, `ts_ms` harus berupa waktu epoch dari NTP (lihat `../capstone-mini-scada/TOPICS.md`, field `time_synced`). Field `quality` wajib diperiksa konsumen. Saat baca gagal, telemetry memakai `"quality":"fault"`, `"value":null`, `"unit":null`, dan kode error; angka pengukuran lama tidak dikirim sebagai data baru. Status **retained** dan Last Will menyimpan online serta mengumumkan offline saat klien terputus.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | ESP32-WROOM-32, Arduino core esp32 v3.x |
| 2 | Sensor XY-MD02 | 1 | Alamat slave 1, 9600 8N1, antarmuka RS-485 |
| 3 | Modul MAX3485/SP3485 TTL 3,3 V | 1 | Pilihan utama; berpin VCC, GND, DI, RO, DE, RE, A, B |
| 4 | Catu DC sensor | 1 | Sesuai label XY-MD02; contoh rangkaian memakai 12 VDC |
| 5 | Resistor 120 Ω | 1 atau 2 | Hanya bila belum tersedia pada ujung bus |
| 6 | Resistor 1 kΩ dan 2 kΩ | Masing-masing 1 | Hanya untuk alternatif modul MAX485 5 V |
| 7 | Kabel twisted pair | Secukupnya | Jalur A dan B |
| 8 | Kabel jumper dan breadboard/terminal | Secukupnya | Penghubung sisi TTL dan catu |
| 9 | Kabel USB data | 1 | Pemrograman ESP32 |
| 10 | Komputer | 1 | Arduino IDE dan Mosquitto |
| 11 | Router Wi-Fi 2,4 GHz | 1 | Satu jaringan dengan komputer broker |
| 12 | Multimeter | 1 | Pemeriksaan catu dan terminasi saat daya mati |

Versi acuan praktikum: **Arduino core esp32 v3.x, ModbusMaster v2.0.1, dan PubSubClient v2.8**. Kode lengkap di bagian 7 **sudah lolos kompilasi tanpa error dan tanpa warning** (Desember 2026) pada core esp32 **3.3.13** dan **4.0.0** dengan ModbusMaster 2.0.1 dan PubSubClient 2.8. Uji di hardware tetap perlu dilakukan sendiri. Modul **RS-485 TTL auto-direction 3,3 V** juga dapat digunakan tanpa DE/RE.

Sensor utama adalah XY-MD02. **PZEM-016 hanya opsional untuk latihan lanjutan** karena berhubungan dengan **220 VAC**; pemasangannya memerlukan guru/teknisi, isolasi yang sesuai, dan prosedur keselamatan listrik.

## Catatan Keselamatan

1. Matikan seluruh catu dan lepaskan USB sebelum memasang atau mengubah kabel. Periksa polaritas catu sensor sebelum dinyalakan.
2. Tegangan catu XY-MD02 harus mengikuti label dan datasheet unit. Contoh 12 VDC pada jobsheet ini tidak berlaku otomatis untuk setiap produk.
3. Jangan menghubungkan catu 12 V ke pin 3V3, GPIO, atau VCC modul. Sensor memperoleh daya dari catu eksternalnya sendiri.
4. GPIO ESP32 tidak toleran 5 V. Gunakan modul utama MAX3485/SP3485 pada 3,3 V. Jika memakai alternatif MAX485 5 V, RO wajib melewati pembagi 1 kΩ/2 kΩ atau level shifter sebelum ke GPIO16.
5. Jangan menyentuh rangkaian saat terminal longgar atau modul terasa panas. Matikan daya, lalu periksa hubungan singkat dan beban terminasi.
6. Praktikum memakai tegangan DC rendah. Pekerjaan pada 220 VAC atau panel 24 VDC industri hanya dilakukan di bawah pengawasan guru/teknisi dengan prosedur lockout-tagout.
7. Jika data ini nantinya dipakai pada mesin, pasang **e-stop hardwired** melalui safety relay dan rancang aktuator menuju keadaan aman saat daya atau komunikasi gagal. Perlindungan keselamatan mesin harus tetap bekerja secara mandiri dari Wi-Fi, MQTT, dan program monitoring.
8. Praktikum ini memakai Mosquitto **dengan akun dan kata sandi** (`allow_anonymous false`). Untuk jaringan produksi, tambahkan ACL topik, firewall, dan TLS (port 8883).
9. **Ukur dulu sebelum mencolok USB.** Ground catu 12 V sensor tersambung ke GND ESP32 dan berarti juga ke ground laptop, karena rangkaian ini tidak terisolasi. Sebelum mencolok kabel USB, pastikan dengan multimeter bahwa tidak ada tegangan 12 V yang nyasar ke pin 3V3, GPIO, atau GND.
10. Kalau memakai modul MAX485 5 V dan ESP32 hanya dicatu dari USB, tegangan pin VIN biasanya hanya sekitar 4,6 V setelah dioda pengaman. Angka ini sudah di bawah spesifikasi MAX485 (4,75–5,25 V), sehingga komunikasi bisa tidak stabil. Lebih baik pakai MAX3485 3,3 V.
11. **PZEM-016 (opsional):** alat ini terhubung langsung ke 220 VAC. Sekunder trafo arus (CT) **tidak boleh dibiarkan terbuka** saat kabel primer berarus, karena tegangannya bisa naik berbahaya. Pemasangan sisi AC hanya oleh guru atau teknisi berwenang.

## 5. Skema Rangkaian

Hubungan utama memakai modul MAX3485/SP3485 3,3 V berikut.

```text
ESP32 GPIO17 (TX2) ─────────────────────────────── DI modul
ESP32 GPIO16 (RX2) ─────────────────────────────── RO modul
ESP32 GPIO4 ───────────────────────────────────── DE dan RE modul
ESP32 3V3 ──────────────────────────────────────── VCC modul
ESP32 GND ──────────────────────────────────────── GND modul

A modul ─────────────── twisted pair ───────────── A XY-MD02
B modul ─────────────── twisted pair ───────────── B XY-MD02
Catu 12 V (+) ────────────────────────────────── V+ XY-MD02
Catu 12 V (0 V) ──────────────────────────────── GND XY-MD02
Catu 12 V (0 V) ──────────────────────────────── GND bersama

120 Ω antara A-B pada setiap ujung fisik bus jika belum ada terminasi.
```

### Tabel Koneksi Pin

Tabel utama mengacu pada kode: `PIN_RX2 = 16`, `PIN_TX2 = 17`, `PIN_DE_RE = 4`, dan `PAKAI_DE_RE = true`.

| No | Bagian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | GPIO17 / TX2 ESP32 | DI MAX3485/SP3485 | Data UART keluar |
| 2 | RO MAX3485/SP3485 | GPIO16 / RX2 ESP32 secara langsung | Kedua sisi memakai logika 3,3 V |
| 3 | GPIO4 ESP32 | DE dan RE yang disatukan | HIGH untuk kirim, LOW untuk terima |
| 4 | 3V3 ESP32 | VCC modul | Catu modul 3,3 V |
| 5 | GND ESP32 | GND modul | Referensi sisi TTL |
| 6 | A modul | A XY-MD02 | Twisted pair bersama B |
| 7 | B modul | B XY-MD02 | Jangan tertukar dengan A |
| 8 | V+ XY-MD02 | Positif catu DC sensor | Contoh +12 VDC, wajib cocok dengan label |
| 9 | GND/V− XY-MD02 | 0 V catu DC sensor | Catu sensor |
| 10 | 0 V catu DC sensor | GND ESP32 dan GND modul | Referensi bersama rangkaian non-isolasi |
| 11 | Resistor 120 Ω | Antara A dan B pada ujung bus | Hanya jika belum ada terminasi di ujung tersebut |

**Alternatif MAX485 5 V:** hubungkan VCC ke 5V/VIN, DI ke GPIO17, serta DE/RE ke GPIO4. RO wajib melalui resistor seri **1 kΩ** ke GPIO16 dan resistor **2 kΩ** dari GPIO16 ke GND. Pembagi menghasilkan sekitar `5 V × 2/(1+2) = 3,33 V`. Jangan menghubungkan RO MAX485 langsung ke ESP32.

Untuk **modul auto-direction 3,3 V**, hubungkan TXD ke GPIO17, RXD ke GPIO16, VCC/GND sesuai spesifikasi, dan A/B ke sensor. Ubah `PAKAI_DE_RE` menjadi `false`; pin lain dan kode tetap sama. Jika modul auto-direction bekerja pada 5 V, keluaran RXD juga wajib diturunkan ke 3,3 V.

Nama A dan B pada produk berbeda kadang mengikuti konvensi berlawanan. Mulailah dengan A ke A dan B ke B. Jika selalu timeout dan semua parameter sudah benar, matikan daya lalu coba tukar A/B sebagai langkah diagnosis. Ground bersama tetap diperlukan pada rangkaian non-isolasi ini.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE dan pustaka

1. Pasang paket board **esp32 by Espressif Systems versi 3.x** melalui Boards Manager.
2. Pilih **Tools → Board → esp32 → ESP32 Dev Module**.
3. Hubungkan ESP32 dengan kabel USB data dan pilih port yang sesuai.
4. Buka Library Manager, lalu pasang **ModbusMaster by Doc Walker v2.0.1**.
5. Pasang juga **PubSubClient by Nick O'Leary v2.8**.
6. `WiFi.h` sudah tersedia dalam paket board ESP32 sehingga tidak perlu dipasang terpisah.
7. Buka Serial Monitor dengan kecepatan **115200 baud**.

### B. Menyiapkan Mosquitto lokal

1. Pasang Mosquitto pada komputer praktikum dan jalankan layanannya.
2. Mosquitto 2.x hanya menerima koneksi lokal secara bawaan. Buat file kata sandi untuk akun `siswa_lab` (perintah ini akan meminta kata sandi; samakan dengan `PASS_MQTT` di kode):

   ```bash
   mosquitto_passwd -c passwd-lab siswa_lab
   ```

   Lalu buat berkas konfigurasi praktikum, misalnya `mosquitto-lab.conf`, dengan isi:

   ```text
   listener 1883 0.0.0.0
   allow_anonymous false
   password_file passwd-lab
   ```

3. Jalankan Mosquitto memakai konfigurasi tersebut sesuai sistem operasi, misalnya dari terminal:

   ```bash
   mosquitto -c mosquitto-lab.conf -v
   ```

4. Izinkan Mosquitto melalui firewall hanya pada profil jaringan privat laboratorium jika sistem memintanya.
5. Periksa alamat IP komputer, misalnya `192.168.1.10`. Alamat inilah yang dimasukkan ke `IP_BROKER` pada kode.
6. Berlangganan semua data mesin dari terminal lain:

   ```bash
   mosquitto_sub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t "pabrik/lab/xymd02/#" -v
   ```

7. Biarkan terminal subscriber terbuka untuk mengamati pesan JSON.

### C. Memeriksa dan merangkai perangkat

1. Matikan daya dan lepaskan USB.
2. Periksa datasheet XY-MD02. Pastikan alamat slave `1`, baud `9600`, format `8N1`, catu, serta alamat register sesuai tabel teori.
3. Periksa apakah modul sudah memiliki resistor 120 Ω. Tentukan terminasi hanya pada dua ujung bus.
4. Rakit hubungan pada **Tabel Koneksi Pin**. VCC modul utama wajib ke 3V3 dan RO langsung ke GPIO16. Satukan DE/RE ke GPIO4.
5. Jika memakai alternatif MAX485 5 V, pindahkan VCC ke 5V/VIN dan pasang pembagi 1 kΩ/2 kΩ pada RO sesuai petunjuk.
6. Periksa catu sensor, ground bersama, serta A/B dengan multimeter dan pengamatan visual.
7. Hidupkan catu sensor, kemudian hubungkan USB ESP32.

### D. Menyesuaikan dan mengunggah program

1. Salin seluruh kode pada bagian 7 ke sketch baru dan simpan sebagai `JS_M01_Modbus_RTU_RS485`.
2. Ganti `NAMA_WIFI` dan `PASSWORD_WIFI` dengan Wi-Fi 2,4 GHz praktikum.
3. Ganti angka pada `IP_BROKER` dengan alamat IP komputer Mosquitto.
4. Jika memakai modul auto-direction, ubah `PAKAI_DE_RE` menjadi `false` dan sesuaikan rangkaian seperti petunjuk.
5. Pastikan `ALAMAT_SLAVE`, `Serial2.begin(9600, SERIAL_8N1, ...)`, dan alamat register sudah sesuai sensor.
6. Klik **Verify**, kemudian **Upload**.
7. Buka Serial Monitor 115200 baud. Pesan Wi-Fi, MQTT, dan Modbus akan terlihat di sana.

### E. Menguji fungsi sistem

1. Tunggu pesan Wi-Fi dan MQTT terhubung, lalu amati JSON setiap 5 detik pada `pabrik/lab/xymd02/telemetry`.
2. Bandingkan hasil dengan alat ukur acuan. Hangatkan sensor menggunakan telapak tangan dan amati perubahan perlahan.
3. Matikan Wi-Fi sesaat. Modbus harus tetap terbaca di Serial Monitor; MQTT harus pulih setelah Wi-Fi hidup tanpa reset.
4. Hentikan lalu jalankan Mosquitto kembali. Amati reconnect dan status online.
5. Matikan daya sebelum mengubah kabel. Lepaskan A/B atau gunakan sementara alamat slave `2` untuk mengamati timeout, lalu kembalikan pengaturan.
6. Catat hasil pada tabel pengamatan.

## 7. Kode Program Lengkap

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
#include <ModbusMaster.h>

const char* NAMA_WIFI = "NAMA_WIFI";
const char* PASSWORD_WIFI = "PASSWORD_WIFI";
const char* USER_MQTT = "siswa_lab";
const char* PASS_MQTT = "GANTI_PASSWORD_MQTT";

byte IP_BROKER[] = {192, 168, 1, 10};
const uint16_t PORT_MQTT = 1883;
const char* ID_KLIEN = "esp32-lab-xymd02";
const char* TOPIK_TELEMETRY = "pabrik/lab/xymd02/telemetry";
const char* TOPIK_STATUS = "pabrik/lab/xymd02/status";

const int PIN_RX2 = 16;
const int PIN_TX2 = 17;
const int PIN_DE_RE = 4;
const bool PAKAI_DE_RE = true;

const uint8_t ALAMAT_SLAVE = 1;
const uint16_t REGISTER_SUHU = 0x0001;
const uint16_t JUMLAH_REGISTER = 2;

const unsigned long INTERVAL_BACA = 5000;
const unsigned long INTERVAL_WIFI = 10000;
const unsigned long INTERVAL_MQTT = 5000;

WiFiClient klienJaringan;
PubSubClient mqtt(klienJaringan);
ModbusMaster node;

unsigned long waktuBacaSebelumnya = 0;

void sebelumKirim() {
  if (PAKAI_DE_RE) {
    digitalWrite(PIN_DE_RE, HIGH);
  }
}

void sesudahKirim() {
  Serial2.flush();
  if (PAKAI_DE_RE) {
    digitalWrite(PIN_DE_RE, LOW);
  }
}

void kelolaWiFi(unsigned long sekarang) {
  static unsigned long waktuCobaWiFi = 0;
  static bool wifiSebelumnya = false;
  bool wifiAktif = WiFi.status() == WL_CONNECTED;

  if (wifiAktif) {
    if (!wifiSebelumnya) {
      Serial.print("Wi-Fi terhubung. IP ESP32: ");
      Serial.println(WiFi.localIP());
    }
    wifiSebelumnya = true;
    return;
  }

  if (wifiSebelumnya) {
    Serial.println("Wi-Fi terputus; pembacaan Modbus tetap berjalan.");
  }
  wifiSebelumnya = false;

  if (sekarang - waktuCobaWiFi >= INTERVAL_WIFI) {
    waktuCobaWiFi = sekarang;
    Serial.println("Mencoba menghubungkan Wi-Fi...");
    WiFi.disconnect();
    WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);
  }
}

void kelolaMqtt(unsigned long sekarang) {
  static unsigned long waktuCobaMqtt = 0;

  if (mqtt.connected()) {
    return;
  }
  if (sekarang - waktuCobaMqtt < INTERVAL_MQTT) {
    return;
  }

  waktuCobaMqtt = sekarang;
  Serial.print("Menghubungkan MQTT... ");

  bool berhasil = mqtt.connect(
    ID_KLIEN, USER_MQTT, PASS_MQTT,
    TOPIK_STATUS, 1, true, "offline"
  );

  if (berhasil) {
    Serial.println("berhasil.");
    mqtt.publish(TOPIK_STATUS, "online", true);
  } else {
    Serial.print("gagal, rc=");
    Serial.println(mqtt.state());
  }
}

void tampilkanHasil(float suhu, float kelembapan) {
  Serial.print("Suhu: ");
  Serial.print(suhu, 1);
  Serial.print(" C | Kelembapan: ");
  Serial.print(kelembapan, 1);
  Serial.println(" %RH");
}

void kirimTelemetryGood(float suhu, float kelembapan, unsigned long tsMs) {
  char payload[192];
  int panjang = snprintf(
    payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"slave\":%u,"
    "\"temp_c\":%.1f,\"rh_pct\":%.1f,\"quality\":\"good\"}",
    tsMs, (unsigned)ALAMAT_SLAVE, suhu, kelembapan
  );

  if (panjang > 0 && panjang < (int)sizeof(payload)) {
    if (!mqtt.publish(TOPIK_TELEMETRY, payload)) {
      Serial.println("Publish data gagal; periksa koneksi dan buffer MQTT.");
    }
  }
}

void kirimTelemetryFault(uint8_t kodeError, unsigned long tsMs) {
  char payload[192];
  int panjang = snprintf(
    payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"slave\":%u,\"value\":null,"
    "\"unit\":null,\"quality\":\"fault\",\"error\":\"modbus_0x%02X\"}",
    tsMs, (unsigned)ALAMAT_SLAVE, (unsigned)kodeError
  );

  if (panjang > 0 && panjang < (int)sizeof(payload)) {
    mqtt.publish(TOPIK_TELEMETRY, payload);
  }
}

void bacaDanKirim() {
  unsigned long tsMs = millis();
  node.clearResponseBuffer();
  uint8_t hasil = node.readInputRegisters(
    REGISTER_SUHU, JUMLAH_REGISTER
  );

  if (hasil == node.ku8MBSuccess) {
    uint16_t mentahSuhu = node.getResponseBuffer(0);
    uint16_t mentahKelembapan = node.getResponseBuffer(1);

    int16_t suhuBertanda = (int16_t)mentahSuhu;
    float suhu = suhuBertanda / 10.0;
    float kelembapan = mentahKelembapan / 10.0;

    if (suhu < -40.0 || suhu > 125.0 ||
        kelembapan < 0.0 || kelembapan > 100.0) {
      Serial.println("Data di luar rentang; pembacaan ditolak.");
      if (mqtt.connected()) {
        kirimTelemetryFault(0xFF, tsMs);
      }
      return;
    }

    tampilkanHasil(suhu, kelembapan);
    if (mqtt.connected()) {
      kirimTelemetryGood(suhu, kelembapan, tsMs);
    }
  } else {
    Serial.print("Modbus gagal, kode: 0x");
    Serial.println(hasil, HEX);
    if (mqtt.connected()) {
      kirimTelemetryFault(hasil, tsMs);
    }
  }
}

void setup() {
  Serial.begin(115200);

  if (PAKAI_DE_RE) {
    pinMode(PIN_DE_RE, OUTPUT);
    digitalWrite(PIN_DE_RE, LOW);
  }

  Serial2.begin(9600, SERIAL_8N1, PIN_RX2, PIN_TX2);
  node.begin(ALAMAT_SLAVE, Serial2);
  node.preTransmission(sebelumKirim);
  node.postTransmission(sesudahKirim);

  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);

  mqtt.setSocketTimeout(2);  // detik; bawaan PubSubClient 15 s
  mqtt.setServer(IP_BROKER, PORT_MQTT);
  mqtt.setBufferSize(512);

  Serial.println("JS-M01 Modbus RTU RS-485 ke MQTT siap.");
}

void loop() {
  unsigned long sekarang = millis();

  kelolaWiFi(sekarang);

  if (WiFi.status() == WL_CONNECTED) {
    kelolaMqtt(sekarang);
    mqtt.loop();
  }

  if (sekarang - waktuBacaSebelumnya >= INTERVAL_BACA) {
    waktuBacaSebelumnya = sekarang;
    bacaDanKirim();
  }
}
```

### Cara Kerja Program

1. `Serial2` bekerja pada 9600 8N1. Jika `PAKAI_DE_RE` bernilai `true`, callback mengatur GPIO4. `Serial2.flush()` menunggu seluruh byte keluar sebelum mode terima diaktifkan kembali.
2. `readInputRegisters(0x0001, 2)` meminta dua register dengan fungsi `04`. Buffer `0` berisi suhu dan buffer `1` berisi kelembapan.
3. Konversi `int16_t` mempertahankan suhu negatif; pembagian `10.0` menerapkan skala. Nilai di luar rentang ditolak dengan kode lokal `0xFF`, bukan kode ModbusMaster.
4. `snprintf` membentuk telemetry berisi `ts_ms` dan `quality` tanpa ArduinoJson, serta memeriksa agar payload tidak terpotong.
5. Selisih `millis()` menjadwalkan pembacaan serta reconnect Wi-Fi/MQTT dan tetap aman saat overflow. `loop()` bebas `delay()` panjang.
6. Transaksi ModbusMaster bersifat sinkron sampai jawaban atau timeout internal tiba. Jeda timeout dapat menahan tugas lain, tetapi interval monitoring praktikum ini cukup panjang untuk mengamatinya.
7. Modbus tetap dibaca saat Wi-Fi putus; publish menunggu MQTT terhubung. Data baru terkirim setelah koneksi pulih tanpa reset.
8. Last Will `offline`, retained `online`, dan `quality` membedakan gangguan MQTT dari kegagalan sensor.

## 8. Tabel Pengamatan

Isi tabel berdasarkan hasil praktikum.

| No | Kondisi pengujian | Kode Modbus | Suhu (°C) | RH (%) | JSON diterima | Keterangan |
|---:|---|---|---:|---:|---|---|
| 1 | Pembacaan pertama yang berhasil |  |  |  |  |  |
| 2 | Setelah berjalan 1 menit |  |  |  |  |  |
| 3 | Sensor dihangatkan dengan telapak tangan |  |  |  |  |  |
| 4 | Wi-Fi dimatikan sementara |  |  |  |  |  |
| 5 | Wi-Fi dan MQTT pulih |  |  |  |  |  |
| 6 | A/B dilepas saat daya mati lalu diuji |  |  |  |  |  |
| 7 | Alamat slave salah untuk pengujian |  |  |  |  |  |
| 8 | Rangkaian dan alamat dikembalikan |  |  |  |  |  |

Alamat IP broker: ........................................................

Alamat IP ESP32: .........................................................

Topik telemetry: ..........................................................

Contoh JSON dengan `quality:"good"` yang diterima:

```text
................................................................................
```

Contoh pesan error dan dugaan penyebabnya:

```text
................................................................................
................................................................................
```

## 9. Pertanyaan

1. Mengapa RS-485 menggunakan dua kabel diferensial dan lebih sesuai untuk lingkungan industri daripada kabel UART TTL panjang?
2. Apa perbedaan fungsi `03` dan `04`? Mengapa kode utama menggunakan `readInputRegisters()`?
3. Susunlah arti setiap byte pada frame permintaan `01 04 00 01 00 02 20 0B`.
4. Mengapa CRC low byte dikirim sebelum high byte, dan apa yang harus dilakukan ketika CRC jawaban tidak cocok?
5. Mengapa DE dan RE dapat disatukan pada GPIO4? Apa keadaan pin ketika master menunggu jawaban?
6. Mengapa suhu mentah perlu dikonversi ke `int16_t` sebelum dibagi 10?
7. Apa akibatnya jika resistor 120 Ω dipasang pada setiap modul di sepanjang bus?
8. Bagaimana program tetap membaca sensor ketika Wi-Fi terputus? Jelaskan alur pada `loop()`.
9. Mengapa konsumen MQTT harus memeriksa `quality` dan `ts_ms` sebelum menyimpan data ke database?

## Tantangan Level Raja

Kerjakan minimal satu tantangan dan buktikan melalui Serial Monitor, pesan MQTT, atau dashboard.

1. **Dua slave dalam satu bus.** Tambahkan sensor kedua dengan alamat unik dan polling bergiliran. Kirim keduanya ke `pabrik/lab/xymd02/telemetry` dengan field `slave` yang berbeda. Jelaskan mengapa dua slave tidak boleh memakai alamat sama.
2. **Analis kualitas komunikasi.** Catat transaksi berhasil, timeout, dan CRC error. Kirim metrik sebagai telemetry dengan `ts_ms` dan `quality`. Uji kabel normal serta A/B longgar, lalu hitung persentase keberhasilan selama 10 menit.
3. **Dashboard SCADA mini.** Buat alur Node-RED yang berlangganan `pabrik/lab/xymd02/telemetry`, memeriksa `quality`, dan menampilkan suhu/RH. Terbitkan `pabrik/lab/xymd02/alarm` dengan `ts_ms`, `value:"stale"`, `unit:null`, dan `quality:"fault"` jika data tidak diterima selama 15 detik. Bedakan sensor fault, MQTT offline, dan data basi berdasarkan `ts_ms`.
4. **Konfigurasi fungsi 03 dengan aman.** Berdasarkan manual resmi unit sensor, baca holding register alamat slave dan baud rate memakai `readHoldingRegisters()`. Catat alamat register dan nilai awal sebelum mencoba perubahan. Nilai tertinggi diberikan jika konfigurasi dapat dikembalikan dan kedua pengaturan dibuktikan lewat pembacaan ulang.

Kriteria berhasil: rangkaian aman, `loop()` tanpa penundaan panjang, topik dan payload sesuai kontrak, error tidak menjadi angka palsu, dan koneksi pulih tanpa reset.

## 10. Kesimpulan

Tuliskan kesimpulan hasil praktikum tentang frame, rangkaian RS-485, kode Modbus, dan JSON yang diterima broker.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| Selalu kode `0xE2` atau timeout | Alamat/baud salah, A/B terbalik, sensor tanpa daya, DE/RE salah, atau kabel putus | Matikan daya; periksa parameter, catu, A/B, GPIO4, dan sambungan. Uji tukar A/B setelah semua parameter benar |
| Kode `0xE3` atau CRC error | Gangguan, baud tidak cocok, kabel panjang bercabang, terminasi berlebihan/kurang, atau dua slave menjawab bersamaan | Periksa 9600 8N1, alamat unik, twisted pair, daisy-chain, dan terminasi hanya di dua ujung |
| Suhu negatif menjadi angka sangat besar | Data bertanda dibaca sebagai `uint16_t` | Gunakan konversi `(int16_t)mentahSuhu` sebelum dibagi 10 |
| Suhu dan RH sepuluh kali terlalu besar | Skala sensor belum diterapkan | Bagi nilai mentah dengan `10.0`; cocokkan kembali dengan manual unit |
| Fungsi `03` menghasilkan exception | Suhu/RH berada pada input register atau alamat tidak sesuai | Gunakan fungsi `04` dan alamat `0x0001` sesuai peta praktikum |
| Data berhasil dibaca di serial tetapi tidak ada pesan MQTT | Broker/IP salah, Wi-Fi putus, port tertutup, atau Mosquitto hanya menerima koneksi lokal | Periksa IP, listener 1883, firewall privat, Serial Monitor, dan `mosquitto_sub` |
| MQTT gagal dengan `rc=-2` | Koneksi jaringan ke broker gagal | Ping/periksa IP broker, pastikan satu jaringan, layanan Mosquitto aktif, dan port 1883 dapat diakses |
| Publish sering gagal | Koneksi terputus atau payload melebihi buffer PubSubClient | Pertahankan `setBufferSize(512)`, periksa `mqtt.connected()`, dan ukuran JSON |
| ESP32 menerima data acak atau rusak | RO MAX485 5 V masuk langsung, ground terlepas, atau RX/TX tertukar | Matikan daya; gunakan modul 3,3 V atau pasang pembagi RO, ground bersama, RO ke GPIO16, dan DI ke GPIO17 |
| Modul auto-direction tidak bekerja dengan pengaturan awal | `PAKAI_DE_RE` atau level tegangan belum sesuai | Gunakan modul 3,3 V, ubah menjadi `false`, dan sesuaikan kabel RX/TX sesuai manual modul |
| Komunikasi berhenti setelah kabel ditambah | Topologi bintang, stub panjang, atau terminasi tidak tepat | Gunakan daisy-chain, pendekkan cabang, dan ukur resistansi A-B saat daya mati |
| Subscriber menerima status offline | ESP32/broker terputus atau ID klien dipakai dua perangkat | Gunakan ID klien unik dan amati proses auto-reconnect pada serial |
| Program tidak dapat dikompilasi | Board/pustaka salah atau versi berbeda | Pilih core esp32 v3.x, ESP32 Dev Module, ModbusMaster v2.0.1, dan PubSubClient v2.8 |
| Nilai tetap atau berbeda jauh dari acuan | Ventilasi sensor tertutup, sensor belum stabil, skala/register varian berbeda, atau alat acuan berbeda lokasi | Tunggu stabil, beri ventilasi, bandingkan berdampingan, dan cocokkan datasheet unit |

## 12. Sumber

1. Modbus Organization, *Modbus Application Protocol Specification V1.1b3* — fungsi, register, exception, dan susunan protokol:  
   https://modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf
2. Modbus Organization, *Modbus over Serial Line Specification and Implementation Guide V1.02* — RTU, CRC, pengkabelan, dan terminasi:  
   https://modbus.org/docs/Modbus_over_serial_line_V1_02.pdf
3. Doc Walker, *ModbusMaster* — API `readInputRegisters`, `readHoldingRegisters`, callback transmisi, dan kode hasil:  
   https://github.com/4-20ma/ModbusMaster
4. Nick O'Leary, *PubSubClient* — koneksi, publish, Last Will, dan buffer MQTT:  
   https://pubsubclient.knolleary.net/
5. Espressif Systems, *Arduino ESP32 UART API* — penggunaan `HardwareSerial`/`Serial2`:  
   https://docs.espressif.com/projects/arduino-esp32/en/latest/api/uart.html
6. Eclipse Mosquitto, dokumentasi broker dan alat `mosquitto_sub`:  
   https://mosquitto.org/documentation/
7. Datasheet dan manual XY-MD02 yang disertakan dengan unit praktikum — catu, peta register, skala, serta konfigurasi slave. Gunakan dokumen yang sesuai revisi perangkat.
