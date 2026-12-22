# JS-M04 — Kontrol Kecepatan Motor DC Berencoder dengan PID dan MQTT

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 6 × 45 menit |
| Nama/NIS | ........................................................ |
| Kelompok | ........................................................ |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai motor DC gearbox berencoder, driver TB6612FNG, dan ESP32 DevKit V1 dengan catu daya yang benar.
2. Menghitung RPM poros keluaran dari pulsa encoder menggunakan interrupt dan periode sampling 20 ms.
3. Menjelaskan fungsi aksi proporsional, integral, dan derivatif pada pengendali PID.
4. Menyusun PID diskret manual tanpa pustaka PID, lengkap dengan pembatasan output dan anti-windup.
5. Mengubah setpoint, Kp, Ki, dan Kd melalui MQTT tanpa mengunggah ulang program.
6. Menampilkan grafik RPM, setpoint, dan PWM pada dashboard Node-RED.
7. Melakukan tuning manual atau Ziegler–Nichols serta mengukur respons step.
8. Menjelaskan overshoot, waktu naik, waktu tunak, dan steady-state error berdasarkan hasil pengujian.

## 3. Dasar Teori Singkat

### Kendali Loop Terbuka dan Loop Tertutup

Pada kendali loop terbuka, kita memberi nilai PWM tertentu lalu berharap motor mencapai kecepatan yang diinginkan. Cara ini sederhana, tetapi kecepatan berubah ketika beban, tegangan baterai, atau gesekan berubah. PWM 50% tidak selalu menghasilkan RPM yang sama.

Pada kendali loop tertutup, encoder mengukur kecepatan nyata. Pengendali membandingkan pengukuran dengan **setpoint**, yaitu nilai yang diinginkan. Selisihnya disebut error:

```text
error = setpoint - RPM terukur
```

Pengendali kemudian mengubah PWM agar error mendekati nol. Inilah yang membuat kecepatan lebih tahan terhadap gangguan beban.

### Encoder dan Perhitungan RPM

Motor JGA25-370 tersedia dalam beberapa rasio gearbox dan resolusi encoder. Contoh program memakai encoder motor 11 pulsa per putaran, gearbox 30:1, dan pembacaan dua pinggir kanal A. Dengan demikian:

```text
C = 11 × 30 × 2 = 660 hitungan per putaran poros keluaran
RPM = (ΔN × 60) / (C × Δt)
```

`ΔN` adalah jumlah hitungan selama sampling, sedangkan `Δt` adalah waktu sampling dalam detik. Jika terbaca 22 hitungan dalam 0,02 sekon, kecepatannya 100 RPM. Angka 11 dan rasio 30 harus disesuaikan dengan datasheet motor yang benar-benar digunakan. Kesalahan konstanta ini membuat seluruh hasil RPM ikut salah.

Kanal A dibaca dengan interrupt pada setiap perubahan pinggir. Kanal B menentukan arah. Jika tanda RPM berlawanan dengan tanda perintah, tukar kabel A dan B saat daya dimatikan atau ubah konstanta `ARAH_ENCODER` menjadi `-1.0`.

### PWM dan Driver TB6612FNG

ESP32 tidak boleh menggerakkan motor secara langsung. Arus motor jauh melebihi kemampuan GPIO dan tegangan induksi motor dapat merusak mikrokontroler. TB6612FNG berfungsi sebagai saklar daya H-bridge. H-bridge dapat mengatur besar daya serta arah putaran.

Program menggunakan PWM 8 bit, sehingga nilai duty cycle berada pada 0–255. Frekuensi PWM dipilih 20 kHz agar berada di luar rentang pendengaran manusia. Nilai PID bertanda: positif dan negatif menentukan arah, sedangkan nilai absolutnya menentukan PWM. Pada praktikum awal, gunakan satu arah terlebih dahulu.

### PID Diskret

PID merupakan gabungan tiga aksi:

- **Proporsional (P)** menghasilkan aksi sebanding dengan error saat ini. Kp yang terlalu kecil membuat respons lambat; Kp terlalu besar menyebabkan osilasi.
- **Integral (I)** mengumpulkan error dari waktu ke waktu. Aksi ini membantu menghilangkan error keadaan tunak akibat gesekan dan beban. Ki berlebihan menyebabkan overshoot dan ayunan.
- **Derivatif (D)** menanggapi laju perubahan. Aksi ini dapat meredam perubahan cepat, tetapi peka terhadap derau encoder.

Dengan periode sampling tetap `Ts = 0,02 s`, bentuk diskret yang digunakan adalah:

```text
P = Kp × error[k]
I[k] = I[k-1] + Ki × error[k] × Ts
D[k] = -Kd × (RPM[k] - RPM[k-1]) / Ts
u[k] = P + I[k] + D[k]
```

Turunan dihitung dari pengukuran, bukan dari turunan error. Pilihan ini mengurangi **derivative kick**, yaitu lonjakan output ketika setpoint diubah mendadak. Output dibatasi antara -255 dan 255.

Saat output jenuh tetapi integral terus bertambah, terjadi **integral windup**. Akibatnya, motor dapat overshoot lama setelah setpoint tercapai. Program mencegahnya dengan conditional integration: integral berhenti ditambah jika output jenuh dan error masih mendorong ke arah kejenuhan. Nilai integral juga dibatasi.

### Proteksi Stall

**Stall** berarti poros tidak berputar walaupun driver memberi daya, misalnya karena mekanisme macet. Arus dan suhu motor dapat meningkat. Jika setpoint aktif, RPM mendekati nol, dan output minimal 60 dari 255 bertahan selama 2 sekon, program mematikan PWM, mengunci kondisi stall, dan mengirim alarm. Ambang PWM mencegah pemutusan di daerah daya rendah karena kuantisasi encoder.

Setelah mekanisme diperbaiki, kirim setpoint 0 untuk reset, lalu mulai dengan setpoint rendah. Setpoint nonzero ditolak selama stall terkunci. Tetap gunakan sekering dan proteksi arus.

### Respons Step dan Ukuran Kinerja

**Respons step** adalah respons ketika setpoint berubah mendadak, misalnya dari 0 ke 100 RPM. Dari grafik Node-RED kita dapat mengamati:

- **Waktu naik**: waktu dari awal perubahan sampai RPM pertama kali mendekati setpoint. Pada praktikum ini dapat dipakai kriteria 10–90% dari nilai akhir.
- **Overshoot**: puncak RPM yang melewati setpoint. Untuk step positif, `overshoot (%) = (RPM maksimum - setpoint) / setpoint × 100%`.
- **Waktu tunak**: waktu sampai RPM masuk dan tetap berada dalam pita toleransi, misalnya ±2% atau ±5% dari setpoint.
- **Steady-state error**: selisih rata-rata setpoint dan RPM setelah sistem tunak. Gunakan rata-rata beberapa detik karena pengukuran encoder selalu memiliki ketelitian terbatas.

Pengendali yang baik bukan sekadar yang paling cepat. Respons sangat cepat dengan overshoot besar dan osilasi dapat merusak mekanisme.

### Tuning Manual dan Ziegler–Nichols

Tuning manual yang aman dapat dilakukan sebagai berikut:

1. Mulai dengan `Ki = 0`, `Kd = 0`, dan Kp kecil.
2. Naikkan Kp sampai respons cukup cepat tetapi belum berosilasi terus-menerus.
3. Tambahkan Ki sedikit demi sedikit untuk menghilangkan steady-state error.
4. Tambahkan Kd kecil jika overshoot masih besar. Hentikan jika PWM menjadi sangat bergerigi karena derau.
5. Uji beberapa setpoint dan beri beban ringan yang aman untuk memeriksa ketahanan respons.

Metode **Ziegler–Nichols loop tertutup** memberi titik awal yang lebih sistematis. Dengan Ki dan Kd nol, naikkan Kp perlahan sampai tercapai osilasi berkelanjutan dengan amplitudo hampir tetap. Kp saat itu disebut `Ku`, sedangkan periode osilasinya `Pu` dalam sekon. Gunakan tabel berikut sebagai perkiraan awal.

| Jenis | Kp | Ki | Kd |
|---|---:|---:|---:|
| P | 0,50 Ku | 0 | 0 |
| PI | 0,45 Ku | 0,54 Ku / Pu | 0 |
| PID | 0,60 Ku | 1,20 Ku / Pu | 0,075 Ku × Pu |

Tabel tersebut berasal dari hubungan `Ti`, `Td`, `Ki = Kp/Ti`, dan `Kd = Kp × Td`. Hasil Ziegler–Nichols cenderung agresif. Kurangi Kp dan Ki bila overshoot terlalu besar. Jangan memaksa motor kecil atau mekanisme berbeban sampai berosilasi hebat; hentikan pengujian jika arus, suhu, atau getaran meningkat.

### MQTT dan Node-RED

MQTT menggunakan pola publish–subscribe dengan prefix `pabrik/lab/motordc1`. ESP32 menerima perintah pada `/cmd` dan mempublikasikan `/telemetry`, `/state`, `/alarm`, serta `/status`. Semua payload `/cmd`, `/telemetry`, `/state`, dan `/alarm` memakai JSON dengan `ts_ms`, `value`, `unit`, dan `quality`. Telemetry juga memiliki `setpoint_rpm` dan `pwm`. Topik `/status` retained berisi teks biasa `online` atau `offline` (`offline` dipasang sebagai LWT), sedangkan stall dilaporkan melalui alarm `stall` dan state dengan `quality:"fault"`. Koneksi MQTT memakai autentikasi `USER_MQTT`/`PASS_MQTT`.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | ESP32-WROOM-32, Arduino core esp32 v3.x |
| 2 | Motor DC gearbox JGA25-370 berencoder Hall | 1 | Contoh 12 V, rasio 30:1; sesuaikan konstanta dengan motor nyata |
| 3 | Driver TB6612FNG | 1 | Modul H-bridge dua kanal; hanya kanal A dipakai |
| 4 | Catu daya motor | 1 | Tegangan sesuai motor, arus mampu melebihi arus beban dan starting |
| 5 | Kabel USB data | 1 | Pemrograman dan Serial Monitor |
| 6 | Breadboard dan kabel jumper | Secukupnya | Untuk rangkaian logika |
| 7 | Resistor 10 kΩ | 2 | Pull-up eksternal kanal A dan B ke 3V3 |
| 8 | Resistor 100 kΩ | 1 | Pull-down STBY agar driver nonaktif saat jalur terbuka |
| 9 | Tombol darurat NC berkualitas | 1 | Memutus jalur STBY secara perangkat keras |
| 10 | Kapasitor elektrolit 470 µF dan keramik 100 nF | Masing-masing 1 | Dipasang dekat VM–GND; tegangan kapasitor melebihi tegangan suplai |
| 11 | Komputer | 1 | Arduino IDE, Mosquitto, dan Node-RED |
| 12 | Router WiFi 2,4 GHz | 1 | Satu jaringan lokal untuk ESP32 dan komputer |
| 13 | Dudukan motor dan beban latihan | 1 | Motor terpasang kuat; beban tidak mudah terlepas |

Gunakan **Arduino core esp32 3.x**, **PubSubClient 2.8.x**, dan **ArduinoJson 7.x** dari Library Manager. Kode lengkap lolos kompilasi tanpa error dan tanpa warning pada core 3.3.13 dan 4.0.0 dengan ArduinoJson 7.4.3 (Desember 2026); perilaku PID tetap harus diuji di motor asli. PID diskret ditulis langsung tanpa pustaka.

## Catatan Keselamatan

> Lepaskan USB dan catu daya motor sebelum memasang atau mengubah kabel. Periksa polaritas VM, GND, dan kapasitor sebelum memberi daya.

- Pasang motor pada dudukan. Jangan memegang poros, gearbox, atau beban yang berputar. Ikat rambut panjang dan jauhkan kain longgar.
- Gunakan catu daya ber-arus cukup dengan proteksi arus atau sekering. Jangan mengambil daya motor dari pin 3V3/5V ESP32.
- Satukan GND catu daya motor dengan GND logika, tetapi jangan menghubungkan VM ke 3V3. Seluruh sinyal menuju GPIO harus 0–3,3 V.
- Encoder harus mendukung catu 3,3 V atau memiliki keluaran open-collector dengan pull-up ke 3V3. Jika modul hanya mengeluarkan logika 5 V, gunakan level shifter yang sesuai.
- E-stop pada rangkaian ini membuka jalur STBY sehingga TB6612FNG berhenti menggerakkan motor. E-stop wajib bertipe **latching (putar-lepas)**, bukan tombol sesaat, dan harus bekerja tanpa WiFi, MQTT, atau program. Karena ESP32 tidak membaca kontak bantu e-stop, melepas e-stop saat setpoint masih aktif dapat membuat motor menyentak berputar; kirim **setpoint 0** dan pastikan motor berhenti sebelum memutar-lepas e-stop. Uji fungsinya pada setpoint rendah sebelum pengujian lain.
- Fail-safe perangkat lunak menolak perintah dan menghentikan motor setelah MQTT terputus selama 10 sekon. Fitur ini melengkapi, bukan menggantikan, e-stop perangkat keras.
- Mulai dengan setpoint rendah dan motor tanpa beban. Jangan melakukan tuning osilasi pada mekanisme yang dapat terlempar atau terjepit.
- Jangan menguji stall dengan menahan poros memakai tangan. Pengujian hanya boleh memakai alat pemberi beban dari guru dengan batas arus dan pengawasan langsung.
- Praktikum ini memakai motor DC tegangan rendah. Mesin berdaya besar memerlukan contactor, safety relay, proteksi termal, dan rancangan fail-safe sesuai penilaian risiko. Jangan menghubungkan rangkaian praktikum langsung ke 220 VAC atau aktuator 24 VDC industri.

## 5. Skema Rangkaian

Rangkaian terdiri atas tiga bagian: ESP32 sebagai pengendali, TB6612FNG sebagai penguat daya, dan motor berencoder sebagai plant. Catu daya motor masuk ke VM, sedangkan logika TB6612FNG memakai 3,3 V. Tombol e-stop NC dipasang seri antara GPIO33 dan STBY. Saat tombol ditekan atau kabel terputus, resistor 100 kΩ menarik STBY ke GND.

### Tabel Koneksi Pin

| No | Bagian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | Encoder kanal A | GPIO34 | Input interrupt; tambahkan pull-up 10 kΩ ke 3V3 |
| 2 | Encoder kanal B | GPIO35 | Input arah; tambahkan pull-up 10 kΩ ke 3V3 |
| 3 | TB6612FNG PWMA | GPIO25 | PWM motor 20 kHz, 8 bit |
| 4 | TB6612FNG AIN1 | GPIO26 | Arah putaran |
| 5 | TB6612FNG AIN2 | GPIO27 | Arah putaran |
| 6 | GPIO33 | Salah satu kontak NC e-stop | Kontak NC lain menuju STBY |
| 7 | TB6612FNG STBY | Kontak NC e-stop lainnya | Tambahkan resistor 100 kΩ dari STBY ke GND |
| 8 | TB6612FNG VCC | 3V3 ESP32 | Catu logika driver |
| 9 | Encoder VCC | 3V3 ESP32 | Hanya jika encoder/modul mendukung 3,3 V |
| 10 | Encoder GND, TB6612FNG GND | GND ESP32 dan GND catu motor | Semua ground menjadi referensi bersama |
| 11 | TB6612FNG VM | Positif catu daya motor | Sesuai rating motor; contoh 12 V |
| 12 | Negatif catu daya motor | GND bersama | Jangan melewatkan kabel ground daya pada jalur sinyal encoder |
| 13 | TB6612FNG AO1 dan AO2 | Dua kabel daya motor DC | Bukan kabel encoder |
| 14 | Kapasitor 470 µF dan 100 nF | Antara VM dan GND dekat driver | Perhatikan polaritas kapasitor elektrolit |

GPIO34 dan GPIO35 adalah input-only dan tidak memiliki pull-up internal. Karena itu, dua resistor eksternal pada tabel wajib dipasang bila keluaran encoder open-collector. Jika modul encoder sudah memiliki pull-up ke 3,3 V, resistor tersebut boleh tetap dipasang secara paralel. Seluruh GPIO yang dipilih menghindari UART0 pada GPIO1/3 dan pin strapping yang dilarang untuk beban saat boot. Jangan mengandalkan warna kabel motor karena setiap produsen dapat berbeda; identifikasi kabel berdasarkan datasheet.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE

1. Pasang paket **esp32 by Espressif Systems** versi 3.x melalui Boards Manager.
2. Pilih **Tools → Board → esp32 → ESP32 Dev Module**.
3. Pasang **PubSubClient 2.8.x** karya Nick O'Leary dan **ArduinoJson 7.3.x** karya Benoît Blanchon melalui Library Manager.
4. Pilih port ESP32 dan atur Serial Monitor ke **115200 baud**.
5. Salin kode pada bagian 7, lalu ganti `NAMA_WIFI`, `PASSWORD_WIFI`, `USER_MQTT`, `PASS_MQTT`, dan `BROKER_MQTT` sesuai jaringan praktikum.

### B. Menyiapkan Mosquitto dan Node-RED

1. Jalankan Mosquitto lokal pada port 1883 dengan akun MQTT (bukan anonim), lalu catat IP komputer, misalnya `192.168.1.10`.
2. Buka Node-RED melalui `http://localhost:1880`. Pasang `node-red-dashboard` jika belum tersedia, lalu atur kredensial MQTT pada node MQTT sesuai `USER_MQTT`/`PASS_MQTT`.
3. Buat **mqtt in** untuk `/telemetry`, lalu hubungkan ke node **JSON**. Gunakan tiga node **change** untuk memilih `payload.value`, `payload.setpoint_rpm`, dan `payload.pwm` menuju dua node **chart**.
4. Buat slider setpoint dan numeric Kp, Ki, Kd. Masing-masing masuk ke node **function**, lalu ke satu **mqtt out** untuk `/cmd`. Contoh function setpoint:

   ```javascript
   msg.payload = {ts_ms: Date.now(), parameter: "setpoint",
                  value: Number(msg.payload), unit: "rpm", quality: "good"};
   return msg;
   ```

   Untuk gain, ganti `parameter` dan `unit`: `kp` dengan `pwm/rpm`, `ki` dengan `pwm/(rpm.s)`, atau `kd` dengan `pwm.s/rpm`.
5. Hubungkan **mqtt in** untuk `/state` dan `/alarm` melalui node JSON menuju node **text**. Untuk `/status`, hubungkan langsung ke node **text** karena payloadnya teks biasa `online`/`offline`, bukan JSON. Deploy flow dan buka dashboard.

| Jenis | Topik lengkap | Arah | Retain |
|---|---|---|---|
| `cmd` | `pabrik/lab/motordc1/cmd` | Node-RED → ESP32 | Tidak |
| `telemetry` | `pabrik/lab/motordc1/telemetry` | ESP32 → Node-RED | Tidak |
| `state` | `pabrik/lab/motordc1/state` | ESP32 → Node-RED | Ya |
| `alarm` | `pabrik/lab/motordc1/alarm` | ESP32 → Node-RED | Tidak |
| `status` LWT | `pabrik/lab/motordc1/status` | ESP32 → Node-RED | Ya |

Perintah `/cmd` memakai `parameter` berisi `setpoint`, `kp`, `ki`, atau `kd`. Jangan me-retain cmd agar perintah lama tidak menggerakkan motor setelah reconnect. Setpoint 0 harus dikirim sebelum mengubah konfigurasi dashboard.

### C. Merangkai dan Memeriksa Motor

1. Matikan seluruh daya dan rangkai sesuai tabel koneksi.
2. Pastikan e-stop NC, pull-down STBY, pull-up encoder, kapasitor, dan ground bersama telah terpasang.
3. Pastikan poros dan dudukan bebas dari kabel atau benda yang dapat terjepit.
4. Beri daya logika, unggah program, lalu beri daya motor dengan setpoint masih 0.
5. Kirim `Kp = 0,5`, `Ki = 0`, `Kd = 0`, kemudian setpoint 20 RPM. Amati tanda RPM pada Serial Monitor. Jika RPM berlawanan dengan tanda perintah, kirim setpoint 0, matikan daya, lalu perbaiki urutan kanal encoder atau konstanta arah.
6. Tekan e-stop latching ketika setpoint rendah sedang aktif. Motor harus berhenti meskipun program masih berjalan. Kirim setpoint 0 lebih dulu, pastikan motor sudah berhenti, lalu putar-lepas e-stop. Jangan melepas e-stop saat setpoint masih aktif.

### D. Menguji MQTT

Pengujian dapat dilakukan dari terminal komputer. Ganti alamat broker sesuai kondisi jaringan.

```bash
mosquitto_sub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t 'pabrik/lab/motordc1/+' -v
mosquitto_pub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t pabrik/lab/motordc1/cmd -m '{"ts_ms":1,"parameter":"kp","value":0.8,"unit":"pwm/rpm","quality":"good"}'
mosquitto_pub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t pabrik/lab/motordc1/cmd -m '{"ts_ms":2,"parameter":"ki","value":0,"unit":"pwm/(rpm.s)","quality":"good"}'
mosquitto_pub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t pabrik/lab/motordc1/cmd -m '{"ts_ms":3,"parameter":"kd","value":0,"unit":"pwm.s/rpm","quality":"good"}'
mosquitto_pub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t pabrik/lab/motordc1/cmd -m '{"ts_ms":4,"parameter":"setpoint","value":60,"unit":"rpm","quality":"good"}'
```

Amati apakah RPM mengikuti setpoint. Untuk berhenti, kirim `/cmd` dengan `parameter` `setpoint` dan `value` 0. Jangan mengirim gain besar sekaligus.

### E. Melakukan Tuning dan Respons Step

1. Catat konstanta encoder, rasio gearbox, dan batas RPM pada tabel pengamatan.
2. Mulai dengan Kp kecil, Ki = 0, dan Kd = 0. Ubah setpoint dari 0 ke 60 RPM.
3. Simpan tangkapan grafik atau salin data pengamatan. Catat waktu naik, puncak RPM, waktu tunak, dan error rata-rata.
4. Naikkan Kp bertahap. Ulangi step yang sama agar perbandingan adil.
5. Tambahkan Ki untuk memperbaiki error tunak, lalu Kd kecil bila diperlukan.
6. Untuk metode Ziegler–Nichols, lakukan hanya pada motor terpasang aman dan tanpa beban berbahaya. Catat Ku dan Pu, hitung gain dari tabel teori, lalu uji dengan setpoint rendah.
7. Beri gangguan berupa beban latihan ringan yang telah disiapkan guru. Jangan menahan poros dengan tangan.
8. Putuskan koneksi broker saat motor berputar. Setelah 10 sekon, setpoint aktif harus menjadi 0 dan motor berhenti. Sambungkan kembali broker dan pastikan MQTT tersambung otomatis tanpa menghidupkan motor dari perintah lama.
9. Jika muncul alarm `stall` dan state berkualitas `fault`, matikan catu motor lalu periksa mekanisme. Setelah aman, hidupkan catu, kirim setpoint 0 untuk membuka kunci, dan mulai dengan setpoint rendah. Jangan reset sebelum penyebabnya diperbaiki.

## 7. Kode Program Lengkap

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <driver/gpio.h>
#include <math.h>
#include <string.h>

const char* NAMA_WIFI = "NAMA_WIFI";
const char* PASSWORD_WIFI = "PASSWORD_WIFI";
const char* USER_MQTT = "siswa_lab";
const char* PASS_MQTT = "GANTI_PASSWORD_MQTT";
const char* BROKER_MQTT = "192.168.1.10";
const uint16_t PORT_MQTT = 1883;

const char* TOPIK_CMD = "pabrik/lab/motordc1/cmd";
const char* TOPIK_TELEMETRI = "pabrik/lab/motordc1/telemetry";
const char* TOPIK_STATE = "pabrik/lab/motordc1/state";
const char* TOPIK_ALARM = "pabrik/lab/motordc1/alarm";
const char* TOPIK_STATUS = "pabrik/lab/motordc1/status";

const uint8_t PIN_ENCODER_A = 34;
const uint8_t PIN_ENCODER_B = 35;
const uint8_t PIN_PWMA = 25;
const uint8_t PIN_AIN1 = 26;
const uint8_t PIN_AIN2 = 27;
const uint8_t PIN_STBY = 33;

const float PULSA_ENCODER_MOTOR = 11.0;
const float RASIO_GEARBOX = 30.0;
const float PINGGIR_PER_PULSA = 2.0;
const float COUNT_PER_REV = PULSA_ENCODER_MOTOR * RASIO_GEARBOX * PINGGIR_PER_PULSA;
const float ARAH_ENCODER = 1.0;
const float RPM_MAKSIMUM = 300.0;

const unsigned long INTERVAL_KONTROL_MS = 20;
const float TS = INTERVAL_KONTROL_MS / 1000.0;
const unsigned long INTERVAL_TELEMETRI_MS = 200;
const unsigned long INTERVAL_SERIAL_MS = 500;
const unsigned long INTERVAL_KONEKSI_MS = 5000;
const unsigned long BATAS_PUTUS_MQTT_MS = 10000;
const float PWM_MAKSIMUM = 255.0;
const float BATAS_INTEGRAL = 255.0;
const float RPM_STALL = 2.0;
const float PWM_MINIMAL_STALL = 60.0;
const unsigned long WAKTU_STALL_MS = 2000;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
portMUX_TYPE muxEncoder = portMUX_INITIALIZER_UNLOCKED;
volatile int32_t hitunganEncoder = 0;

float setpointRpm = 0.0;
float rpmSaatIni = 0.0;
float rpmSebelumnya = 0.0;
float kp = 0.0;
float ki = 0.0;
float kd = 0.0;
float integral = 0.0;
float outputPid = 0.0;
bool statusStall = false;

unsigned long kontrolSebelumnya = 0;
unsigned long telemetriSebelumnya = 0;
unsigned long serialSebelumnya = 0;
unsigned long percobaanWifiSebelumnya = 0;
unsigned long percobaanMqttSebelumnya = 0;
unsigned long mqttPutusSejak = 0;
unsigned long stallSejak = 0;

void IRAM_ATTR isrEncoder() {
  int a = gpio_get_level((gpio_num_t)PIN_ENCODER_A);
  int b = gpio_get_level((gpio_num_t)PIN_ENCODER_B);

  portENTER_CRITICAL_ISR(&muxEncoder);
  // Ditulis sebagai assignment karena ++/-- pada variabel volatile usang di C++20.
  if (a == b) {
    hitunganEncoder = hitunganEncoder - 1;
  } else {
    hitunganEncoder = hitunganEncoder + 1;
  }
  portEXIT_CRITICAL_ISR(&muxEncoder);
}

void aturMotor(float perintah) {
  int pwm = constrain((int)roundf(fabsf(perintah)), 0, 255);
  ledcWrite(PIN_PWMA, 0);

  if (pwm == 0) {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, LOW);
  } else if (perintah > 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
  }

  ledcWrite(PIN_PWMA, pwm);
}

void resetPid() {
  integral = 0.0;
  outputPid = 0.0;
  rpmSebelumnya = rpmSaatIni;
}

void kontrolPid() {
  int32_t jumlahPulsa;
  portENTER_CRITICAL(&muxEncoder);
  jumlahPulsa = hitunganEncoder;
  hitunganEncoder = 0;
  portEXIT_CRITICAL(&muxEncoder);

  rpmSaatIni = ARAH_ENCODER * (float)jumlahPulsa * 60.0 / (COUNT_PER_REV * TS);

  if (fabsf(setpointRpm) < 0.01) {
    resetPid();
    aturMotor(0.0);
    return;
  }

  float error = setpointRpm - rpmSaatIni;
  float proporsional = kp * error;
  float derivatif = -kd * (rpmSaatIni - rpmSebelumnya) / TS;
  float outputTanpaBatas = proporsional + integral + derivatif;
  float output = constrain(outputTanpaBatas, -PWM_MAKSIMUM, PWM_MAKSIMUM);

  bool tidakJenuh = outputTanpaBatas == output;
  bool jenuhTapiErrorMembantu =
    (outputTanpaBatas > PWM_MAKSIMUM && error < 0.0) ||
    (outputTanpaBatas < -PWM_MAKSIMUM && error > 0.0);

  if (tidakJenuh || jenuhTapiErrorMembantu) {
    integral += ki * error * TS;
    integral = constrain(integral, -BATAS_INTEGRAL, BATAS_INTEGRAL);
  }

  outputPid = constrain(proporsional + integral + derivatif,
                        -PWM_MAKSIMUM, PWM_MAKSIMUM);
  aturMotor(outputPid);
  rpmSebelumnya = rpmSaatIni;
}

void kirimStatus(const char* nilai) {
  if (!mqtt.connected()) {
    return;
  }

  mqtt.publish(TOPIK_STATUS, nilai, true);
}

void kirimState() {
  if (!mqtt.connected()) {
    return;
  }

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["value"] = setpointRpm;
  doc["unit"] = "rpm";
  doc["quality"] = statusStall ? "fault" : "good";
  doc["kp"] = kp;
  doc["ki"] = ki;
  doc["kd"] = kd;
  doc["stall"] = statusStall;

  char payload[256];
  serializeJson(doc, payload);
  mqtt.publish(TOPIK_STATE, payload, true);
}

void kirimAlarm(const char* kode) {
  if (!mqtt.connected()) {
    return;
  }

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["value"] = kode;
  doc["unit"] = "none";
  doc["quality"] = "fault";

  char payload[192];
  serializeJson(doc, payload);
  mqtt.publish(TOPIK_ALARM, payload);
}

void periksaStall(unsigned long sekarang) {
  bool kondisiStall = !statusStall &&
                      fabsf(setpointRpm) >= 0.01 &&
                      fabsf(rpmSaatIni) < RPM_STALL &&
                      fabsf(outputPid) >= PWM_MINIMAL_STALL;

  if (kondisiStall) {
    if (stallSejak == 0) {
      stallSejak = sekarang;
    } else if (sekarang - stallSejak >= WAKTU_STALL_MS) {
      statusStall = true;
      setpointRpm = 0.0;
      resetPid();
      aturMotor(0.0);
      stallSejak = 0;
      kirimAlarm("stall");
      kirimState();
      Serial.println("STALL: PWM dimatikan. Perbaiki mekanis, lalu kirim setpoint 0.");
    }
  } else if (!statusStall) {
    stallSejak = 0;
  }
}

void terimaMqtt(char* topik, byte* payload, unsigned int panjang) {
  if (strcmp(topik, TOPIK_CMD) != 0) {
    return;
  }

  JsonDocument doc;
  DeserializationError galat = deserializeJson(
    doc, (const char*)payload, panjang
  );
  if (galat) {
    Serial.printf("JSON ditolak: %s.\n", galat.c_str());
    return;
  }

  if ((!doc["ts_ms"].is<uint64_t>() && !doc["ts_ms"].is<int64_t>()) ||
      (!doc["value"].is<float>() && !doc["value"].is<int64_t>()) ||
      !doc["unit"].is<const char*>() ||
      !doc["quality"].is<const char*>() ||
      !doc["parameter"].is<const char*>()) {
    Serial.println("Perintah ditolak: field JSON wajib belum lengkap.");
    return;
  }

  const char* quality = doc["quality"].as<const char*>();
  const char* parameter = doc["parameter"].as<const char*>();
  float nilai = doc["value"].as<float>();
  if (strcmp(quality, "good") != 0 || !isfinite(nilai)) {
    Serial.println("Perintah ditolak: quality atau value tidak valid.");
    return;
  }

  if (strcmp(parameter, "setpoint") == 0) {
    float setpointBaru = constrain(nilai, -RPM_MAKSIMUM, RPM_MAKSIMUM);
    if (statusStall) {
      if (fabsf(setpointBaru) >= 0.01) {
        Serial.println("Setpoint ditolak: kirim 0 untuk reset stall.");
        return;
      }
      statusStall = false;
      stallSejak = 0;
      Serial.println("Status stall direset.");
    }
    setpointRpm = setpointBaru;
    if (fabsf(setpointRpm) < 0.01) {
      resetPid();
      aturMotor(0.0);
    }
  } else if (strcmp(parameter, "kp") == 0 && nilai >= 0.0 && nilai <= 50.0) {
    kp = nilai;
    resetPid();
  } else if (strcmp(parameter, "ki") == 0 && nilai >= 0.0 && nilai <= 500.0) {
    ki = nilai;
    resetPid();
  } else if (strcmp(parameter, "kd") == 0 && nilai >= 0.0 && nilai <= 50.0) {
    kd = nilai;
    resetPid();
  } else {
    Serial.println("Parameter atau nilai di luar rentang ditolak.");
    return;
  }

  Serial.printf("Perintah %s = %.4f | Kp=%.4f Ki=%.4f Kd=%.4f\n",
                parameter, nilai, kp, ki, kd);
  kirimState();
}

void hubungkanMqtt() {
  String idClient = "esp32-lab-motordc1-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("Menghubungkan MQTT... ");

  if (mqtt.connect(idClient.c_str(), USER_MQTT, PASS_MQTT,
                   TOPIK_STATUS, 1, true, "offline")) {
    Serial.println("berhasil.");
    kirimStatus("online");
    mqtt.subscribe(TOPIK_CMD, 1);
    kirimState();
    mqttPutusSejak = millis();
  } else {
    Serial.printf("gagal, rc=%d.\n", mqtt.state());
  }
}

void kelolaKoneksi(unsigned long sekarang) {
  if (WiFi.status() != WL_CONNECTED) {
    if (sekarang - percobaanWifiSebelumnya >= INTERVAL_KONEKSI_MS) {
      percobaanWifiSebelumnya = sekarang;
      Serial.println("Mencoba menghubungkan WiFi...");
      WiFi.disconnect();
      WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);
    }
    return;
  }

  if (!mqtt.connected() &&
      fabsf(setpointRpm) < 0.01 &&
      sekarang - percobaanMqttSebelumnya >= INTERVAL_KONEKSI_MS) {
    percobaanMqttSebelumnya = sekarang;
    hubungkanMqtt();
    percobaanMqttSebelumnya = millis();
  }
}

void periksaFailsafe(unsigned long sekarang) {
  if (mqtt.connected()) {
    mqttPutusSejak = sekarang;
    return;
  }

  if (sekarang - mqttPutusSejak >= BATAS_PUTUS_MQTT_MS &&
      fabsf(setpointRpm) >= 0.01) {
    Serial.println("Fail-safe: MQTT terputus 10 s, motor dihentikan.");
    setpointRpm = 0.0;
    resetPid();
    aturMotor(0.0);
  }
}

void kirimTelemetri() {
  if (!mqtt.connected()) {
    return;
  }

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["value"] = rpmSaatIni;
  doc["unit"] = "rpm";
  doc["quality"] = statusStall ? "fault" : "good";
  doc["setpoint_rpm"] = setpointRpm;
  doc["pwm"] = outputPid;

  char payload[256];
  serializeJson(doc, payload);
  mqtt.publish(TOPIK_TELEMETRI, payload);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_ENCODER_A, INPUT);
  pinMode(PIN_ENCODER_B, INPUT);
  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_STBY, OUTPUT);
  digitalWrite(PIN_AIN1, LOW);
  digitalWrite(PIN_AIN2, LOW);
  digitalWrite(PIN_STBY, HIGH);

  if (!ledcAttach(PIN_PWMA, 20000, 8)) {
    Serial.println("PWM gagal disiapkan.");
  }
  aturMotor(0.0);
  attachInterrupt(PIN_ENCODER_A, isrEncoder, CHANGE);

  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);

  mqtt.setSocketTimeout(2);
  mqtt.setServer(BROKER_MQTT, PORT_MQTT);
  mqtt.setCallback(terimaMqtt);
  mqtt.setBufferSize(512);
  mqtt.setKeepAlive(15);

  unsigned long sekarang = millis();
  kontrolSebelumnya = sekarang;
  telemetriSebelumnya = sekarang;
  serialSebelumnya = sekarang;
  percobaanWifiSebelumnya = sekarang - INTERVAL_KONEKSI_MS;
  percobaanMqttSebelumnya = sekarang - INTERVAL_KONEKSI_MS;
  mqttPutusSejak = sekarang;

  Serial.println("JS-M04 siap. Setpoint awal 0 RPM.");
}

void loop() {
  unsigned long sekarang = millis();

  kelolaKoneksi(sekarang);
  if (mqtt.connected()) {
    mqtt.loop();
  }

  sekarang = millis();
  periksaFailsafe(sekarang);

  if (sekarang - kontrolSebelumnya >= 2 * INTERVAL_KONTROL_MS) {
    portENTER_CRITICAL(&muxEncoder);
    hitunganEncoder = 0;
    portEXIT_CRITICAL(&muxEncoder);
    rpmSebelumnya = rpmSaatIni;
    kontrolSebelumnya = sekarang;
    telemetriSebelumnya = sekarang;
    serialSebelumnya = sekarang;
    Serial.println("Jeda loop terdeteksi; sampel encoder dibuang dan PID disinkronkan ulang.");
  }

  if (sekarang - kontrolSebelumnya >= INTERVAL_KONTROL_MS) {
    kontrolSebelumnya += INTERVAL_KONTROL_MS;
    kontrolPid();
    periksaStall(sekarang);
  }

  if (sekarang - telemetriSebelumnya >= INTERVAL_TELEMETRI_MS) {
    telemetriSebelumnya += INTERVAL_TELEMETRI_MS;
    kirimTelemetri();
  }

  if (sekarang - serialSebelumnya >= INTERVAL_SERIAL_MS) {
    serialSebelumnya += INTERVAL_SERIAL_MS;
    Serial.printf("RPM=%.2f SP=%.2f PWM=%.1f Kp=%.3f Ki=%.3f Kd=%.3f STALL=%d WiFi=%d MQTT=%d\n",
                  rpmSaatIni, setpointRpm, outputPid, kp, ki, kd, statusStall,
                  WiFi.status() == WL_CONNECTED, mqtt.connected());
  }
}
```

### Cara Kerja Program

1. Interrupt kanal A menambah atau mengurangi hitungan berdasarkan hubungan kanal A dan B. Critical section melindungi variabel 32 bit saat disalin dan dihapus oleh loop kontrol.
2. Fungsi `kontrolPid()` dijadwalkan dengan `millis()` setiap 20 ms. Penjadwal menambahkan 20 ms ke waktu acuan, bukan memulai hitungan dari waktu yang berubah-ubah, sehingga periode rata-rata tetap. Jika loop tertunda hingga `>= 2 × 20 ms`, penjadwal resinkronisasi `kontrolSebelumnya`, `telemetriSebelumnya`, dan `serialSebelumnya` ke waktu sekarang, membuang hitungan pulsa encoder yang menumpuk dalam critical section, menyamakan RPM sebelumnya, dan melewati satu siklus PID tanpa memperbarui integral/derivatif. Dengan begitu tidak terjadi lonjakan RPM palsu maupun burst paket setelah jeda.
3. RPM dihitung dari pulsa yang terkumpul. Jika setpoint 0, integral dihapus dan motor diberi PWM 0.
4. PID dihitung dalam satuan PWM. Conditional integration dan batas integral mencegah windup. Nilai output negatif membalik arah melalui AIN1 dan AIN2.
5. `ledcAttach()` adalah API LEDC pada Arduino core ESP32 v3.x. PWM memakai pin langsung sehingga tidak memakai `ledcSetup()` dari API lama.
6. Perangkat berlangganan `/cmd` dengan QoS 1. Callback memvalidasi JSON dan field wajib, membatasi setpoint/gain, lalu mempublish state terbaru. Setpoint dan gain tidak disimpan permanen setelah restart.
7. WiFi dan MQTT diperiksa tanpa `delay()`. Percobaan sambung ulang dilakukan setiap 5 sekon dengan autentikasi `USER_MQTT`/`PASS_MQTT`. Percobaan connect MQTT hanya dijalankan saat setpoint 0 agar `mqtt.connect()` yang dapat menunggu hingga 2 detik tidak memblokir loop PID saat motor berputar; bila broker tetap mati, fail-safe 10 sekon menghentikan motor lebih dulu. LWT retained pada `/status` membawa teks biasa `offline` (QoS 1), lalu `online` diterbitkan retained setelah tersambung. `mqtt.setSocketTimeout(2)` membatasi waktu tunggu soket MQTT 2 detik agar loop tidak tertahan saat broker tidak menjawab.
8. Jika MQTT terputus 10 sekon ketika setpoint aktif, fail-safe mengubahnya menjadi 0 sehingga percobaan sambung ulang dapat berjalan lagi. `/telemetry` membawa `value` sebagai RPM, `setpoint_rpm`, dan `pwm` setiap 200 ms.
9. Fungsi `periksaStall()` mematikan PWM setelah RPM di bawah 2 dan output minimal 60 bertahan 2 sekon. `/alarm` berisi `stall`, `/state` berkualitas `fault`, dan setpoint nonzero ditolak sampai reset dengan setpoint 0.
10. E-stop wajib bertipe latching (putar-lepas). Karena ESP32 tidak membaca kontak bantu e-stop, kirim setpoint 0 dan pastikan motor berhenti sebelum melepas e-stop agar motor tidak menyentak saat jalur STBY kembali HIGH.

## 8. Tabel Pengamatan

### A. Identitas Motor dan Kalibrasi

| Besaran | Nilai |
|---|---|
| Tegangan motor tertera pada nameplate |  |
| Rasio gearbox |  |
| Pulsa encoder per putaran poros motor |  |
| `COUNT_PER_REV` yang digunakan |  |
| Arah putaran positif |  |
| Alamat IP broker MQTT |  |

### B. Hasil Tuning Ziegler–Nichols

| Pengamatan | Nilai |
|---|---|
| Ku |  |
| Pu (sekon) |  |
| Kp PID = 0,60 Ku |  |
| Ki PID = 1,20 Ku / Pu |  |
| Kd PID = 0,075 Ku × Pu |  |

### C. Respons Step

Gunakan perubahan setpoint dan durasi yang sama untuk setiap percobaan.

| No | Kp | Ki | Kd | Step RPM | RPM puncak | Overshoot (%) | Waktu naik (s) | Waktu tunak (s) | Error tunak (RPM) |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 |  |  |  | 0 → 60 |  |  |  |  |  |
| 2 |  |  |  | 0 → 60 |  |  |  |  |  |
| 3 |  |  |  | 0 → 60 |  |  |  |  |  |
| 4 |  |  |  | 60 → 100 |  |  |  |  |  |
| 5 |  |  |  | 100 → 60 |  |  |  |  |  |

### D. Gangguan dan Fail-safe

| Kondisi | Respons yang diamati | Kesimpulan |
|---|---|---|
| Beban latihan ringan ditambahkan |  |  |
| Proteksi stall diuji dengan alat khusus dari guru (jika tersedia) |  |  |
| E-stop ditekan |  |  |
| Broker dimatikan selama lebih dari 10 sekon |  |  |
| Broker dinyalakan kembali |  |  |
| WiFi dimatikan lalu dihidupkan |  |  |

## 9. Pertanyaan

1. Mengapa PWM tetap tidak dapat menjamin RPM tetap ketika beban motor berubah?
2. Hitung RPM jika diperoleh 33 hitungan dalam 20 ms dan `COUNT_PER_REV = 660`.
3. Mengapa kanal B tetap diperlukan walaupun perhitungan jumlah pulsa hanya memakai interrupt kanal A?
4. Jelaskan perbedaan peran Ki dan Kd dalam memperbaiki respons motor.
5. Apa yang terjadi jika integral tetap bertambah saat PWM telah mencapai 255? Bagaimana program mencegahnya?
6. Mengapa derivatif pada program dihitung dari perubahan RPM, bukan langsung dari perubahan error?
7. Sebuah pengujian 100 RPM menghasilkan puncak 118 RPM. Hitung overshoot-nya.
8. Mengapa perintah MQTT setpoint sebaiknya tidak memakai retain pada sistem ini?
9. Apa perbedaan fungsi e-stop perangkat keras dan fail-safe MQTT pada program?
10. Bagaimana pengaruh `COUNT_PER_REV` yang dua kali terlalu besar terhadap RPM yang ditampilkan dan proses tuning?

## Tantangan Level Raja

Kerjakan setelah pengujian dasar berhasil dan tetap gunakan setpoint rendah.

1. **Estimator kecepatan:** tambahkan filter low-pass pada RPM dan bandingkan derau, keterlambatan, serta Kd maksimum yang masih dapat digunakan. Jelaskan mengapa filter berlebihan membuat kontrol kurang stabil.
2. **Feedforward:** buat model awal `PWM = Kff × setpoint + hasil PID`. Tentukan Kff dari beberapa pasangan data PWM–RPM loop terbuka, lalu buktikan apakah waktu naik membaik tanpa menambah overshoot.
3. **Uji gangguan terukur:** gunakan beban latihan yang aman dan dapat diulang. Bandingkan penurunan RPM serta waktu pemulihan untuk kontrol P, PI, dan PID.
4. **Anti-windup pembanding:** dokumentasikan respons dengan conditional integration aktif, lalu nonaktifkan sementara hanya pada salinan program untuk pengujian setpoint kecil. Bandingkan overshoot dan kembalikan fitur keselamatan setelah selesai.
5. **Data industri:** simpan payload `/telemetry` dan `/alarm` ke InfluxDB melalui Node-RED, lalu buat laporan respons step otomatis dengan waktu, overshoot, dan error tunak.
6. **Kontrol dua arah:** uji perpindahan `+60 → 0 → -60 RPM` dengan jeda berhenti. Rancang batas perubahan setpoint agar arus dan kejut mekanis tidak berlebihan.

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan dan hasil praktikum. Sertakan kombinasi gain terbaik, alasan pemilihannya, dan bukti dari grafik respons step.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| RPM selalu 0 | Encoder tidak mendapat daya, pull-up belum ada, atau `COUNT_PER_REV`/kabel salah | Periksa 3V3, GND, resistor 10 kΩ, kanal A, dan datasheet encoder |
| RPM berubah tanda atau arah tidak sesuai | Urutan kanal A/B atau konstanta arah belum sesuai | Matikan daya, tukar A/B atau ubah `ARAH_ENCODER` |
| RPM melonjak tidak wajar | Ground tidak bersama, kabel encoder dekat kabel motor, atau pulsa tidak sesuai konstanta | Rapikan kabel, satukan GND, jauhkan sinyal dari daya, periksa rasio dan PPR |
| Motor tidak berputar tetapi PWM tidak nol | VM belum ada, STBY rendah, e-stop terbuka, atau output belum mengatasi gesekan | Periksa suplai, jalur STBY, e-stop, AO1/AO2, lalu mulai dengan gain yang wajar |
| Motor langsung berputar penuh | Kp/Ki terlalu besar, arah feedback salah, atau RPM terukur tidak benar | Kirim setpoint 0, tekan e-stop, kecilkan gain, dan perbaiki polaritas feedback |
| Berputar lambat sebelum setpoint tercapai | Kp terlalu kecil atau suplai/driver membatasi daya | Naikkan Kp bertahap dan periksa tegangan VM saat berbeban |
| Overshoot dan ayunan besar | Kp/Ki terlalu besar atau windup | Kurangi Kp/Ki, pastikan anti-windup aktif, lalu coba Kd kecil |
| PWM bergerigi dan motor berbunyi kasar | Kd terlalu besar terhadap kuantisasi encoder | Kurangi Kd, periksa konstanta encoder, atau tambahkan filter ringan |
| Steady-state error tidak hilang | Ki masih nol/kecil atau integral mencapai batas | Tambahkan Ki bertahap dan periksa apakah motor sudah mencapai batas kemampuannya |
| MQTT tidak tersambung | IP broker salah, WiFi berbeda, broker mati, atau firewall menutup port 1883 | Cocokkan IP/jaringan, jalankan Mosquitto, dan izinkan port hanya pada jaringan lokal |
| Motor berhenti setelah broker terputus | Fail-safe 10 sekon bekerja | Pulihkan broker, lalu kirim kembali setpoint secara sadar mulai dari nilai rendah |
| Motor berhenti dan muncul alarm `stall` | Poros macet atau RPM nol terlalu lama saat PID memberi daya | Matikan catu, perbaiki mekanis/encoder, lalu kirim setpoint 0 sebelum memulai dari nilai rendah |
| Setpoint nonzero ditolak setelah stall | Kunci stall masih aktif | Kirim setpoint 0 untuk reset setelah penyebab stall diperbaiki |
| Perintah JSON ditolak | Field wajib hilang, quality bukan good, parameter salah, atau gain di luar rentang | Cocokkan payload dengan contoh `/cmd` dan periksa nilai numeriknya |
| Program gagal compile pada bagian LEDC | Core ESP32 lama masih terpasang | Gunakan core esp32 v3.x karena kode memakai `ledcAttach()` |
| ESP32 reset saat motor mulai | Suplai drop atau arus balik mengganggu logika | Pisahkan suplai motor yang memadai, pasang kapasitor dekat driver, dan perbaiki ground |

## 12. Sumber

1. Espressif Systems, **Arduino-ESP32 LEDC API**, https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html
2. Espressif Systems, **Arduino-ESP32 WiFi API**, https://docs.espressif.com/projects/arduino-esp32/en/latest/api/wifi.html
3. Nick O'Leary, **PubSubClient API Documentation**, https://pubsubclient.knolleary.net/api
4. Benoît Blanchon, **ArduinoJson 7 Documentation**, https://arduinojson.org/v7/doc/
5. Toshiba Electronic Devices & Storage Corporation, **TB6612FNG Datasheet**, https://toshiba.semicon-storage.com/us/semiconductor/product/motor-driver-ics/brushed-dc-motor-driver-ics/detail.TB6612FNG.html
6. K. J. Åström dan T. Hägglund, **PID Controllers: Theory, Design, and Tuning**, Instrument Society of America.
7. OASIS, **MQTT Version 3.1.1 Specification**, https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/mqtt-v3.1.1.html
