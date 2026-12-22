# JS-M02 — Sensor Industri 4–20 mA untuk Monitoring Level Tangki

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | 4 × 45 menit |
| Nama/NIS | ........................................................ |
| Board | ESP32 DevKit V1, Arduino IDE, core ESP32 v3.x (kode lolos kompilasi tanpa error/warning pada core 3.3.13 dan 4.0.0, Adafruit ADS1X15 2.6.2, PubSubClient 2.8; belum diuji di hardware) |
| Versi pustaka | Adafruit ADS1X15 v2.5.0; PubSubClient v2.8.0 |
| Topik praktikum | Transmitter 2-wire 4–20 mA, ADS1115, dan MQTT |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Menjelaskan arus 4–20 mA sebagai sinyal pengukuran dan *live zero*.
2. Merangkai transmitter 2-wire dengan catu 24 VDC dan resistor shunt 150 Ω.
3. Membaca tegangan shunt menggunakan ADS1115 yang dicatu 3,3 V melalui I2C.
4. Mengonversi tegangan menjadi arus, persentase level, dan tinggi level dalam cm.
5. Melakukan kalibrasi dua titik berdasarkan kondisi tangki atau alat kalibrasi.
6. Mendeteksi kabel putus/fault di bawah 3,6 mA, saturasi pada 3,6–<3,8 mA dan >20,5–21,0 mA, serta *over-range* di atas 21,0 mA sesuai NAMUR NE43.
7. Mengirim JSON ke broker Mosquitto lokal dengan topik `pabrik/lab/tangki1/<jenis>`.
8. Membuat program dengan penjadwalan `millis()` serta sambung ulang Wi-Fi dan MQTT otomatis.
9. Menerapkan pemasangan yang aman dan membaca data pengukuran secara kritis.

## 3. Dasar Teori Singkat

### Arus 4–20 mA dan Live Zero

Transmitter industri mengubah besaran fisik, misalnya tekanan atau level, menjadi arus listrik. Pada rentang standar, arus **4 mA** menyatakan batas bawah pengukuran dan **20 mA** menyatakan batas atas. Contoh pada praktikum ini adalah level 0–100 cm. Jika transmitter sudah diskalakan sesuai rentang tersebut, 4 mA berarti tangki kosong, 12 mA berarti sekitar setengah penuh, dan 20 mA berarti penuh.

Sinyal arus cocok untuk kabel panjang karena arus loop tidak berkurang oleh resistansi kabel selama tegangan catu mencukupi. Kabel sinyal tetap dijauhkan dari motor dan inverter untuk mengurangi gangguan.

**Live zero** berarti nol proses diwakili arus hidup 4 mA, bukan 0 mA. Tangki kosong dapat dibedakan dari kabel putus: 4 mA menunjukkan transmitter bekerja pada titik nol, sedangkan arus sekitar 0 mA menunjukkan loop tidak bekerja.

Praktikum ini memakai pembagian diagnosis yang mengacu pada **NAMUR NE43**:

| Arus terukur | Diagnosis program | Level yang dikirim |
|---:|---|---|
| `< 3,6 mA` | `FAULT_PUTUS`, fault, atau loop tidak mendapat catu | `null` (JSON) |
| `3,6–<3,8 mA` | `SATURASI_BAWAH`, peringatan di bawah rentang ukur | Dihitung dan dibatasi 0% |
| `3,8–20,5 mA` | `NORMAL`, rentang pengukuran | Dihitung |
| `>20,5–21,0 mA` | `SATURASI_ATAS`, peringatan di atas rentang ukur | Dihitung dan dibatasi 100% |
| `> 21,0 mA` | `FAULT_OVER`, fault transmitter, atau salah rangkaian | `null` (JSON) |

Jika ADS1115 tidak dapat diakses, program memakai diagnosis `FAULT_ADC` (kualitas `fault`) dan mengirim arus serta level sebagai `null`. Daerah saturasi adalah peringatan dan datanya harus ditafsirkan hati-hati. Batas transmitter tertentu dapat berbeda; lembar data alat tetap menjadi acuan.

### Transmitter 2-Wire dan Resistor Shunt

Transmitter **2-wire** memakai dua kabel yang sama untuk menerima catu daya dan mengatur arus pengukuran. Pada susunan shunt sisi rendah, arus mengalir dari terminal +24 VDC, masuk ke transmitter, keluar menuju resistor shunt, lalu kembali ke 0 V catu daya. Resistor shunt mengubah arus menjadi tegangan berdasarkan hukum Ohm:

```text
V = I × R
```

Dengan resistor 150 Ω:

| Arus loop | Tegangan pada shunt 150 Ω |
|---:|---:|
| 4 mA | 0,60 V |
| 12 mA | 1,80 V |
| 20 mA | 3,00 V |
| 20,5 mA | 3,075 V |

Nilai **150 Ω dengan toleransi 0,1%** dipilih agar arus maksimum normal menghasilkan 3,0 V. Tegangan ini masih berada di bawah catu ADS1115 sebesar 3,3 V. **Shunt 250 Ω dilarang pada rangkaian ini** karena 20 mA × 250 Ω = 5 V dan dapat merusak ADS1115 yang dicatu 3,3 V. Daya resistor 150 Ω pada 20 mA adalah `P = I² × R = 0,06 W`. Gunakan resistor 0,5 W dengan koefisien suhu rendah karena perubahan nilai hambatannya langsung mengubah hasil pengukuran.

### ADS1115 dan Antarmuka I2C

ADS1115 adalah ADC eksternal 16-bit dengan pilihan penguatan dan pembacaan diferensial. Modul berkomunikasi melalui I2C: SDA pada GPIO21 dan SCL pada GPIO22.

Alamat I2C **0x48** diperoleh dengan menghubungkan ADDR ke GND. `GAIN_ONE` memberi skala penuh ±4,096 V dan resolusi ideal 0,125 mV/hitungan. Skala tersebut bukan izin melebihi catu: pada pembacaan single-ended, input harus tetap dalam batas aman terhadap GND dan VDD 3,3 V.

ADS1115 membaca tegangan shunt melalui jaringan proteksi. Arus dihitung kembali dengan:

```text
arus_mA = tegangan_V / 150 × 1000
```

Konversi tersebut memerlukan nilai shunt yang benar. Jika resistor yang terpasang ternyata 100 Ω sedangkan program memakai 150 Ω, hasil arus akan salah walaupun tegangan ADC terbaca dengan baik.

### Konversi Level dan Kalibrasi Dua Titik

Kalibrasi dua titik menghubungkan dua arus yang diketahui dengan dua nilai level acuan. Secara umum:

```text
level (%) = L1 + (arus - I1) × (L2 - L1) / (I2 - I1)
```

`I1` dan `I2` adalah arus pada titik kalibrasi pertama dan kedua. `L1` dan `L2` adalah level yang benar pada kedua titik itu. Nilai awal program memakai 4 mA = 0% dan 20 mA = 100%. Setelah kalibrasi, angka tersebut dapat diganti, misalnya menjadi 4,06 mA dan 19,88 mA sesuai hasil pengukuran.

Tinggi cairan kemudian dihitung:

```text
level_cm = level_persen / 100 × tinggi_tangki_cm
```

Program membatasi hasil level pada 0–100% agar sedikit penyimpangan di sekitar 4 atau 20 mA tidak menghasilkan tinggi negatif maupun melebihi tinggi tangki. Nilai arus asli tetap dikirim agar penyimpangan dapat diperiksa.

Pada tangki terbuka, tekanan hidrostatik memenuhi `p = ρ × g × h`, dengan `ρ` massa jenis dan `g` percepatan gravitasi. Rentang transmitter harus sesuai cairan dan tinggi tangki. Praktikum ini menganggap keluaran 4–20 mA sudah mewakili 0–100 cm sehingga ESP32 tidak menghitung tekanan lagi.

### Perlindungan Input

Kesalahan penyambungan di lingkungan 24 VDC dapat merusak input 3,3 V. Rangkaian praktikum menambahkan **resistor seri 1 kΩ 0,5 W**, **TVS 3,3 V berkebocoran rendah** dari A0 ke GND, dan kapasitor 100 nF pada A0. Resistor membatasi arus ketika terjadi tegangan berlebih, TVS memotong lonjakan di atas batas amannya, dan kapasitor bersama resistor membentuk tapis sederhana untuk mengurangi derau cepat. Pilih TVS yang kebocoran arusnya cukup kecil pada tegangan ukur sampai 3,075 V agar tidak menggeser pembacaan.

**PTC resettable 50 mA** dipasang seri antara +24 VDC dan transmitter. PTC menahan arus normal 4–20 mA, tetapi memanas dan menaikkan hambatannya saat hubung singkat sehingga arus loop dibatasi. Nilai PTC harus mempunyai tegangan kerja minimal 30 V dan karakteristik yang sesuai suhu lingkungan.

Proteksi tersebut mengurangi risiko kerusakan, tetapi tidak membuat rangkaian boleh dihubungkan sembarangan ke 24 V. Sistem instalasi yang sesungguhnya dapat memerlukan isolasi galvanis, TVS yang dipilih berdasarkan analisis rangkaian, sekering, terminal pelindung, dan pengkabelan sesuai standar pabrik.

### MQTT pada Pemantauan Tangki

MQTT memakai pola publikasi dan langganan melalui broker Mosquitto. Kontrak topik M02 adalah `pabrik/<area>/<perangkat>/<jenis>`:

```text
pabrik/lab/tangki1/telemetry
pabrik/lab/tangki1/state
pabrik/lab/tangki1/alarm
pabrik/lab/tangki1/status
```

Topik `cmd` dicadangkan untuk tantangan konfigurasi. Koneksi MQTT wajib memakai autentikasi `USER_MQTT`/`PASS_MQTT`. Ringkasan topik dan payload:

| Topik | Isi | Retain |
|---|---|---|
| `pabrik/lab/tangki1/telemetry` | JSON pengukuran: `ts_ms`, `arus_ma`, `level_pct`, `level_cm`, `quality` | Tidak |
| `pabrik/lab/tangki1/state` | JSON diagnosis NE43: `ts_ms`, `value`, `unit`, `quality` | Ya |
| `pabrik/lab/tangki1/alarm` | JSON diagnosis saat berubah atau tersambung ulang | Ya |
| `pabrik/lab/tangki1/status` | Teks biasa `online` atau `offline` | Ya (LWT `offline`) |

Contoh telemetri dengan level 50%:

```json
{"ts_ms":125000,"arus_ma":12.000,"level_pct":50.00,"level_cm":50.00,"quality":"good"}
```

`ts_ms` berasal dari `millis()` sehingga kembali ke nol setelah restart. `quality` bernilai `good` untuk `NORMAL`/saturasi dan `fault` untuk `FAULT_PUTUS`, `FAULT_OVER`, atau `FAULT_ADC`. Nilai yang tidak diketahui dikirim sebagai `null`, karena `NaN` bukan JSON yang sah.

Topik `state` dan `alarm` membawa diagnosis NE43 dalam JSON, misalnya:

```json
{"ts_ms":125000,"value":"NORMAL","unit":"NE43","quality":"good"}
```

Nilai diagnosis adalah `NORMAL`, `SATURASI_BAWAH`, `SATURASI_ATAS`, `FAULT_PUTUS`, atau `FAULT_OVER`; kegagalan ADC dilaporkan sebagai `FAULT_ADC`. `state` diperbarui setiap pembacaan dan `alarm` diperbarui saat diagnosis berubah. Khusus `status`, payload retained hanya teks `online` atau `offline`; `offline` adalah *Last Will* QoS 1 yang diterbitkan broker saat koneksi terputus tidak normal.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | ESP32-WROOM-32 |
| 2 | Modul ADS1115 | 1 | Dicatu 3,3 V, alamat 0x48 |
| 3 | Transmitter level/tekanan 2-wire | 1 | Keluaran 4–20 mA, rentang sesuai tangki |
| 4 | Catu daya 24 VDC industri/bench | 1 | Arus keluaran memadai, lebih baik terisolasi |
| 5 | Resistor shunt 150 Ω presisi | 1 | Wajib 0,1%, 0,5 W, koefisien suhu rendah |
| 6 | Resistor 1 kΩ 0,5 W | 1 | Pembatas arus menuju input A0 |
| 7 | Dioda TVS 3,3 V low-leakage | 1 | Dari A0 ke GND, periksa kurva kebocoran |
| 8 | PTC resettable 50 mA | 1 | Tegangan kerja minimal 30 V, seri pada loop |
| 9 | Kapasitor keramik 100 nF | 1 | Tapis pada input A0 |
| 10 | Resistor 4,7 kΩ | 2 | Pull-up I2C jika belum ada pada modul |
| 11 | Multimeter | 1 | Pemeriksaan tegangan dan arus loop |
| 12 | Kalibrator/sumber arus 4–20 mA | 1 | Dianjurkan untuk pengujian bertahap |
| 13 | Breadboard dan terminal | 1 set | Terminal sekrup untuk loop 24 VDC |
| 14 | Kabel jumper dan kabel instrumentasi | Secukupnya | Pasangan kabel twisted lebih baik |
| 15 | Komputer dengan Arduino IDE | 1 | Core ESP32 v3.x dan Mosquitto klien |
| 16 | Router Wi-Fi 2,4 GHz | 1 | Satu jaringan dengan broker Mosquitto |
| 17 | Komputer/Raspberry Pi broker | 1 | Mosquitto lokal dengan alamat IP tetap |

## Catatan Keselamatan

- Praktikum 24 VDC tetap dapat menyebabkan panas, percikan, atau kerusakan jika terjadi hubungan singkat. Pasang PTC 50 mA seri pada loop. Matikan catu 24 VDC dan lepas USB sebelum merangkai atau mengubah kabel.
- Pekerjaan pada 220 VAC hanya boleh dilakukan oleh guru/teknisi berwenang. Siswa menggunakan catu 24 VDC yang sudah jadi dan tidak membuka bagian catu yang terhubung ke listrik utama.
- Gunakan catu bench terisolasi. Titik 0 V loop harus terhubung ke GND pengukuran pada rangkaian shunt sisi rendah ini; jangan membuat sambungan ke peralatan pabrik lain tanpa memeriksa potensial ground.
- Jangan pernah memasukkan 24 VDC langsung ke A0, GPIO21, GPIO22, 3V3, atau pin ESP32 lain. ADS1115 pada praktikum ini wajib dicatu **3,3 V**, bukan 5 V.
- Periksa pinout transmitter, ADS1115, dan TVS 3,3 V dari lembar data. Susunan kaki komponen tidak selalu sama antarprodusen.
- Jangan melepas kabel loop ketika bertegangan untuk membuat simulasi putus kabel. Matikan 24 VDC terlebih dahulu. Pengujian *over-range* dilakukan dengan kalibrator arus, bukan dengan menaikkan tegangan ke input ADC.
- Jika tangki menggerakkan pompa atau katup, sediakan **e-stop** dan pengaman level independen yang memutus sumber bahaya secara hardwired. Aktuator harus menuju kondisi aman atau **fail-safe** ketika data hilang. MQTT dan program ini hanya untuk pemantauan, bukan satu-satunya sistem keselamatan.
- Gunakan cairan yang aman dan wadah yang tidak mudah tumpah. Jangan menyiram cairan ke transmitter, papan, terminal, atau komputer. Hentikan praktikum jika resistor, kabel, atau komponen menjadi panas.

## 5. Skema Rangkaian

Rangkaian berikut menunjukkan arah loop dan posisi shunt sisi rendah.

```text
+24 VDC ── PTC 50 mA ── L+ transmitter 2-wire
                          L- transmitter ──●── I_LOOP
                                             │
                                          150 Ω shunt
                                             │
0 V catu 24 VDC ─────────────────────────────┴── GND ESP32 ── GND ADS1115

I_LOOP ── 1 kΩ ──●── A0 ADS1115
                  │
               100 nF
                  │
                 GND

TVS 3,3 V low-leakage dipasang dari titik A0 ke GND.
```

### Tabel Koneksi Pin ESP32 dan ADS1115

| No | Bagian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | ADS1115 VDD | 3V3 ESP32 | Catu wajib 3,3 V |
| 2 | ADS1115 GND | GND ESP32 | Ground bersama |
| 3 | ADS1115 SDA | GPIO21 ESP32 | Data I2C, sesuai `PIN_SDA` |
| 4 | ADS1115 SCL | GPIO22 ESP32 | Clock I2C, sesuai `PIN_SCL` |
| 5 | ADS1115 ADDR | GND | Alamat I2C 0x48 |
| 6 | ADS1115 A0 | Titik setelah resistor 1 kΩ dari I_LOOP | Input tegangan shunt yang telah diproteksi |
| 7 | Kapasitor 100 nF | Antara A0 dan GND | Tapis derau input |
| 8 | TVS 3,3 V low-leakage | Antara A0 dan GND | Clamp tegangan berlebih, periksa polaritas sesuai lembar data |
| 9 | Pull-up 4,7 kΩ SDA | Antara SDA dan 3V3 | Hanya jika belum tersedia pada modul |
| 10 | Pull-up 4,7 kΩ SCL | Antara SCL dan 3V3 | Hanya jika belum tersedia pada modul |

Pin A1, A2, A3, dan ALERT ADS1115 tidak digunakan. Pin tersebut dibiarkan tidak terhubung sesuai ketentuan modul. Jangan memasang pull-up I2C ke 5 V.

Aturan pin seri M: GPIO1/3 digunakan UART0; hindari GPIO0, 2, 5, 12, dan 15 untuk input/beban saat boot. GPIO5, 14, dan 15 dapat mengeluarkan sinyal/PWM saat boot sehingga tidak digunakan untuk STEP/EN motor atau relay. GPIO6–11 terpakai flash dan GPIO34–39 hanya input. ADC1 ESP32-WROOM-32 hanya tersedia pada GPIO32–36 dan 39; ADC2 tidak dipakai bersama Wi-Fi. Praktikum ini hanya memakai GPIO21/22 untuk I2C dan ADC eksternal ADS1115.

### Tabel Koneksi Loop 24 VDC

| No | Dari | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | +24 VDC | Masuk PTC 50 mA | Proteksi hubung singkat loop |
| 2 | Keluar PTC 50 mA | Terminal catu/L+ transmitter | Sesuai lembar data transmitter |
| 3 | Terminal sinyal/L− transmitter | Ujung atas shunt, disebut I_LOOP | Arus keluar transmitter |
| 4 | Ujung bawah shunt 150 Ω 0,1% | 0 V catu 24 VDC | Jalan kembali arus loop |
| 5 | 0 V catu 24 VDC | GND ESP32 dan GND ADS1115 | Referensi bersama pengukuran sisi rendah |
| 6 | I_LOOP | Satu ujung resistor 1 kΩ | Ujung lain menuju A0 dan jaringan proteksi |

Periksa kontinuitas dan polaritas ketika semua daya mati. Setelah rangkaian diperiksa guru, ukur tegangan pada shunt tanpa melepas kabel. Pada kondisi normal hasilnya harus sekitar 0,6–3,0 V. Jika hasilnya mendekati 24 V, matikan daya segera karena posisi shunt atau sambungan loop kemungkinan salah.

## 6. Langkah Kerja

### A. Menyiapkan Arduino IDE dan Pustaka

1. Buka Arduino IDE dan pasang paket **esp32 by Espressif Systems** versi 3.x melalui Boards Manager.
2. Pilih **Tools → Board → esp32 → ESP32 Dev Module** untuk ESP32 DevKit V1.
3. Hubungkan board dengan kabel USB data dan pilih port yang sesuai.
4. Buka Library Manager, lalu pasang **Adafruit ADS1X15 v2.5.0** karya Adafruit. Izinkan pemasangan pustaka pendukung jika diminta.
5. Pasang **PubSubClient v2.8.0** karya Nick O'Leary.
6. Pustaka `WiFi` dan `Wire` sudah tersedia dalam core ESP32.
7. Atur Serial Monitor ke **115200 baud**.

### B. Menyiapkan Mosquitto Lokal

1. Pasang dan jalankan Mosquitto pada komputer atau Raspberry Pi yang berada di jaringan lokal yang sama.
2. Catat alamat IP broker, misalnya `192.168.1.10`. Jangan menyalin alamat contoh jika alamat broker berbeda.
3. Pastikan port MQTT 1883 dapat diakses dari jaringan praktikum sesuai kebijakan guru.
4. Buat akun MQTT dengan perintah `mosquitto_passwd`. Misalnya:

   ```bash
   mosquitto_passwd -c passwd-lab siswa_lab
   ```

   Hapus opsi `-c` jika file `passwd-lab` sudah ada dan ingin menambah akun lain. Samakan kata sandinya dengan `PASS_MQTT` di kode.

5. Buat atau sunting file konfigurasi Mosquitto (misalnya `mosquitto.conf`):

   ```text
   listener 1883 0.0.0.0
   allow_anonymous false
   password_file /path/absolut/ke/passwd-lab
   ```

   Sesuaikan path `password_file` dengan lokasi file password, lalu jalankan Mosquitto dengan konfigurasi tersebut (misalnya `mosquitto -c mosquitto.conf`). Jangan memakai `allow_anonymous true`.

6. Isi `USER_MQTT` dan `PASS_MQTT` pada kode sesuai akun broker. Semua koneksi MQTT wajib memakai autentikasi, bukan koneksi anonim.

7. Dari komputer lain di jaringan yang sama, jalankan perintah berikut untuk mengamati seluruh data tangki:

   ```bash
   mosquitto_sub -h 192.168.1.10 -u siswa_lab -P "GANTI_PASSWORD_MQTT" -t "pabrik/lab/tangki1/#" -v
   ```

8. Jika langganan gagal, periksa IP, konfigurasi listener Mosquitto, firewall, dan autentikasi sebelum menyalahkan program ESP32.

### C. Merangkai Tanpa Daya

1. Matikan catu 24 VDC dan lepas USB ESP32.
2. Pasang ADS1115 dengan VDD ke 3V3, GND ke GND, SDA ke GPIO21, dan SCL ke GPIO22.
3. Hubungkan ADDR ke GND agar alamatnya 0x48. Periksa apakah modul telah memiliki pull-up I2C ke VDD.
4. Pasang shunt **150 Ω 0,1%** antara I_LOOP dan 0 V catu. Jangan menggantinya dengan 250 Ω.
5. Hubungkan +24 VDC melalui PTC 50 mA ke L+ transmitter, lalu hubungkan L− transmitter ke I_LOOP.
6. Hubungkan 0 V catu ke GND ESP32/ADS1115.
7. Pasang resistor 1 kΩ antara I_LOOP dan A0. Tambahkan kapasitor 100 nF serta TVS 3,3 V low-leakage dari A0 ke GND sesuai tabel dan lembar data.
8. Minta pemeriksaan guru. Pastikan tidak ada kabel 24 V yang menyentuh jalur 3V3 atau GPIO.

### D. Menyiapkan Kalibrasi Dua Titik

1. Tentukan tinggi tangki sebenarnya dan isi `TINGGI_TANGKI_CM`. Contoh program adalah 100 cm.
2. Gunakan kalibrator 4–20 mA atau kondisi level acuan yang diketahui. Metode kalibrator lebih aman dan tidak memerlukan pengisian tangki berulang kali.
3. Pada titik pertama, berikan kondisi 0% atau arus 4 mA. Catat arus hasil perhitungan ESP32 dan bandingkan dengan multimeter/kalibrator.
4. Pada titik kedua, berikan kondisi 100% atau arus 20 mA. Catat kembali arusnya.
5. Jika ada selisih yang konsisten, masukkan arus terukur sebagai `ARUS_TITIK_1_MA` dan `ARUS_TITIK_2_MA`. Misalnya, 4,05 mA pada level 0% dan 19,92 mA pada level 100%.
6. Jika transmitter memiliki penyetel zero/span, lakukan hanya sesuai prosedur alat dan di bawah bimbingan guru. Jangan mengubah trimpot secara acak.
7. Ulangi kedua titik setelah konstanta diperbarui. Kalibrasi yang baik harus berlaku juga pada titik tengah, bukan hanya pada dua titik yang dipakai untuk menyetel.

### E. Menulis dan Mengunggah Program

1. Salin seluruh kode pada bagian 7 ke sketch baru bernama `JS_M02_Sensor_4_20mA`.
2. Ganti nama Wi-Fi, kata sandi, alamat broker, `USER_MQTT`, `PASS_MQTT`, dan konstanta kalibrasi sesuai hasil praktikum.
3. Periksa bahwa `RESISTOR_SHUNT_OHM` sama dengan nilai resistor yang benar-benar terpasang.
4. Klik **Verify**, lalu **Upload**. Buka Serial Monitor pada 115200 baud.
5. Program tidak berhenti ketika Wi-Fi atau broker belum tersedia. Pengukuran tetap dijadwalkan dan percobaan sambung ulang berjalan otomatis.

### F. Menguji Pengukuran dan Diagnosis

1. Berikan arus 4 mA. Catat tegangan sekitar 0,60 V, arus sekitar 4 mA, level 0%, dan diagnosis `NORMAL`.
2. Berikan berturut-turut 8, 12, 16, dan 20 mA. Catat hasil pada tabel pengamatan.
3. Amati data pada `mosquitto_sub`. Topik `telemetry` dan `state` harus diperbarui setiap detik ketika MQTT terhubung, `alarm` berubah saat diagnosis berubah, dan `status` berisi `online`.
4. Matikan catu 24 VDC. Lepas satu sisi transmitter untuk mensimulasikan loop terbuka, lalu nyalakan kembali sesuai petunjuk guru. Arus harus turun di bawah 3,6 mA, diagnosis menjadi `FAULT_PUTUS`, dan level dikirim sebagai `null` (JSON).
5. Matikan daya sebelum mengembalikan kabel.
6. Dengan kalibrator, berikan 3,7 mA. Diagnosis harus `SATURASI_BAWAH` dan level dibatasi 0%. Berikan 20,7 mA untuk memeriksa `SATURASI_ATAS` dengan level dibatasi 100%.
7. Naikkan arus menjadi 21,1 mA. Diagnosis harus `FAULT_OVER` dan level dikirim sebagai `null` (JSON). Jangan menguji kondisi ini dengan memasukkan 24 V ke A0.
8. Matikan broker Mosquitto sementara. Perhatikan bahwa ESP32 tetap mengukur. Jalankan kembali broker dan pastikan MQTT tersambung tanpa menekan tombol reset.
9. Matikan sementara router atau pindahkan ESP32 dari jangkauan hanya sesuai izin guru. Setelah Wi-Fi kembali, board harus tersambung dan melanjutkan pengiriman.

Catatan pengujian 20 mA: pada 20 mA tegangan shunt sekitar 3,00 V. Ukur tegangan pada shunt dan pada titik A0 untuk memeriksa apakah arus bocor TVS 3,3 V menimbulkan *voltage drop* berarti melalui resistor seri 1 kΩ. Jika selisihnya menggeser pembacaan, gunakan TVS ber-kebocoran sangat rendah atau koreksi kalibrasi; jangan melepas proteksi.

## 7. Kode Program Lengkap

```cpp
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <PubSubClient.h>
#include <math.h>
#include <string.h>

const char* NAMA_WIFI = "NAMA_WIFI";
const char* PASSWORD_WIFI = "PASSWORD_WIFI";
const char* USER_MQTT = "siswa_lab";
const char* PASS_MQTT = "GANTI_PASSWORD_MQTT";
const char* MQTT_BROKER = "192.168.1.10";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_CLIENT_ID = "esp32-lab-tangki1";

const uint8_t PIN_SDA = 21;
const uint8_t PIN_SCL = 22;
const uint8_t ALAMAT_ADS1115 = 0x48;
const float RESISTOR_SHUNT_OHM = 150.0;

const float ARUS_TITIK_1_MA = 4.00;
const float LEVEL_TITIK_1_PERSEN = 0.0;
const float ARUS_TITIK_2_MA = 20.00;
const float LEVEL_TITIK_2_PERSEN = 100.0;
const float TINGGI_TANGKI_CM = 100.0;

const float BATAS_PUTUS_MA = 3.6;
const float BATAS_UKUR_BAWAH_MA = 3.8;
const float BATAS_UKUR_ATAS_MA = 20.5;
const float BATAS_OVER_RANGE_MA = 21.0;

const char* TOPIK_TELEMETRY = "pabrik/lab/tangki1/telemetry";
const char* TOPIK_STATE = "pabrik/lab/tangki1/state";
const char* TOPIK_ALARM = "pabrik/lab/tangki1/alarm";
const char* TOPIK_STATUS = "pabrik/lab/tangki1/status";

const unsigned long INTERVAL_BACA_MS = 1000;
const unsigned long INTERVAL_WIFI_MS = 5000;
const unsigned long INTERVAL_MQTT_MS = 5000;

Adafruit_ADS1115 ads;
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long waktuBacaSebelumnya = 0;
unsigned long waktuWifiSebelumnya = 0;
unsigned long waktuMqttSebelumnya = 0;
bool adsTersedia = false;
const char* diagnosisSebelumnya = "";

void formatAngkaJson(char* tujuan, size_t ukuran, float nilai,
                     uint8_t desimal) {
  if (!isfinite(nilai)) {
    snprintf(tujuan, ukuran, "null");
  } else {
    dtostrf(nilai, 1, desimal, tujuan);
  }
}

void kirimTelemetry(unsigned long tsMs, float arusMa, float levelPersen,
                    float levelCm, const char* quality) {
  if (!mqtt.connected()) {
    return;
  }

  char arusTeks[16];
  char levelPersenTeks[16];
  char levelCmTeks[16];
  formatAngkaJson(arusTeks, sizeof(arusTeks), arusMa, 3);
  formatAngkaJson(levelPersenTeks, sizeof(levelPersenTeks), levelPersen, 2);
  formatAngkaJson(levelCmTeks, sizeof(levelCmTeks), levelCm, 2);

  char payload[192];
  int panjang = snprintf(
    payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"arus_ma\":%s,\"level_pct\":%s,"
    "\"level_cm\":%s,\"quality\":\"%s\"}",
    tsMs, arusTeks, levelPersenTeks, levelCmTeks, quality
  );

  if (panjang > 0 && panjang < (int)sizeof(payload)) {
    mqtt.publish(TOPIK_TELEMETRY, payload);
  }
}

void kirimDiagnosis(const char* topik, unsigned long tsMs,
                    const char* diagnosis, const char* quality) {
  if (!mqtt.connected()) {
    return;
  }

  char payload[128];
  int panjang = snprintf(
    payload, sizeof(payload),
    "{\"ts_ms\":%lu,\"value\":\"%s\",\"unit\":\"NE43\","
    "\"quality\":\"%s\"}",
    tsMs, diagnosis, quality
  );

  if (panjang > 0 && panjang < (int)sizeof(payload)) {
    mqtt.publish(topik, payload, true);
  }
}

void bacaDanKirim() {
  unsigned long tsMs = millis();

  if (adsTersedia) {
    Wire.beginTransmission(ALAMAT_ADS1115);
    if (Wire.endTransmission() != 0) {
      adsTersedia = false;
      Serial.println("ADS1115 tidak menjawab I2C; diagnosis FAULT_ADC.");
    }
  }

  if (!adsTersedia) {
    adsTersedia = ads.begin(ALAMAT_ADS1115, &Wire);
  }

  float teganganV = NAN;
  float arusMa = NAN;
  float levelPersen = NAN;
  float levelCm = NAN;
  const char* diagnosis = "FAULT_ADC";
  bool fault = true;

  if (adsTersedia) {
    int16_t raw = ads.readADC_SingleEnded(0);
    teganganV = ads.computeVolts(raw);
    arusMa = teganganV / RESISTOR_SHUNT_OHM * 1000.0;

    if (arusMa < BATAS_PUTUS_MA) {
      diagnosis = "FAULT_PUTUS";
    } else if (arusMa > BATAS_OVER_RANGE_MA) {
      diagnosis = "FAULT_OVER";
    } else {
      fault = false;
      if (arusMa < BATAS_UKUR_BAWAH_MA) {
        diagnosis = "SATURASI_BAWAH";
      } else if (arusMa > BATAS_UKUR_ATAS_MA) {
        diagnosis = "SATURASI_ATAS";
      } else {
        diagnosis = "NORMAL";
      }

      levelPersen = LEVEL_TITIK_1_PERSEN
                    + (arusMa - ARUS_TITIK_1_MA)
                    * (LEVEL_TITIK_2_PERSEN - LEVEL_TITIK_1_PERSEN)
                    / (ARUS_TITIK_2_MA - ARUS_TITIK_1_MA);

      if (levelPersen < 0.0) {
        levelPersen = 0.0;
      } else if (levelPersen > 100.0) {
        levelPersen = 100.0;
      }
      levelCm = levelPersen / 100.0 * TINGGI_TANGKI_CM;
    }
  }

  const char* quality = fault ? "fault" : "good";

  Serial.print("Tegangan: ");
  Serial.print(teganganV, 4);
  Serial.print(" V | Arus: ");
  Serial.print(arusMa, 3);
  Serial.print(" mA | Level: ");
  Serial.print(levelPersen, 2);
  Serial.print(" % | ");
  Serial.print(levelCm, 2);
  Serial.print(" cm | Diagnosis: ");
  Serial.println(diagnosis);

  kirimTelemetry(tsMs, arusMa, levelPersen, levelCm, quality);
  kirimDiagnosis(TOPIK_STATE, tsMs, diagnosis, quality);
  if (strcmp(diagnosis, diagnosisSebelumnya) != 0) {
    kirimDiagnosis(TOPIK_ALARM, tsMs, diagnosis, quality);
    diagnosisSebelumnya = diagnosis;
  }
}

void kelolaWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  unsigned long sekarang = millis();
  if (sekarang - waktuWifiSebelumnya < INTERVAL_WIFI_MS) {
    return;
  }
  waktuWifiSebelumnya = sekarang;

  Serial.println("Wi-Fi terputus, mencoba menghubungkan kembali...");
  WiFi.disconnect();
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);
}

void kelolaMqtt() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (mqtt.connected()) {
    mqtt.loop();
    return;
  }

  unsigned long sekarang = millis();
  if (sekarang - waktuMqttSebelumnya < INTERVAL_MQTT_MS) {
    return;
  }
  waktuMqttSebelumnya = sekarang;

  Serial.print("Menghubungkan ke MQTT... ");
  bool berhasil = mqtt.connect(
    MQTT_CLIENT_ID, USER_MQTT, PASS_MQTT,
    TOPIK_STATUS, 1, true, "offline"
  );

  if (berhasil) {
    Serial.println("berhasil.");
    mqtt.publish(TOPIK_STATUS, "online", true);
    diagnosisSebelumnya = "";
  } else {
    Serial.print("gagal, rc=");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("JS-M02 Sensor 4-20 mA");

  Wire.begin(PIN_SDA, PIN_SCL);
  adsTersedia = ads.begin(ALAMAT_ADS1115, &Wire);
  ads.setGain(GAIN_ONE);
  ads.setDataRate(RATE_ADS1115_128SPS);

  if (!adsTersedia) {
    Serial.println("ADS1115 belum ditemukan; program akan mencoba lagi.");
  }

  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);

  mqtt.setSocketTimeout(2);
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setKeepAlive(30);
}

void loop() {
  kelolaWiFi();
  kelolaMqtt();

  unsigned long sekarang = millis();
  if (sekarang - waktuBacaSebelumnya >= INTERVAL_BACA_MS) {
    waktuBacaSebelumnya = sekarang;
    bacaDanKirim();
  }
}
```

### Cara Kerja Program

1. `Wire.begin(PIN_SDA, PIN_SCL)` memakai GPIO21/22; alamat 0x48 sesuai ADDR ke GND.
2. `GAIN_ONE` membaca tegangan sampai sekitar 3,15 V untuk diagnosis 21 mA, sedangkan `computeVolts()` mengonversi hitungan ADC.
3. Sebelum membaca ADC, program memeriksa ACK I2C dengan `Wire.beginTransmission(ALAMAT_ADS1115)` dan `Wire.endTransmission()`. Jika gagal, `adsTersedia` dijadikan `false`, diagnosis menjadi `FAULT_ADC` (bukan `FAULT_PUTUS`), dan `ads.begin()` dicoba ulang setiap siklus pembacaan (1 detik). Tegangan dibagi 150 Ω menjadi arus. Program membedakan fault `<3,6 mA` (`FAULT_PUTUS`), saturasi bawah `3,6–<3,8 mA` (`SATURASI_BAWAH`), rentang normal `3,8–20,5 mA` (`NORMAL`), saturasi atas `>20,5–21,0 mA` (`SATURASI_ATAS`), dan fault `>21,0 mA` (`FAULT_OVER`).
4. Kalibrasi dua titik menghasilkan level 0–100% dan cm pada `NORMAL` maupun saturasi. Pada `FAULT_PUTUS`, `FAULT_OVER`, dan `FAULT_ADC`, nilai arus/level yang tidak diketahui dikirim sebagai `null` (JSON), bukan `NaN`.
5. Wi-Fi dan MQTT diperiksa setiap loop, tetapi percobaan ulang dijadwalkan tiap 5 detik tanpa menunggu koneksi. `mqtt.loop()` berjalan saat terhubung. `mqtt.setSocketTimeout(2)` membatasi waktu tunggu soket MQTT 2 detik agar loop tidak tertahan saat broker tidak menjawab.
6. *Last Will* `offline` (QoS 1, retained) dipasang saat connect dan `online` diterbitkan retained setelah berhasil. Koneksi memakai autentikasi `USER_MQTT`/`PASS_MQTT`. Setiap board wajib memakai `MQTT_CLIENT_ID` unik agar tidak saling memutus koneksi.
7. Selisih `millis()` menjadwalkan pembacaan dan aman saat penghitung berputar. ADC hanya menunggu konversi singkat pada 128 sampel/detik; `loop()` tidak memakai `delay()` panjang.
8. Saat MQTT terputus, pengukuran dan Serial Monitor tetap berjalan. Data tidak diantrekan; pengiriman berlanjut setelah koneksi pulih.

## 8. Tabel Pengamatan

Isi tabel berdasarkan hasil pengukuran. Gunakan multimeter atau kalibrator sebagai pembanding, bukan hanya angka dari Serial Monitor.

| No | Arus acuan (mA) | Tegangan shunt multimeter (V) | Arus ESP32 (mA) | Level (%) | Level (cm) | Diagnosis MQTT (state/alarm) |
|---:|---:|---:|---:|---:|---:|---|
| 1 | 4,00 |  |  |  |  |  |
| 2 | 8,00 |  |  |  |  |  |
| 3 | 12,00 |  |  |  |  |  |
| 4 | 16,00 |  |  |  |  |  |
| 5 | 20,00 |  |  |  |  |  |
| 6 | 3,50 atau loop terbuka |  |  |  |  |  |
| 7 | 3,70 dari kalibrator |  |  |  |  |  |
| 8 | 20,70 dari kalibrator |  |  |  |  |  |
| 9 | 21,10 dari kalibrator |  |  |  |  |  |

Hasil kalibrasi:

| Keterangan | Hasil |
|---|---|
| Arus terukur pada titik 1 | ........................ mA |
| Level acuan pada titik 1 | ........................ % |
| Arus terukur pada titik 2 | ........................ mA |
| Level acuan pada titik 2 | ........................ % |
| Selisih terbesar terhadap acuan | ........................ mA |
| Alamat IP broker Mosquitto | ........................ |
| Waktu pemulihan Wi-Fi/MQTT | ........................ detik |

Hitung arus teoritis untuk setiap titik dan bandingkan dengan pengukuran. Catat kemungkinan sumber selisih, misalnya toleransi shunt, akurasi kalibrator, offset ADC, atau koneksi kabel. Kolom diagnosis diisi sesuai isi topik `state`/`alarm`: `NORMAL`, `SATURASI_BAWAH`, `SATURASI_ATAS`, `FAULT_PUTUS`, atau `FAULT_OVER`.

## 9. Pertanyaan

1. Mengapa 4 mA disebut *live zero* dan bagaimana keadaan ini berbeda dari kabel putus?
2. Hitung tegangan shunt 150 Ω pada arus 7,5 mA dan daya resistor pada arus 20 mA.
3. Mengapa ADS1115 tidak boleh dicatu 5 V pada rangkaian yang langsung terhubung ke ESP32 ini?
4. Mengapa pengaturan ±4,096 V tidak berarti input ADS1115 boleh menerima 4,096 V ketika VDD hanya 3,3 V?
5. Sebuah tangki 100 cm menghasilkan arus 13,6 mA setelah kalibrasi ideal 4–20 mA. Berapa persen dan cm levelnya?
6. Mengapa arus 3,7 mA dan 20,7 mA berstatus saturasi, sedangkan arus di bawah 3,6 mA dan di atas 21,0 mA berstatus fault?
7. Apa fungsi kalibrasi dua titik dan mengapa titik tengah tetap perlu diperiksa?
8. Jelaskan fungsi *Last Will* MQTT dan mengapa topik status menggunakan pesan retained.
9. Bagaimana program dapat tetap membaca sensor ketika Wi-Fi atau broker mati?
10. Mengapa alarm keselamatan pompa tidak boleh hanya bergantung pada data MQTT?

## Tantangan Level Raja

1. **Tapis responsif.** Tambahkan rata-rata bergerak atau median untuk level, tetapi gunakan arus mentah untuk diagnosis. Bandingkan kestabilan dan waktu respons.
2. **Kalibrasi Node-RED.** Kirim konstanta dua titik melalui topik konfigurasi, validasi titik 2 lebih besar dari titik 1, lalu simpan ke NVS/Preferences dan sediakan nilai awal.
3. **Dashboard kualitas data.** Tampilkan `NORMAL` sebagai normal, kedua status saturasi sebagai peringatan, serta `FAULT_PUTUS`, `FAULT_OVER`, `FAULT_ADC`, dan `offline` sebagai alarm berwaktu.
4. **Transmitter tekanan.** Hitung tinggi dengan `p = ρgh` sesuai nameplate, uji pengaruh massa jenis, dan jelaskan kompensasi yang diperlukan pada tangki bertekanan.
5. **Audit proteksi.** Rancang isolasi loop/ADC dan catunya. Jelaskan titik isolasi, batas tegangan, serta perbedaannya dari proteksi breadboard.

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan, hasil kalibrasi, diagnosis gangguan, dan pengujian MQTT.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| ADS1115 tidak ditemukan | SDA/SCL tertukar, ADDR bukan 0x48, atau catu modul salah | Matikan daya, periksa GPIO21/22, ADDR ke GND, VDD 3V3, dan pull-up I2C |
| Tegangan A0 mendekati 24 V | Shunt salah posisi atau 24 V masuk langsung ke jalur input | Matikan seluruh daya segera dan periksa loop serta jaringan proteksi sebelum mencoba lagi |
| Arus ESP32 berbeda jauh dari multimeter | Nilai shunt pada kode tidak sesuai atau ground belum bersama | Cocokkan `RESISTOR_SHUNT_OHM`, resistor terpasang, dan sambungan 0 V ke GND |
| Bacaan selalu `FAULT_PUTUS` | Loop terbuka, catu 24 V mati, polaritas transmitter salah, atau shunt tidak terhubung | Periksa arus dengan multimeter secara seri sesuai prosedur, polaritas, catu, dan kontinuitas saat daya mati |
| Bacaan selalu `FAULT_OVER` | Kalibrator melebihi 21,0 mA atau rangkaian salah | Turunkan arus ke 4–20 mA dan periksa agar tegangan 24 V tidak mencapai A0 |
| Level negatif atau macet 100% | Belum kalibrasi atau arus berada di daerah saturasi | Periksa arus serta diagnosis, lakukan kalibrasi dua titik, dan pahami bahwa program membatasi level 0–100% |
| Level `null` | Terjadi `FAULT_PUTUS`, `FAULT_OVER`, atau `FAULT_ADC` | Baca diagnosis pada topik `state` dan data `telemetry` untuk menentukan sumber fault |
| Nilai meloncat-loncat | Ground longgar, kabel dekat motor/inverter, atau derau loop | Rapikan terminal, gunakan twisted pair, jauhkan sumber derau, lalu periksa tapis RC |
| Wi-Fi tidak tersambung | SSID/sandi salah atau jaringan 5 GHz | Gunakan Wi-Fi 2,4 GHz, periksa kredensial, dan amati pesan percobaan ulang |
| MQTT gagal dengan Wi-Fi tersambung | IP broker, listener, firewall, atau akun salah | Uji `mosquitto_sub` dengan akun yang sama, periksa port 1883, `USER_MQTT`/`PASS_MQTT`, dan `mqtt.state()` pada Serial Monitor |
| Dua ESP32 sering terputus bergantian | Client ID sama | Beri `MQTT_CLIENT_ID` unik untuk setiap board |
| Subscriber menerima `offline` | Koneksi klien putus atau broker memutus client ID duplikat | Periksa catu Wi-Fi, log broker, dan keunikan client ID |
| Resistor shunt panas | Arus jauh melebihi 20 mA karena hubungan singkat atau salah pasang | Matikan catu, jangan sentuh komponen panas, dan periksa loop sebelum mengganti resistor |
| Unggah program gagal | Port/board salah atau kabel USB hanya untuk daya | Pilih ESP32 Dev Module dan port yang benar, lalu gunakan kabel USB data |

## 12. Sumber

1. Texas Instruments, **ADS111x Ultra-Small, Low-Power, I2C-Compatible, 860-SPS, 16-Bit ADCs**: https://www.ti.com/lit/ds/symlink/ads1115.pdf
2. Adafruit, **Adafruit ADS1X15 Arduino Library**: https://github.com/adafruit/Adafruit_ADS1X15
3. Nick O'Leary, **PubSubClient API Documentation**: https://pubsubclient.knolleary.net/api
4. Eclipse Mosquitto, **Mosquitto Documentation**: https://mosquitto.org/documentation/
5. NAMUR, **NE43 — Signal Level for Failure Information**: https://www.namur.net/en/recommendations-and-worksheets.html
