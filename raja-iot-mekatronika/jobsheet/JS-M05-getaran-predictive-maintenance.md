# JS-M05 — Monitoring Getaran untuk Predictive Maintenance

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 4–6 × 45 menit |
| Nama/NIS | ........................................................ |
| Kelompok | ........................................................ |
| Board | ESP32 DevKit V1, Arduino core ESP32 v3.x (kode lolos kompilasi tanpa error/warning pada core 3.3.13 dan 4.0.0, arduinoFFT 2.0.4, PubSubClient 2.8; belum diuji di hardware) |
| Area/perangkat MQTT | `lab` / `getaran1` |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Memasang akselerometer MPU6050 pada rumah motor dengan orientasi yang jelas dan sambungan I2C yang benar.
2. Mengambil data percepatan sekitar 1.000 sampel per detik tanpa `delay()` panjang di dalam `loop()`.
3. Menghitung nilai RMS getaran setelah komponen DC dan gravitasi dihilangkan.
4. Mengolah 1024 sampel menggunakan FFT dengan pustaka arduinoFFT v2 untuk memperoleh frekuensi dominan dan estimasi amplitudonya.
5. Menjelaskan hubungan pola getaran dengan imbalance, misalignment, dan kerusakan bearing tanpa langsung menganggap satu puncak FFT sebagai diagnosis pasti.
6. Menjelaskan batas Nyquist, resolusi frekuensi, aliasing, serta keterbatasan MPU6050 untuk pengukuran getaran industri.
7. Membandingkan RMS dengan baseline kondisi sehat dan mengirim tingkat `normal`, `waspada`, atau `bahaya` melalui MQTT.
8. Menghubungkan hasil praktikum dengan konsep evaluasi getaran ISO 10816/20816, sekaligus memahami bahwa ambang pada jobsheet ini hanya contoh pembelajaran.
9. Membangun program dengan auto-reconnect Wi-Fi dan MQTT yang tetap menjalankan pengukuran saat jaringan terputus.

## 3. Dasar Teori Singkat

### Predictive maintenance dan baseline

**Predictive maintenance** atau perawatan prediktif bertujuan memperkirakan perubahan kondisi mesin dari data, lalu menentukan waktu perawatan sebelum kerusakan berat terjadi. Pada monitoring getaran, yang penting bukan hanya alarm sesaat. Kita perlu mengamati **tren**: apakah RMS terus naik, apakah muncul puncak frekuensi baru, dan apakah perubahan terjadi pada putaran serta beban yang sama.

**Baseline** adalah sidik jari getaran saat mesin dinyatakan sehat. Baseline sebaiknya diambil setelah pemasangan sensor benar, mesin berada pada putaran dan beban kerja normal, suhu kerja cukup stabil, serta tidak ada keluhan mekanis. Jika putaran, beban, posisi sensor, atau cara pemasangan berubah, baseline lama belum tentu layak dipakai.

Program ini memakai `BASELINE_RMS_G` sebagai pembanding. Nilainya wajib diganti berdasarkan pengukuran motor praktikum. Jangan mengambil baseline ketika motor sudah rusak karena kondisi abnormal nanti dianggap normal oleh program.

### Akselerometer MPU6050

MPU6050 mengukur percepatan pada tiga sumbu melalui bus I2C. Pada praktikum ini hanya sumbu **Z** yang diolah. Modul ditempelkan pada rumah motor sehingga sumbu Z searah arah radial yang dipilih. Satu sumbu cukup untuk mempelajari alur pengolahan, tetapi tidak dapat menggambarkan seluruh arah getaran mesin.

Sensor membaca percepatan statis gravitasi bersama getaran mesin. Jika data langsung dihitung, nilai sekitar 1 g dapat mendominasi hasil walaupun motor bergetar lemah. Karena itu program mengurangi setiap sampel dengan rata-rata satu blok:

\[
a_{ac}[n] = a_z[n] - \overline{a_z}
\]

Nilai RMS dihitung dari sinyal AC tersebut:

\[
a_{RMS} = \sqrt{\frac{1}{N}\sum_{n=0}^{N-1}a_{ac}[n]^2}
\]

Satuan yang digunakan adalah **g**, yaitu percepatan relatif terhadap gravitasi. Nilai 1 g setara dengan sekitar 9,80665 m/s². RMS merepresentasikan energi sinyal secara umum, tetapi tidak menunjukkan frekuensi penyebabnya.

### FFT, frekuensi dominan, dan amplitudo

**Fast Fourier Transform (FFT)** mengubah data dari ranah waktu menjadi ranah frekuensi. Dengan kata lain, FFT membantu melihat getaran sebagai kumpulan komponen sinusoidal. Praktikum ini memakai 1024 sampel dan frekuensi sampling 1000 Hz sehingga:

- durasi satu blok sekitar 1,024 detik;
- resolusi bin frekuensi sekitar `1000 / 1024 = 0,9766 Hz`;
- puncak terbesar setelah bin awal diabaikan dianggap sebagai **frekuensi dominan**.

Program memakai jendela **Hann** untuk mengurangi kebocoran spektral akibat potongan blok yang tidak tepat pada batas perioda. Amplitudo puncak diperkirakan dari magnitudo FFT dengan koreksi satu sisi dan faktor penguatan jendela Hann. Hasilnya tetap berupa estimasi karena dipengaruhi noise, posisi puncak di antara bin, redaman filter sensor, dan kualitas pemasangan.

Amplitudo dominan dalam jobsheet ini adalah estimasi **amplitudo puncak percepatan dalam g**, bukan RMS dan bukan kecepatan getaran dalam mm/s.

### Nyquist, aliasing, dan filter

**Batas Nyquist** adalah setengah frekuensi sampling. Dengan sampling 1000 Hz, batas teoritisnya 500 Hz. Komponen di atas batas itu dapat terlipat ke frekuensi lain atau **aliasing**, sehingga tampak seperti getaran yang sebenarnya tidak ada.

MPU6050 dikonfigurasi dengan DLPF `0`, yang memberikan bandwidth akselerometer sekitar **260 Hz**. Karena DLPF `0` membuat keluaran giroskop internal berjalan 8 kHz, register pembagi sampling diisi `7` agar laju internal menjadi `8.000 / (1 + 7) = 1.000 Hz`. Filter dengan bandwidth 260 Hz membantu meredam komponen tinggi, tetapi bukan filter anti-aliasing ideal dengan tepi tajam pada 500 Hz.

Analisis amplitudo pada praktikum ini hanya dianggap valid di bawah bandwidth tersebut. Program memberi margin dan membatasi pencarian puncak sampai **250 Hz**; bin 250–500 Hz tidak dipakai untuk menentukan frekuensi dominan. Puncak mendekati batas filter tetap dapat terbaca lebih kecil daripada kondisi sebenarnya.

Satu blok 1024 sampel diambil dalam fase khusus berbasis `micros()`. Selama blok berlangsung tidak ada MQTT, reconnect Wi-Fi, FFT, atau `delay()`. Pelayanan jaringan baru dilakukan setelah blok selesai. Cara ini menjaga interval sampling lebih konsisten, tetapi masih berbasis busy-wait dan bukan timer perangkat keras yang disinkronkan dengan interrupt sensor. Blok dibatalkan jika pembacaan terlambat melewati slot 1 ms.

### Alternatif ADXL345 melalui SPI

**ADXL345 melalui SPI** merupakan alternatif yang lebih baik untuk bandwidth dan throughput lebih tinggi. Sensor ini menyediakan keluaran sampai 3.200 Hz dan bandwidth sekitar 1.600 Hz, sedangkan SPI menghindari bottleneck I2C. Noise, mounting, catu, dan kalibrasi tetap harus diperhitungkan. Rangkaian SPI-nya tidak tercakup dalam jobsheet ini.

### Petunjuk pola kerusakan mekanis

Frekuensi putaran poros atau **1×** dapat dihitung sebagai `RPM / 60`. Contohnya, motor 1.800 RPM mempunyai frekuensi putaran 30 Hz. Beberapa petunjuk awal yang umum dipakai adalah:

- **Imbalance:** sering memperbesar komponen 1× pada arah radial akibat distribusi massa rotor yang tidak seimbang.
- **Misalignment:** dapat memunculkan 1× dan 2×, kadang disertai harmonik serta getaran aksial. Pola berbeda bergantung pada jenis kopling dan arah ketidaksejajaran.
- **Bearing:** dapat menghasilkan frekuensi karakteristik cacat, harmonik, dan energi frekuensi tinggi. Kerusakan awal sering memerlukan rentang frekuensi lebih tinggi, sensor yang lebih baik, dan teknik envelope demodulation.
- **Kelonggaran mekanis:** dapat memunculkan banyak harmonik dari frekuensi putaran.

Petunjuk tersebut bukan diagnosis otomatis. Satu puncak 1× belum membuktikan imbalance karena resonansi, gaya elektromagnetik, beban, atau pemasangan sensor juga dapat memengaruhi spektrum. Diagnosis perlu data beberapa arah, putaran, beban, riwayat mesin, dan pemeriksaan fisik oleh teknisi.

### Kaitan konseptual dengan ISO 10816/20816

ISO 10816 dan penerus/pengelompokan barunya pada seri ISO 20816 memberi kerangka evaluasi getaran mesin berdasarkan pengukuran pada bagian mesin yang sesuai, jenis dan daya mesin, fondasi atau penyangga, posisi pengukuran, serta kriteria evaluasi yang relevan. Banyak evaluasi tingkat keparahan mesin menggunakan **kecepatan getaran RMS dalam mm/s** pada pita frekuensi yang ditentukan.

Jobsheet ini mengukur **percepatan RMS dalam g pada satu sumbu** dan membandingkannya dengan baseline sendiri. Angka pengali 1,5 dan 2,5 pada kode hanyalah contoh untuk latihan membuat tiga tingkat alarm. **Angka tersebut bukan ambang ISO dan hasil program tidak boleh diklaim sebagai penetapan zona ISO.** Mengubah percepatan menjadi kecepatan memerlukan integrasi sinyal, pemilihan pita frekuensi, filtering, dan penanganan offset yang benar. Evaluasi resmi harus mengacu pada bagian standar yang sesuai dan berlaku, alat terkalibrasi, prosedur pengukuran, serta penilaian teknisi yang kompeten.

### MQTT pada monitoring mesin

MQTT mengirim data melalui broker Mosquitto lokal dengan pola kontrak bersama `pabrik/<area>/<perangkat>/<jenis>`. Perangkat ini memakai basis `pabrik/lab/getaran1` dan jenis `telemetry`, `state`, `alarm`, serta `status`; `cmd` tidak digunakan karena praktik hanya monitoring.

Topik `status` membawa teks `online` atau `offline` secara *retained*. Nilai `offline` dipasang sebagai Last Will sehingga broker mengirimkannya jika koneksi perangkat terputus tidak normal. Topik `state` dan `alarm` juga *retained*, sedangkan `telemetry` tidak.

Payload selain `status` berformat JSON dengan `ts_ms`, `value`, `unit`, dan `quality`. Nilai `ts_ms` berasal dari `millis()` ESP32, bukan epoch. Kualitas hanya `good` atau `fault`. Contoh telemetri dengan `value` berupa RMS dan field tambahan hasil FFT:

```json
{"ts_ms":125000,"value":0.083,"unit":"g","dominant_freq_hz":30.27,"dominant_amplitude_g":0.041,"baseline_ratio":1.04,"quality":"good"}
```

MQTT pada jobsheet ini hanya untuk monitoring. Sistem keselamatan motor tidak boleh bergantung pada Wi-Fi, broker, atau dashboard.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | ESP32-WROOM-32 |
| 2 | Modul MPU6050/GY-521 | 1 | Akselerometer dan giroskop I2C |
| 3 | Motor DC kecil dan rumah/dudukan motor | 1 | Gunakan tegangan rendah dan pelindung bagian berputar |
| 4 | Catu daya motor dan driver yang sesuai | 1 | Driver hanya untuk praktik motor, tidak dikendalikan sketch |
| 5 | Kabel jumper pendek | 4 | SDA, SCL, VCC, dan GND |
| 6 | Bracket atau perekat sensor yang sesuai | 1 | Pemasangan kaku tanpa menghalangi pendinginan motor |
| 7 | Kabel USB data | 1 | Pemrograman ESP32 |
| 8 | Komputer | 1 | Arduino IDE, core ESP32 v3.x, dan Mosquitto |
| 9 | Router/hotspot 2,4 GHz | 1 | ESP32 dan broker berada pada jaringan yang sama |
| 10 | Pelindung mata dan pelindung mekanis | 1 | Sesuai prosedur praktik di bengkel |

Pustaka `WiFi`, `Wire`, serta dukungan board ESP32 sudah tersedia melalui core ESP32. Versi acuan praktikum ini adalah:

| Komponen perangkat lunak | Versi yang dipakai |
|---|---|
| Core `esp32 by Espressif Systems` | **3.x** |
| PubSubClient karya Nick O'Leary | **2.8.x** |
| arduinoFFT | **2.x**, memakai API `ArduinoFFT<float>` |

Pasang PubSubClient dan arduinoFFT melalui Library Manager sesuai versi acuan tersebut.

## Catatan Keselamatan

1. Matikan motor, lepaskan sumber daya, dan terapkan prosedur lockout-tagout sebelum memasang sensor atau mengubah kabel. Untuk mesin 220 VAC, pekerjaan hanya dilakukan oleh guru/teknisi berwenang setelah sumber diisolasi dan ketegangan listrik diverifikasi dengan alat yang sesuai.
2. Praktik awal sebaiknya memakai motor DC tegangan rendah berpelindung. Jangan memegang poros, kopling, kipas, atau rumah motor yang sedang berputar. Ikat rambut dan hindari pakaian serta kabel yang longgar.
3. Pasang MPU6050 dan seluruh kabel sebelum motor dinyalakan. Sensor tidak boleh menyentuh bagian berputar, terminal bertegangan, atau permukaan yang terlalu panas.
4. GPIO ESP32 hanya bertegangan 3,3 V. Berikan VCC MPU6050 3,3 V sesuai tabel. Jangan menghubungkan SDA/SCL langsung ke rangkaian 5 V atau 24 V.
5. Pisahkan catu motor dari jalur logika dan pastikan rujukan GND sesuai desain driver yang digunakan. Jangan menarik daya motor dari pin 3V3 ESP32.
6. E-stop harus berupa rangkaian keselamatan terpasang langsung yang memutus sumber bahaya secara fail-safe. Tombol dashboard, MQTT, dan ESP32 pada jobsheet ini **bukan pengganti e-stop**, kontaktor keselamatan, atau relay pengaman.
7. Program tidak mengendalikan motor. Jika praktik dikembangkan menjadi kontrol, kondisi komunikasi putus harus menuju keadaan aman dan restart tidak boleh menyalakan motor secara otomatis.
8. Jangan sengaja melonggarkan baut, merusak bearing, atau membuat ketidakseimbangan berbahaya untuk memperoleh alarm. Gunakan motor latih berpelindung dan metode simulasi yang disetujui guru.

## 5. Skema Rangkaian

Rangkaian terdiri atas ESP32 dan MPU6050 melalui I2C. Motor memiliki rangkaian catu/driver sendiri dan tidak dihubungkan ke pin kontrol pada sketch ini.

```text
ESP32 DevKit V1                 MPU6050
     3V3  ------------------------ VCC
     GND  ------------------------ GND
 GPIO 21  ------------------------ SDA
 GPIO 22  ------------------------ SCL
```

### Tabel Koneksi Pin

| No | Pin MPU6050 | Terhubung ke ESP32 | Fungsi |
|---:|---|---|---|
| 1 | VCC | 3V3 | Catu daya modul 3,3 V |
| 2 | GND | GND | Referensi bersama |
| 3 | SDA | GPIO21 | Data I2C, sesuai `PIN_SDA` |
| 4 | SCL | GPIO22 | Clock I2C, sesuai `PIN_SCL` |

Pin AD0 tidak perlu dihubungkan sehingga alamat modul yang umum adalah `0x68`. Jangan menghubungkan AD0 ke 3V3 karena alamat berubah menjadi `0x69` dan kode harus disesuaikan. Pin XDA, XCL, dan INT tidak digunakan. Banyak modul GY-521 sudah memiliki resistor pull-up I2C; periksa modul yang dipakai sebelum menambahkan resistor lain.

Arahkan sumbu Z sensor secara radial terhadap rumah motor. Pemasangan dengan double tape tebal atau kabel yang bergetar dapat meredam komponen tertentu dan menghasilkan resonansi tambahan. Gunakan dudukan yang kaku, ringan, dan aman.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE

1. Pasang **esp32 by Espressif Systems versi 3.x** melalui Boards Manager.
2. Pilih **Tools → Board → esp32 → ESP32 Dev Module** untuk ESP32 DevKit V1.
3. Hubungkan board dengan kabel USB data, pilih port yang sesuai, lalu atur Serial Monitor ke **115200 baud**.
4. Melalui Library Manager, pasang **PubSubClient versi 2.8.x** karya Nick O'Leary.
5. Pasang **arduinoFFT versi 2.x**. Kode ini memakai template `ArduinoFFT<float>` dan enum API v2; pastikan bukan versi lama yang memakai bentuk API berbeda.

### B. Menyiapkan Mosquitto lokal

1. Pasang dan jalankan Mosquitto pada komputer yang terhubung ke jaringan praktikum.
2. Untuk jaringan laboratorium yang terisolasi, listener lokal dapat dikonfigurasi pada port `1883` **dengan akun dan kata sandi**. Buat akun dengan `mosquitto_passwd -c passwd-lab siswa_lab` (samakan kata sandinya dengan `PASS_MQTT` di kode), lalu isi konfigurasi Mosquitto dengan `listener 1883 0.0.0.0`, `allow_anonymous false`, dan `password_file passwd-lab`. Izinkan alamat broker pada firewall hanya untuk jaringan praktikum.
3. Catat alamat IP komputer broker, misalnya `192.168.1.10`. Alamat `localhost` pada ESP32 menunjuk ke ESP32 sendiri sehingga tidak boleh dipakai sebagai alamat broker komputer.
4. Uji broker dengan perintah berikut pada komputer lain atau terminal subscriber:

   ```bash
   mosquitto_sub -h 192.168.1.10 -u siswa_lab -P 'GANTI_PASSWORD_MQTT' -t 'pabrik/lab/getaran1/#' -v
   ```

5. Ganti alamat dengan IP broker yang sebenarnya. Jangan pernah memakai `allow_anonymous true`, bahkan di lab; pada jaringan produksi tambahkan TLS, hak akses topik, dan segmentasi jaringan.

### C. Merangkai dan memasang sensor

1. Matikan seluruh sumber daya dan pastikan bagian mekanis berhenti.
2. Hubungkan VCC, GND, SDA, dan SCL persis seperti tabel koneksi.
3. Periksa agar tidak ada kabel yang menyentuh terminal motor atau bagian berputar.
4. Pasang modul secara kaku pada rumah motor dengan sumbu Z pada arah radial yang dipilih. Catat posisi dan orientasi agar pengukuran berikutnya dapat diulang.
5. Nyalakan ESP32 tanpa motor terlebih dahulu. Serial Monitor harus menampilkan sensor siap, lalu Wi-Fi dan MQTT terhubung.
6. Jika WHO_AM_I atau pembacaan gagal, matikan daya sebelum memperbaiki rangkaian.

### D. Mengonfigurasi dan mengunggah program

1. Salin seluruh kode pada bagian 7 ke sketch baru bernama `JS_M05_Getaran_Predictive`.
2. Ganti `NAMA_WIFI`, `PASSWORD_WIFI`, `BROKER_MQTT`, `USER_MQTT`, dan `PASS_MQTT` sesuai jaringan dan akun Mosquitto praktikum.
3. Gunakan area `lab` dan perangkat `getaran1` sesuai kontrak bersama. Jika identitas perangkat harus diganti, sesuaikan seluruh topik, ID klien, dan perintah subscriber.
4. Periksa kembali `ALAMAT_MPU6050 = 0x68`, `PIN_SDA = 21`, dan `PIN_SCL = 22`.
5. Klik **Verify**, lalu **Upload**. Buka Serial Monitor pada 115200 baud.
6. Amati data awal saat motor diam. RMS tidak akan tepat nol karena noise sensor. Frekuensi dominan saat diam tidak memiliki makna mekanis yang kuat jika amplitudonya sangat kecil.

### E. Menentukan baseline dan menguji alarm

1. Jalankan motor sehat pada putaran dan beban kerja yang ditetapkan guru. Jangan mengubah pemasangan sensor selama pengambilan baseline dan pengujian pembanding.
2. Catat sedikitnya 30 nilai RMS setelah kondisi motor stabil. Gunakan nilai rata-rata sebagai baseline awal dan simpan juga sebarannya pada tabel pengamatan.
3. Hentikan motor secara aman sebelum mengubah program. Masukkan baseline tersebut ke `BASELINE_RMS_G`, lalu unggah kembali.
4. Ulangi kondisi kerja yang sama. Pada JSON `telemetry`, amati `value`, `baseline_ratio`, `dominant_freq_hz`, dan `dominant_amplitude_g`; amati tingkat pada field `value` topik `alarm`.
5. Jika tersedia motor latih dengan simulator imbalance berpelindung, bandingkan kondisi sehat dan kondisi gangguan sesuai petunjuk guru. Catat RPM dan beban setiap pengujian.
6. Untuk menguji jalur alarm tanpa membuat kerusakan mekanis, guru dapat menurunkan sementara pengali ambang pada kode agar noise atau getaran kecil melintasi `waspada` dan `bahaya`. Kembalikan nilai semula setelah pengujian komunikasi.
7. Matikan hotspot atau broker sebentar. Pengukuran harus tetap berjalan dan perangkat harus mencoba menghubungkan kembali secara otomatis. Nyalakan kembali jaringan, lalu amati pemulihan MQTT.
8. Catat seluruh hasil dan analisis apakah perubahan alarm sesuai dengan tren data, bukan hanya satu pembacaan.

Topik yang diterbitkan adalah:

| Topik | Isi payload | Satuan/keterangan |
|---|---|---|
| `pabrik/lab/getaran1/status` | Teks `online` atau `offline` | Retained; `offline` sebagai LWT |
| `pabrik/lab/getaran1/state` | JSON `ready`, `initializing`, atau `fault` | Kondisi sensor, retained |
| `pabrik/lab/getaran1/telemetry` | JSON RMS, frekuensi, amplitudo, rasio, dan quality | `value`/`unit` utama adalah RMS dalam `g` |
| `pabrik/lab/getaran1/alarm` | JSON `normal`, `waspada`, `bahaya`, `belum_valid`, atau `sensor_error` | Retained; quality `fault` saat sensor gagal |

## 7. Kode Program Lengkap

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <arduinoFFT.h>

const char* NAMA_WIFI = "NAMA_WIFI";
const char* PASSWORD_WIFI = "PASSWORD_WIFI";
const char* BROKER_MQTT = "192.168.1.10";
const uint16_t PORT_MQTT = 1883;
const char* ID_KLIEN = "esp32-lab-getaran1";
const char* USER_MQTT = "siswa_lab";
const char* PASS_MQTT = "GANTI_PASSWORD_MQTT";

const char* TOPIK_STATUS = "pabrik/lab/getaran1/status";
const char* TOPIK_STATE = "pabrik/lab/getaran1/state";
const char* TOPIK_TELEMETRY = "pabrik/lab/getaran1/telemetry";
const char* TOPIK_ALARM = "pabrik/lab/getaran1/alarm";

const uint8_t PIN_SDA = 21;
const uint8_t PIN_SCL = 22;
const uint8_t ALAMAT_MPU6050 = 0x68;

const uint8_t REG_SMPLRT_DIV = 0x19;
const uint8_t REG_CONFIG = 0x1A;
const uint8_t REG_ACCEL_CONFIG = 0x1C;
const uint8_t REG_ACCEL_ZOUT_H = 0x3F;  // cukup baca sumbu Z (2 byte)
const uint8_t REG_PWR_MGMT_1 = 0x6B;
const uint8_t REG_WHO_AM_I = 0x75;

const uint16_t JUMLAH_SAMPEL = 1024;
const float FREKUENSI_SAMPLING = 1000.0;
const float FREKUENSI_MAKSIMUM_ANALISIS = 250.0;
const uint32_t INTERVAL_SAMPEL_US = 1000;
const uint32_t INTERVAL_BLOK_MS = 1000;
const float LSB_PER_G = 8192.0;  // Rentang akselerometer +/-4 g

// Ganti dengan rata-rata RMS motor sehat pada kondisi kerja yang sama.
const float BASELINE_RMS_G = 0.08;
const float PENGGANDA_WASPADA = 1.5;  // Contoh latihan, bukan ambang ISO
const float PENGGANDA_BAHAYA = 2.5;   // Contoh latihan, bukan ambang ISO

const uint32_t INTERVAL_PUBLIKASI_MS = 2000;
const uint32_t INTERVAL_WIFI_MS = 10000;
const uint32_t INTERVAL_MQTT_MS = 5000;
const uint32_t INTERVAL_SENSOR_MS = 1000;

float vReal[JUMLAH_SAMPEL];
float vImag[JUMLAH_SAMPEL];
float dataZ[JUMLAH_SAMPEL];
ArduinoFFT<float> FFT(vReal, vImag, JUMLAH_SAMPEL, FREKUENSI_SAMPLING);

WiFiClient klienWiFi;
PubSubClient mqtt(klienWiFi);

uint32_t blokSebelumnya = 0;
uint32_t publikasiSebelumnya = 0;
uint32_t wifiSebelumnya = 0;
uint32_t mqttSebelumnya = 0;
uint32_t sensorSebelumnya = 0;

bool sensorSiap = false;
uint8_t blokTelatBeruntun = 0;

// Didefinisikan di atas semua fungsi karena Arduino IDE membuat prototipe fungsi
// otomatis di bagian atas sketch; tipe yang dipakai prototipe harus sudah dikenal.
enum HasilBlok {
  BLOK_OK,          // 1024 sampel lengkap dengan jadwal tepat
  BLOK_TELAT,       // satu slot terlewat (mis. tersela Wi-Fi); sensor sehat, blok dibuang
  BLOK_I2C_GAGAL    // sensor tidak menjawab: ini fault sungguhan
};
bool hasilValid = false;
float rmsGetaran = 0.0;
float frekuensiDominan = 0.0;
float amplitudoDominan = 0.0;
float rasioBaseline = 0.0;
const char* levelAlarm = "belum_valid";

bool tulisRegister(uint8_t alamatRegister, uint8_t nilai) {
  Wire.beginTransmission(ALAMAT_MPU6050);
  Wire.write(alamatRegister);
  Wire.write(nilai);
  return Wire.endTransmission(true) == 0;
}

bool bacaRegister(uint8_t alamatRegister, uint8_t* tujuan, uint8_t jumlah) {
  Wire.beginTransmission(ALAMAT_MPU6050);
  Wire.write(alamatRegister);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  uint8_t diterima = Wire.requestFrom(
    (uint8_t)ALAMAT_MPU6050, (uint8_t)jumlah, (uint8_t)true);
  if (diterima != jumlah) {
    return false;
  }

  for (uint8_t i = 0; i < jumlah; i++) {
    tujuan[i] = Wire.read();
  }
  return true;
}

bool siapkanMPU6050() {
  uint8_t identitas = 0;
  if (!bacaRegister(REG_WHO_AM_I, &identitas, 1) || identitas != 0x68) {
    return false;
  }

  // DLPF=0: bandwidth akselerometer sekitar 260 Hz dan keluaran gyro 8 kHz.
  if (!tulisRegister(REG_PWR_MGMT_1, 0x01)) return false;
  delay(50);  // beri waktu MPU6050 stabil setelah bangun; hanya saat inisialisasi, bukan di blok sampling
  if (!tulisRegister(REG_CONFIG, 0x00)) return false;
  if (!tulisRegister(REG_SMPLRT_DIV, 0x07)) return false;  // 8 kHz / (1 + 7)
  if (!tulisRegister(REG_ACCEL_CONFIG, 0x08)) return false;  // +/-4 g

  hasilValid = false;
  blokSebelumnya = millis();
  Serial.println("MPU6050 siap: 0x68, +/-4 g, bandwidth sekitar 260 Hz.");
  return true;
}

bool bacaPercepatanZ(float& percepatanG) {
  uint8_t data[2];
  if (!bacaRegister(REG_ACCEL_ZOUT_H, data, 2)) {
    return false;
  }

  int16_t zMentah = (int16_t)((data[0] << 8) | data[1]);
  percepatanG = (float)zMentah / LSB_PER_G;
  return true;
}

HasilBlok ambilBlokSampel() {
  uint32_t jadwalBerikutnya = micros();

  // Tidak boleh ada MQTT, reconnect, FFT, atau delay di dalam blok ini.
  for (uint16_t i = 0; i < JUMLAH_SAMPEL; i++) {
    while ((int32_t)(micros() - jadwalBerikutnya) < 0) {
      // Busy-wait menjaga jadwal 1 ms tanpa memanggil layanan jaringan.
    }

    if (!bacaPercepatanZ(dataZ[i])) {
      return BLOK_I2C_GAGAL;
    }

    jadwalBerikutnya += INTERVAL_SAMPEL_US;
    if ((int32_t)(micros() - jadwalBerikutnya) >= 0) {
      return BLOK_TELAT;
    }
  }
  return BLOK_OK;
}

void tentukanAlarm() {
  rasioBaseline = rmsGetaran / BASELINE_RMS_G;

  if (rasioBaseline < PENGGANDA_WASPADA) {
    levelAlarm = "normal";
  } else if (rasioBaseline < PENGGANDA_BAHAYA) {
    levelAlarm = "waspada";
  } else {
    levelAlarm = "bahaya";
  }
}

void prosesBlokFFT() {
  double rataRata = 0.0;
  for (uint16_t i = 0; i < JUMLAH_SAMPEL; i++) {
    rataRata += dataZ[i];
  }
  rataRata /= JUMLAH_SAMPEL;

  double jumlahKuadrat = 0.0;
  for (uint16_t i = 0; i < JUMLAH_SAMPEL; i++) {
    double terpusat = (double)dataZ[i] - rataRata;
    vReal[i] = terpusat;
    vImag[i] = 0.0;
    jumlahKuadrat += terpusat * terpusat;
  }
  rmsGetaran = (float)sqrt(jumlahKuadrat / JUMLAH_SAMPEL);

  FFT.windowing(FFTWindow::Hann, FFTDirection::Forward);
  FFT.compute(FFTDirection::Forward);
  FFT.complexToMagnitude();

  // Abaikan bin 0 dan 1; batasi analisis sampai 250 Hz di bawah bandwidth sensor.
  uint16_t indeksMaksimum = (uint16_t)(
    FREKUENSI_MAKSIMUM_ANALISIS * JUMLAH_SAMPEL / FREKUENSI_SAMPLING);
  uint16_t indeksDominan = 2;
  for (uint16_t i = 3; i <= indeksMaksimum; i++) {
    if (vReal[i] > vReal[indeksDominan]) {
      indeksDominan = i;
    }
  }

  frekuensiDominan = (float)indeksDominan * FREKUENSI_SAMPLING /
                     JUMLAH_SAMPEL;
  // Koreksi spektrum satu sisi dan coherent gain Hann sebesar 0,5.
  amplitudoDominan = 4.0f * vReal[indeksDominan] / JUMLAH_SAMPEL;

  tentukanAlarm();
  hasilValid = true;

  Serial.print("RMS: ");
  Serial.print(rmsGetaran, 5);
  Serial.print(" g | f dominan: ");
  Serial.print(frekuensiDominan, 2);
  Serial.print(" Hz | amplitudo: ");
  Serial.print(amplitudoDominan, 5);
  Serial.print(" g | rasio: ");
  Serial.print(rasioBaseline, 2);
  Serial.print(" | alarm: ");
  Serial.println(levelAlarm);
}

void tandaiSensorError() {
  sensorSiap = false;
  hasilValid = false;
  levelAlarm = "sensor_error";
  Serial.println("Akuisisi MPU6050 gagal. Sensor akan dicoba lagi.");
}

void layaniWiFi(uint32_t sekarang) {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (sekarang - wifiSebelumnya >= INTERVAL_WIFI_MS) {
    wifiSebelumnya = sekarang;
    Serial.println("Mencoba menghubungkan kembali Wi-Fi...");
    WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);
  }
}

void layaniMQTT(uint32_t sekarang) {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) {
    return;
  }

  if (sekarang - mqttSebelumnya >= INTERVAL_MQTT_MS) {
    mqttSebelumnya = sekarang;
    Serial.print("Menghubungkan ke Mosquitto... ");

    if (mqtt.connect(ID_KLIEN, USER_MQTT, PASS_MQTT, TOPIK_STATUS, 1, true, "offline")) {
      Serial.println("berhasil.");
      mqtt.publish(TOPIK_STATUS, "online", true);
    } else {
      Serial.print("gagal, rc=");
      Serial.println(mqtt.state());
    }
  }
}

void publikasikanData(uint32_t sekarang) {
  if (!mqtt.connected() || sekarang - publikasiSebelumnya < INTERVAL_PUBLIKASI_MS) {
    return;
  }
  publikasiSebelumnya = sekarang;

  const unsigned long stempelWaktu = (unsigned long)sekarang;
  char payload[256];

  if (!sensorSiap) {
    snprintf(payload, sizeof(payload),
      "{\"ts_ms\":%lu,\"value\":\"fault\",\"unit\":\"sensor_state\","
      "\"quality\":\"fault\"}", stempelWaktu);
    mqtt.publish(TOPIK_STATE, payload, true);

    snprintf(payload, sizeof(payload),
      "{\"ts_ms\":%lu,\"value\":\"sensor_error\",\"unit\":\"level\","
      "\"quality\":\"fault\"}", stempelWaktu);
    mqtt.publish(TOPIK_ALARM, payload, true);

    snprintf(payload, sizeof(payload),
      "{\"ts_ms\":%lu,\"value\":null,\"unit\":\"g\","
      "\"quality\":\"fault\"}", stempelWaktu);
    mqtt.publish(TOPIK_TELEMETRY, payload);
    return;
  }

  if (!hasilValid) {
    snprintf(payload, sizeof(payload),
      "{\"ts_ms\":%lu,\"value\":\"initializing\",\"unit\":\"sensor_state\","
      "\"quality\":\"good\"}", stempelWaktu);
    mqtt.publish(TOPIK_STATE, payload, true);

    snprintf(payload, sizeof(payload),
      "{\"ts_ms\":%lu,\"value\":\"belum_valid\",\"unit\":\"level\","
      "\"quality\":\"good\"}", stempelWaktu);
    mqtt.publish(TOPIK_ALARM, payload, true);
    return;
  }

  snprintf(payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"value\":\"ready\",\"unit\":\"sensor_state\","
    "\"quality\":\"good\"}", stempelWaktu);
  mqtt.publish(TOPIK_STATE, payload, true);

  snprintf(payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"value\":%.6f,\"unit\":\"g\","
    "\"dominant_freq_hz\":%.2f,\"dominant_amplitude_g\":%.6f,"
    "\"baseline_ratio\":%.3f,\"quality\":\"good\"}",
    stempelWaktu, rmsGetaran, frekuensiDominan, amplitudoDominan, rasioBaseline);
  mqtt.publish(TOPIK_TELEMETRY, payload);

  snprintf(payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"value\":\"%s\",\"unit\":\"level\","
    "\"quality\":\"good\"}", stempelWaktu, levelAlarm);
  mqtt.publish(TOPIK_ALARM, payload, true);
}

void setup() {
  Serial.begin(115200);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  sensorSiap = siapkanMPU6050();
  if (!sensorSiap) {
    Serial.println("MPU6050 belum ditemukan. Periksa alamat dan kabel I2C.");
  }

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(false);
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);

  mqtt.setServer(BROKER_MQTT, PORT_MQTT);
  mqtt.setBufferSize(384);
  mqtt.setSocketTimeout(2);      // detik; bawaan PubSubClient 15 s, cegah loop tertahan saat broker mati

  Serial.println("Monitoring getaran dimulai; pengukuran tidak menunggu Wi-Fi.");
}

void loop() {
  uint32_t sekarang = millis();

  // Semua layanan jaringan berada di luar blok akuisisi.
  if (!sensorSiap && sekarang - sensorSebelumnya >= INTERVAL_SENSOR_MS) {
    sensorSebelumnya = sekarang;
    sensorSiap = siapkanMPU6050();
  }

  layaniWiFi(sekarang);
  layaniMQTT(sekarang);

  if (mqtt.connected()) {
    mqtt.loop();
  }
  publikasikanData(sekarang);

  if (sensorSiap && sekarang - blokSebelumnya >= INTERVAL_BLOK_MS) {
    blokSebelumnya = sekarang;

    // Fase ini berlangsung sekitar 1,024 detik tanpa pelayanan MQTT/Wi-Fi.
    HasilBlok hasil = ambilBlokSampel();
    if (hasil == BLOK_OK) {
      blokTelatBeruntun = 0;
      prosesBlokFFT();
      publikasikanData(millis());  // Hasil baru dikirim setelah blok selesai.
    } else if (hasil == BLOK_TELAT) {
      // Satu slot terlewat belum berarti sensor rusak: buang blok dan ulangi.
      blokTelatBeruntun++;
      Serial.println("Slot sampling terlewat; blok dibuang.");
      if (blokTelatBeruntun >= 3) {
        blokTelatBeruntun = 0;
        tandaiSensorError();  // jadwal terus gagal: anggap akuisisi tidak andal
      }
    } else {
      blokTelatBeruntun = 0;
      tandaiSensorError();    // I2C gagal: fault sungguhan
    }
  }
}
```

### Cara Kerja Program

1. `setup()` menyiapkan I2C pada GPIO21/22, memeriksa identitas MPU6050, memilih rentang ±4 g, lalu memulai Wi-Fi dan konfigurasi broker. Kegagalan sensor atau jaringan tidak menghentikan program dalam loop tanpa akhir.
2. Register konfigurasi memilih DLPF `0` dan pembagi sampling `7`. Dengan keluaran internal 8 kHz pada konfigurasi tersebut, laju sampling menjadi 1 kHz dan bandwidth akselerometer sekitar 260 Hz. Rentang ±4 g memberi faktor konversi 8192 LSB/g.
3. `ambilBlokSampel()` mengambil satu blok penuh dengan slot 1000 mikrodetik berbasis `micros()`. Tidak ada MQTT, reconnect, FFT, atau `delay()` di dalam blok. Setiap sampel hanya membaca 2 byte sumbu Z (register `0x3F`) agar pembacaan I2C singkat. Fungsi ini mengembalikan tiga kemungkinan: `BLOK_OK`, `BLOK_TELAT` (satu slot terlewat, misalnya tersela Wi-Fi; sensor sehat, blok dibuang dan diulang, baru dianggap fault setelah 3 kali berturut-turut), dan `BLOK_I2C_GAGAL` (sensor tidak menjawab; langsung `sensor_error`). `millis()` menjadwalkan blok, publikasi, dan reconnect di luar fase akuisisi.
4. Sebanyak 1024 nilai sumbu Z disimpan. Rata-rata blok dikurangkan untuk membuang DC dan komponen gravitasi statis sebelum RMS dihitung.
5. Data terpusat diberi jendela Hann, dihitung FFT, lalu diubah menjadi magnitudo. Pencarian puncak dimulai pada bin 2 atau sekitar 1,95 Hz untuk mengurangi pengaruh sisa DC dan drift sangat rendah, serta dibatasi sampai bin 256 atau 250 Hz agar berada di bawah bandwidth sensor.
6. Frekuensi dominan diperoleh dari nomor bin. Amplitudo puncak dihitung dengan koreksi satu sisi dan coherent gain Hann. RMS, frekuensi, dan amplitudo memakai satuan yang berbeda sehingga tidak boleh tertukar pada dashboard.
7. RMS dibagi `BASELINE_RMS_G`. Rasio di bawah 1,5 menghasilkan `normal`, 1,5 sampai kurang dari 2,5 menghasilkan `waspada`, dan 2,5 atau lebih menghasilkan `bahaya`.
8. Jika Wi-Fi terputus, `layaniWiFi()` mencoba kembali setiap 10 detik. MQTT dicoba setiap 5 detik setelah Wi-Fi tersambung. Data lokal tetap diolah tanpa antrean penyimpanan ketika broker tidak tersedia.
9. `publikasikanData()` membentuk JSON berisi `ts_ms`, `value`, `unit`, dan `quality`. Kesalahan I2C menghasilkan telemetri `value:null` berkualitas `fault`, state `fault`, dan alarm `sensor_error` saat MQTT tersedia. Sensor dicoba kembali setiap satu detik.
10. Saat broker terputus, hasil di antara interval publikasi tidak disimpan ke memori. Dengan demikian MQTT membawa hasil terbaru, bukan rekaman historis lengkap setiap sampel.

## 8. Tabel Pengamatan

### A. Baseline kondisi sehat

Putaran motor: ............ RPM  
Beban/kondisi kerja: ........................................................  
Posisi dan arah sumbu Z: ....................................................

| No | RMS (g) | Frekuensi dominan (Hz) | Amplitudo dominan (g) | Rasio baseline | Alarm |
|---:|---:|---:|---:|---:|---|
| 1 |  |  |  |  |  |
| 2 |  |  |  |  |  |
| 3 |  |  |  |  |  |
| 4 |  |  |  |  |  |
| 5 |  |  |  |  |  |

Rata-rata RMS dari 30 blok: ............ g  
Baseline yang dipasang pada kode: ............ g

### B. Perbandingan kondisi pengujian

| Kondisi | RPM/beban | RMS (g) | Frekuensi dominan (Hz) | Rasio | Alarm | Dugaan dan bukti pendukung |
|---|---|---:|---:|---:|---|---|
| Motor diam |  |  |  |  |  |  |
| Sehat, kondisi kerja 1 |  |  |  |  |  |  |
| Sehat, kondisi kerja 2 |  |  |  |  |  |  |
| Simulator gangguan dari guru |  |  |  |  |  |  |
| Wi-Fi/broker diputus lalu dipulihkan |  |  |  |  |  |  |

### C. Perhitungan

1. RPM motor: ............; frekuensi 1× = `RPM / 60` = ............ Hz.
2. Bin dominan: ............; frekuensi = `bin × 1000 / 1024` = ............ Hz.
3. Selisih frekuensi dominan terhadap 1× atau 2×: ............ Hz.
4. Apakah perubahan RMS berulang pada sedikitnya tiga blok? ....................
5. Apakah kondisi dapat dibandingkan secara adil dengan baseline? Jelaskan.

   ................................................................................

## 9. Pertanyaan

1. Mengapa rata-rata satu blok harus dikurangkan sebelum RMS dan FFT dihitung?
2. Berapa batas Nyquist pada program? Mengapa bandwidth praktis pengukuran ini lebih rendah daripada batas tersebut?
3. Apa arti resolusi 0,9766 Hz dan bagaimana pengaruhnya terhadap pembedaan dua puncak yang berdekatan?
4. Mengapa puncak pada frekuensi 1× belum cukup untuk menyimpulkan imbalance?
5. Mengapa kerusakan bearing awal sulit dideteksi dengan rangkaian dan sampling pada jobsheet ini?
6. Apa perbedaan RMS percepatan dalam g, amplitudo puncak FFT dalam g, dan kecepatan getaran RMS dalam mm/s?
7. Mengapa ambang `1,5 × baseline` dan `2,5 × baseline` tidak boleh disebut sebagai batas ISO 10816/20816?
8. Bagaimana perubahan RPM dan beban dapat memengaruhi perbandingan dengan baseline?
9. Mengapa e-stop tidak boleh digantikan oleh pesan MQTT?
10. Apa akibatnya jika baseline diperbarui otomatis dari setiap data terbaru ketika kondisi mesin perlahan memburuk?

## Tantangan Level Raja

1. **Tiga sumbu dan vektor getaran.** Olah X, Y, dan Z, tampilkan RMS per sumbu, lalu bandingkan arah radial horizontal, radial vertikal, dan aksial. Tentukan kebutuhan memori sebelum menambah tiga blok FFT.
2. **Akuisisi yang lebih presisi.** Gunakan timer perangkat keras atau interrupt data-ready MPU6050, buffer ganda, dan timestamp aktual. Ukur jitter serta jumlah sampel yang terlewat. Jangan hanya mengganti angka `FREKUENSI_SAMPLING` tanpa membuktikan laju nyata.
3. **Baseline per kondisi kerja.** Simpan beberapa baseline berdasarkan rentang RPM dan beban di NVS atau server. Tambahkan persetujuan operator agar kondisi rusak tidak otomatis menjadi baseline baru.
4. **Dashboard dan tren.** Kirim JSON ke Node-RED lalu simpan ke basis data time-series. Buat grafik RMS, rasio baseline, dan frekuensi dominan dengan penanda `quality:fault`.
5. **Order tracking.** Baca RPM dengan sensor terpisah dan bandingkan puncak dalam satuan orde 1×, 2×, dan 3×. Jelaskan mengapa FFT dengan sampling tetap tidak otomatis mengikuti perubahan kecepatan.
6. **Validasi alat.** Bandingkan hasil dengan vibration meter terkalibrasi pada mesin latih. Bahas kalibrasi, mounting, noise, cross-axis sensitivity, dan ketidakpastian pengukuran sebelum membuat kesimpulan kondisi mesin.

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan dan hasil praktikum. Sertakan hubungan antara RMS, spektrum FFT, baseline, alarm MQTT, serta batas kemampuan alat.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| MPU6050 tidak ditemukan | SDA/SCL tertukar, catu salah, kabel longgar, atau alamat bukan `0x68` | Matikan daya, periksa tabel pin, lalu pindai alamat I2C. Untuk AD0 high, sesuaikan alamat menjadi `0x69` dan hasil WHO_AM_I |
| `sensor_error` muncul saat motor berputar | Kabel I2C terlalu panjang, noise motor, atau catu tidak stabil | Pendekkan kabel, rapikan grounding sesuai desain, jauhkan dari kabel daya, dan perbaiki catu tanpa mengorbankan keselamatan |
| RMS sekitar 1 g walaupun motor diam | Rata-rata tidak dikurangkan atau satuan dikonversi dua kali | Periksa `rataRata`, konversi 8192 LSB/g, dan pastikan konfigurasi tetap ±4 g |
| RMS sangat besar terus-menerus | Getaran melampaui rentang, sensor terlepas, atau motor memang bergetar berat | Hentikan motor jika tidak aman, periksa mounting dan clipping, lalu pilih rentang/sensor yang sesuai setelah daya dimatikan |
| Frekuensi dominan sekitar 1,95 Hz saat diam | Pencarian dimulai pada bin 2 dan noise sangat kecil tetap memiliki puncak | Nilai frekuensi bersama amplitudo dan RMS; jangan menafsirkan noise sebagai kerusakan |
| Puncak berubah-ubah di sekitar frekuensi putaran | Resolusi bin, jitter, RPM tidak stabil, atau noise | Stabilkan kondisi kerja, kumpulkan lebih banyak blok, dan gunakan akuisisi timer untuk pengembangan lanjutan |
| Puncak tidak pernah dilaporkan di atas 250 Hz | Pencarian sengaja dibatasi di bawah bandwidth akselerometer sekitar 260 Hz | Ini batas analisis program; gunakan ADXL345 via SPI atau sensor lain yang sesuai bila pita lebih tinggi diperlukan |
| Amplitudo mendekati 250 Hz melemah | Respons DLPF MPU6050 tidak datar sampai batas Nyquist | Beri margin interpretasi dan gunakan sensor/frontend yang sesuai untuk pengukuran pita tinggi |
| FFT menunjukkan frekuensi yang mencurigakan | Aliasing, interferensi, atau sampling tidak teratur | Periksa sinyal dengan alat lain, pastikan laju sampling nyata, dan jangan mengandalkan satu spektrum |
| MQTT `rc=-2` atau gagal terhubung | IP broker salah, Mosquitto mati, firewall, atau jaringan berbeda | Ping broker, periksa listener port 1883 dan firewall jaringan lab, lalu cocokkan `BROKER_MQTT` |
| MQTT `rc=5` | Akun atau kata sandi ditolak broker | Samakan `USER_MQTT`/`PASS_MQTT` dengan akun di file `passwd-lab`, lalu jalankan ulang Mosquitto |
| Serial sering menampilkan "Slot sampling terlewat; blok dibuang." | Pembacaan I2C atau layanan Wi-Fi sesekali menunda satu slot 1 ms | Sesekali wajar dan bukan kerusakan sensor. Kalau terjadi 3 blok berturut-turut, firmware melaporkan `sensor_error`; pastikan I2C 400 kHz dan kabel I2C pendek |
| Wi-Fi tidak pernah tersambung | Nama/sandi salah atau jaringan hanya 5 GHz | Gunakan Wi-Fi 2,4 GHz dan periksa kredensial |
| Pesan tidak muncul di subscriber | Pola topik berbeda atau subscriber memakai broker lain | Gunakan `pabrik/lab/getaran1/#`, alamat IP broker yang sama, dan periksa status `online` |
| Alarm lama tetap terlihat setelah restart | Pesan alarm bersifat retained | Amati status perangkat dan waktu data; publisher akan memperbaruinya setelah hasil valid tersedia |
| Board reset atau data tidak stabil | Catu USB kurang baik, interferensi motor, atau masalah rangkaian | Gunakan catu dan kabel USB yang baik, pisahkan noise daya, serta periksa rangkaian dalam keadaan tanpa daya |
| Compile error pada `ArduinoFFT<float>`, `FFTWindow::Hann`, atau `FFTDirection::Forward` | Pustaka arduinoFFT bukan v2.x atau terpasang lebih dari satu versi | Pasang arduinoFFT v2.x melalui Library Manager dan hapus duplikat pustaka lama setelah mencadangkan pekerjaan |

## 12. Sumber

1. TDK InvenSense, **MPU-6050 Product Specification** dan informasi produk: https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/
2. TDK InvenSense, **MPU-6000/MPU-6050 Register Map and Descriptions**: https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map1.pdf
3. Enrique Condes, **arduinoFFT**, dokumentasi dan API versi 2: https://github.com/kosme/arduinoFFT/wiki/API
4. Nick O'Leary, **PubSubClient API**: https://pubsubclient.knolleary.net/api
5. Eclipse Mosquitto, **Dokumentasi Mosquitto**: https://mosquitto.org/documentation/
6. ISO, **ISO 20816-1 — Mechanical vibration — Measurement and evaluation of machine vibration**: https://www.iso.org/standard/51553.html
7. ISO, katalog seri **ISO 10816** dan status bagian yang berlaku/penggantinya: https://www.iso.org/search.html?q=ISO%2010816
8. Analog Devices, **ADXL345 Data Sheet**: https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf
