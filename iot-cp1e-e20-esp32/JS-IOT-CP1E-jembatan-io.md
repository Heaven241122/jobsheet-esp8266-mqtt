# JS-IOT-CP1E — Jembatan I/O ESP32 untuk PLC Omron CP1E-E20SDR-A

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas | ........................................................ |
| Waktu | ........................................................ |
| Nama/NIS | ........................................................ |
| Kelompok | ........................................................ |
| Kode PLC dan Unit Version | ........................................................ |

Prasyarat: siswa telah mengenal alamat I/O PLC, diagram ladder, tombol NO/NC, serta pemrograman PLC melalui CX-Programmer.

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Menjelaskan mengapa CP1E-E20SDR-A tidak dapat dihubungkan ke ESP32 melalui protokol data serial atau Ethernet.
2. Merangkai jembatan I/O dua arah antara ESP32 dan PLC dengan isolasi optocoupler PC817.
3. Memeriksa polaritas COM input pada panel dan memilih susunan transistor optocoupler yang sesuai.
4. Menjelaskan logika aktif LOW dan menentukan resistor untuk arus LED serta beban minimum kontak relay.
5. Memasukkan ladder dengan alamat FINAL `0.04`, `0.05`, `0.06`, `0.07`, `100.00`, `100.03`, dan `100.04`.
6. Mengunggah firmware ESP32 dan menghubungkannya ke Mosquitto serta dashboard Node-RED melalui MQTT.
7. Menguji fungsi perintah, umpan balik status, saklar lokal, dan keutamaan tombol STOP lokal.
8. Mengatur *input constant*, melakukan *power cycle*, lalu membandingkan latensi pada setelan 8 ms, 1 ms, dan 0 ms.
9. Mengukur serta mencatat latensi lokal kanal A dan latensi *end-to-end* Node-RED tanpa menganggap latensi dapat menjadi nol.

## 3. Dasar Teori Singkat

### 3.1 Mengapa E20 tidak memakai protokol data?

PLC yang digunakan adalah **Omron CP1E-E20SDR-A**. Tipe E ini mempunyai port USB peripheral untuk pemrograman, tetapi tidak mempunyai RS-232C, slot *option board*, maupun Ethernet. Karena itu, ESP32 tidak dapat membaca atau menulis memori PLC melalui protokol data serial/Ethernet pada unit ini.

Solusi pada praktikum adalah **jembatan I/O**: informasi digital dipertukarkan melalui terminal masukan dan keluaran PLC yang memang tersedia. ESP32 memberi dua perintah melalui input PLC, sedangkan PLC mengembalikan dua status melalui output relay. Jalur ini hanya membawa keadaan bit, bukan akses bebas ke memori PLC.

| Kanal | Arah | Jalur | Fungsi |
|---|---|---|---|
| A | ESP32 → PLC | GPIO26 → optocoupler → `0.04` | Perintah uji loopback |
| A | PLC → ESP32 | `100.03` → optocoupler → GPIO32 | Umpan balik loopback |
| B | ESP32 → PLC | GPIO27 → optocoupler → `0.05` | Perintah lampu dari IoT |
| B | PLC → ESP32 | `100.04` → optocoupler → GPIO33 | Umpan balik status lampu `100.00` |

### 3.2 Optocoupler dan isolasi galvanis

**Optocoupler** memindahkan sinyal melalui cahaya dari LED internal ke transistor internal. Tidak ada sambungan penghantar listrik antara sisi LED dan sisi transistor. Pada praktikum ini digunakan empat PC817 rank B atau C: dua untuk arah ESP32 → PLC dan dua untuk arah PLC → ESP32.

Isolasi diperlukan pada kedua arah. **GND ESP32 harus tetap terpisah dari 0 V PSU 24 VDC dan dari rangkaian AC PLC.** LED optocoupler pada sisi ESP32 memakai GND ESP32, sedangkan LED optocoupler yang digerakkan relay PLC memakai 0 V PSU 24 VDC.

Pada arah ESP32 → PLC, resistor 150 Ω membatasi arus LED menjadi kira-kira:

```text
I = (3,3 V − 1,2 V) / 150 Ω ≈ 14 mA
```

Input `0.04` dan `0.05` mempunyai impedansi 3,3 kΩ dan arus input tipikal 7,5 mA. PC817 rank B atau C dipakai agar kemampuan transistor meneruskan arus input tersebut mempunyai margin yang cukup.

### 3.3 Aktif LOW pada umpan balik PLC

Kolektor transistor optocoupler dihubungkan ke GPIO32 atau GPIO33 dan diberi *pull-up* 10 kΩ ke 3,3 V. Emitor dihubungkan ke GND ESP32.

- Output relay PLC OFF → LED optocoupler mati → transistor tidak menghantar → GPIO terbaca HIGH → status logis `0`.
- Output relay PLC ON → LED optocoupler menyala → transistor menarik GPIO ke GND ESP32 → GPIO terbaca LOW → status logis `1`.

Jadi, pembacaan pin bersifat **aktif LOW**: `LOW = output PLC ON`. Firmware mengubah pembacaan ini kembali menjadi payload MQTT `1` atau `0` agar mudah ditampilkan.

### 3.4 Beban minimum relay dan resistor 2,2 kΩ

Kontak relay CP1E mempunyai kapasitas switching minimum **10 mA pada 5 VDC**. Kontak yang hanya diberi arus sangat kecil dapat mengalami masalah keandalan kontak. Oleh sebab itu, arah PLC → ESP32 tidak menghubungkan kontak relay langsung ke rangkaian berarus kecil, melainkan ke LED PC817 melalui resistor **2,2 kΩ 0,5 W**.

```text
I ≈ (24 V − 1,2 V) / 2.200 Ω = 10,4 mA
P resistor ≈ 0,24 W
```

Arus tersebut memenuhi beban minimum yang dirancang, sedangkan resistor 0,5 W memberi margin terhadap disipasi sekitar 0,24 W. Gunakan resistor dengan rating 0,5 W, bukan 0,25 W.

### 3.5 Latensi dan sumbernya

**Latensi** adalah waktu tunda antara suatu perintah atau perubahan sampai akibatnya teramati. Latensi 0 ms secara fisik tidak mungkin. Tujuan praktikum adalah mengukur dan mengurangi latensi pada perangkat asli, bukan mengasumsikan suatu angka.

Pada uji lokal kanal A, waktu diukur dari perubahan GPIO26 sampai tepi pertama pada GPIO32. Rantai waktunya adalah:

```text
GPIO26 → optocoupler → filter input PLC → scan ladder
       → relay 100.03 → optocoupler → GPIO32
```

Sumber latensi yang perlu diperhatikan:

1. **Filter input (*input time constant*)**: nilai awalnya 8 ms dan dapat dipilih 0, 1, 2, 4, 8, 16, atau 32 ms. Filter menahan perubahan input untuk mengurangi pengaruh derau dan pantulan kontak.
2. **Waktu scan PLC**: ladder dieksekusi berulang, sehingga perubahan input harus menunggu bagian siklus yang sesuai. Waktunya bergantung pada program nyata.
3. **Relay**: waktu respons ON maksimum 15 ms dan OFF maksimum 15 ms. Firmware mencatat tepi pertama dan mengabaikan pantulan berikutnya.
4. **WiFi sleep**: mode hemat daya modem dapat menambah tunda komunikasi. Firmware memakai `WiFi.setSleep(false)`.
5. **Algoritma Nagle dan Delayed ACK**: pada kondisi tertentu interaksinya dapat menahan paket TCP sekitar 40 ms. Firmware memakai `espClient.setNoDelay(true)` untuk mematikan Nagle pada koneksi MQTT.
6. **Jalur end-to-end**: Node-RED → broker → WiFi → ESP32 → PLC → relay → ESP32 → broker → Node-RED. Jalur ini lebih panjang daripada uji lokal sehingga hasil keduanya tidak boleh dicampur.

Hasil uji lokal ditampilkan sebagai minimum, median, p95, maksimum, dan jumlah *timeout*. **Median** adalah nilai tengah setelah data diurutkan. **p95** adalah nilai pada posisi sekitar 95% data; nilai ini membantu melihat lonjakan yang tidak terlihat dari rata-rata saja.

> **⚠️ Hati-hati — Keselamatan dan batas sistem**
>
> - Semua pemasangan dan perubahan kabel dilakukan dengan **catu AC 220 V PLC dalam keadaan mati**. Hanya guru/teknisi yang boleh menyambung terminal L1/L2.
> - **COM3 khusus jembatan 24 VDC** untuk `100.03` dan `100.04`. Jangan mencampur COM3 dengan beban lain, terutama beban 220 VAC.
> - **GND ESP32 tidak boleh disambung ke 0 V PSU 24 VDC** maupun ke rangkaian AC PLC.
> - **IoT tidak boleh mengalahkan STOP lokal.** Interlock dan pemutusan keselamatan tetap dilaksanakan oleh rangkaian dan ladder lokal PLC.
> - *Input constant* pada `0CH: CIO 0` berlaku untuk **seluruh input `0.00`–`0.11` sekaligus**, termasuk saklar dan STOP lokal. Menurunkannya ke 0–1 ms membuat semua input tersebut lebih peka terhadap derau dan pantulan kontak.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | PLC Omron CP1E-E20SDR-A | 1 | 12 input DC dan 8 output relay |
| 2 | ESP32 klasik DevKit V1 (ESP32 Dev Module) | 1 | **WAJIB ESP32 klasik, bukan C3/S2/S3**, karena ISR firmware membaca register `GPIO_IN1_REG` |
| 3 | PC817 rank B atau C | 4 | Isolasi dua kanal untuk masing-masing arah; rank C diutamakan |
| 4 | Resistor 150 Ω 0,25 W | 2 | Pembatas LED PC817 arah ESP32 → PLC |
| 5 | Resistor 2,2 kΩ 0,5 W | 2 | Pembatas LED PC817 arah PLC → ESP32 |
| 6 | Resistor 10 kΩ 0,25 W | 2 | *Pull-up* eksternal GPIO32 dan GPIO33 ke 3,3 V |
| 7 | PSU/adaptor 24 VDC eksternal | 1 | Wajib karena E20SDR-A tidak menyediakan *service power* 24 VDC; gunakan PSU input panel bila sudah ada |
| 8 | Saklar lokal NO | 1 | Untuk input `0.06` |
| 9 | Tombol STOP lokal NC | 1 | Untuk input `0.07`; ON saat kondisi normal |
| 10 | Lampu/beban contoh 24 VDC | 1 | Untuk output `100.00` pada COM1 |
| 11 | Komputer | 1 | Arduino IDE, core ESP32, PubSubClient, CX-Programmer, Node-RED, dan Mosquitto |
| 12 | Kabel USB data ESP32 | 1 | Pemrograman dan catu ESP32 |
| 13 | Kabel USB peripheral PLC | 1 | Pemrograman melalui CX-Programmer |
| 14 | Router WiFi 2,4 GHz | 1 | Jaringan lokal ESP32 dan komputer |
| 15 | Breadboard/papan rangkaian dan terminal | Secukupnya | Tempat merangkai optocoupler |
| 16 | Kabel penghubung | Secukupnya | Pisahkan dengan jelas jalur ESP32 dan jalur 24 VDC |
| 17 | Multimeter digital | 1 | Pemeriksaan kontinuitas, polaritas, dan tegangan 24 VDC oleh siswa di bawah pengawasan guru |

Pustaka yang digunakan firmware adalah **WiFi** dari core ESP32 dan **PubSubClient oleh Nick O'Leary**. Dashboard memerlukan paket **node-red-dashboard**.

## 5. Skema Rangkaian

![Skema rangkaian](gambar/rangkaian-jembatan.svg)

### 5.1 Koneksi tetap pada sisi ESP32 dan arah PLC → ESP32

| No | Bagian rangkaian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | GPIO26 | Resistor 150 Ω → anoda LED PC817 kanal A perintah | Katoda LED ke GND ESP32 |
| 2 | GPIO27 | Resistor 150 Ω → anoda LED PC817 kanal B perintah | Katoda LED ke GND ESP32 |
| 3 | +24 VDC | COM3 output relay | Grup khusus `100.03` dan `100.04` |
| 4 | Output `100.03` | Resistor 2,2 kΩ 0,5 W → anoda LED PC817 kanal A status | Katoda LED ke 0 V PSU 24 VDC |
| 5 | Output `100.04` | Resistor 2,2 kΩ 0,5 W → anoda LED PC817 kanal B status | Katoda LED ke 0 V PSU 24 VDC |
| 6 | Kolektor PC817 kanal A status | GPIO32 dan resistor 10 kΩ ke 3,3 V | Emitor ke GND ESP32; aktif LOW |
| 7 | Kolektor PC817 kanal B status | GPIO33 dan resistor 10 kΩ ke 3,3 V | Emitor ke GND ESP32; aktif LOW |
| 8 | +24 VDC | COM1 output relay | Untuk beban contoh `100.00` |
| 9 | Output `100.00` | Lampu/beban 24 VDC → 0 V PSU | Beban contoh berada di COM1, terpisah dari COM3 |

Pastikan arah anoda/katoda LED serta kolektor/emitor transistor sesuai tanda komponen. Jangan menukar jalur GND ESP32 dengan 0 V PSU.

### 5.2 Dua varian polaritas COM input

CP1E-E20SDR-A hanya mempunyai **satu COM bersama untuk seluruh input `0.00`–`0.11`**. Rangkaian inputnya dapat digunakan dengan dua polaritas. Pilih **hanya satu varian yang sama dengan kabel panel yang sudah ada**.

**Varian 1 — COM input ke 0 V; input diberi +24 V (gaya PNP/sourcing)**

| Sinyal | Kolektor transistor PC817 | Emitor transistor PC817 |
|---|---|---|
| Kanal A perintah | +24 VDC | Input PLC `0.04` |
| Kanal B perintah | +24 VDC | Input PLC `0.05` |

Pada varian ini, saklar lokal `0.06` dan STOP NC `0.07` dihubungkan ke **+24 VDC**.

**Varian 2 — COM input ke +24 V; input ditarik ke 0 V (gaya NPN/sinking)**

| Sinyal | Kolektor transistor PC817 | Emitor transistor PC817 |
|---|---|---|
| Kanal A perintah | Input PLC `0.04` | 0 V PSU 24 VDC |
| Kanal B perintah | Input PLC `0.05` | 0 V PSU 24 VDC |

Pada varian ini, saklar lokal `0.06` dan STOP NC `0.07` dihubungkan ke **0 V PSU 24 VDC**.

### 5.3 Cara memeriksa panel sebelum merangkai

1. Matikan catu AC PLC dan PSU 24 VDC. Pastikan rangkaian benar-benar tidak bertegangan oleh guru/teknisi.
2. Lihat diagram panel dan telusuri kabel pada **terminal COM input atas**, bukan COM1–COM4 output relay.
3. Catat apakah COM input terhubung ke 0 V atau +24 V. Jangan mengandalkan warna kabel saja.
4. Periksa polaritas saklar dan STOP yang sudah terpasang. Keduanya harus mengikuti varian COM yang sama.
5. Pastikan COM3 belum dipakai beban lain. Jika sudah dipakai, jangan pindahkan beban sembarangan; minta penentuan titik dari guru/teknisi.
6. Pilih tabel Varian 1 atau Varian 2, lalu minta pemeriksaan rangkaian sebelum catu dinyalakan.

> **⚠️ Hati-hati — Jangan salah polaritas COM**
>
> Jangan mengubah COM input yang sudah berada di +24 V menjadi 0 V. Salah memilih varian dapat membuat input tidak bekerja atau menyebabkan hubung singkat PSU. Jika polaritas panel belum dapat dipastikan, hentikan pemasangan dan minta pemeriksaan guru/teknisi.

> **💡 Tips**
>
> Beri label `GND-ESP32` dan `0V-24V` pada dua kelompok kabel. Dengan semua sumber dimatikan, gunakan pemeriksaan kontinuitas untuk memastikan tidak ada jumper yang menghubungkan kedua kelompok tersebut.

## 6. Langkah Kerja

### A. Menyiapkan panel dan program awal

1. Cocokkan kode PLC dengan **CP1E-E20SDR-A** dan catat Unit Version.
2. **Selama panel awal masih menyala dan dengan pengawasan guru**, cadangkan program serta *PLC Settings* yang sudah ada melalui CX-Programmer. PLC harus tetap mendapat catu agar dapat berkomunikasi melalui USB peripheral.
3. Pada kondisi panel awal yang masih menyala dan diawasi guru, uji bahwa STOP lokal memutus output pada rangkaian sebelum fungsi IoT ditambahkan.
4. Setelah pencadangan dan uji STOP awal selesai, **matikan catu AC 220 V PLC dan PSU 24 VDC** sebelum memeriksa kabel atau merangkai jembatan. Pastikan tidak bertegangan oleh guru/teknisi.
5. Dalam keadaan tanpa catu, pastikan COM3 kosong untuk jembatan dan beban contoh hanya memakai COM1.

### B. Merangkai jembatan

1. Pasang empat PC817 rank B/C dan seluruh resistor sesuai bagian 5.
2. Rangkai terlebih dahulu dua LED perintah dari GPIO26/27 melalui resistor 150 Ω ke GND ESP32.
3. Hubungkan **+24 VDC ke COM3** dan **+24 VDC ke COM1**. Rangkai LED status dari `100.03`/`100.04` melalui resistor 2,2 kΩ 0,5 W ke 0 V PSU.
4. Pasang *pull-up* 10 kΩ dari GPIO32/33 ke 3,3 V dan emitor transistor status ke GND ESP32.
5. Periksa COM input panel, lalu rangkai transistor perintah menggunakan Varian 1 atau Varian 2.
6. Hubungkan saklar NO `0.06`, STOP NC `0.07`, dan lampu `100.00` sesuai polaritas panel.
7. Pastikan GND ESP32 tetap terpisah dari 0 V PSU dan tidak ada kabel pada COM3 selain rangkaian jembatan.
8. Minta guru memeriksa rangkaian sebelum memberi catu daya.

### C. Memasukkan program ladder

Buka CX-Programmer dan pilih **CPU Type `E20`**. Pada CX-Programmer versi baru yang menyediakan varian S, pilih **`E20S`** sesuai model **CP1E-E20SDR-A**. Masukkan mnemonik berikut; alamat pada daftar ini adalah alamat FINAL yang harus digunakan.

```text
; Rung 0 — kanal A: loopback untuk uji latensi (salin input ke output apa adanya)
LD      0.04
OUT     100.03

; Rung 1 — kanal B: contoh aplikasi; lampu 100.00 menyala oleh IoT (0.05) ATAU saklar lokal (0.06),
;          selalu kalah oleh tombol STOP lokal NC (0.07)
LD      0.05
OR      0.06
AND     0.07
OUT     100.00

; Rung 2 — umpan balik status lampu ke ESP32
LD      100.00
OUT     100.04

END
```

Arti tiap rung:

- **Rung 0:** `0.04` disalin ke `100.03` untuk loopback kanal A.
- **Rung 1:** perintah IoT `0.05` **ATAU** saklar lokal `0.06` dapat menyalakan lampu, tetapi keduanya harus melewati kondisi STOP `0.07`. Karena STOP memakai kontak NC, input `0.07` ON saat normal; menekan STOP membuatnya OFF dan memadamkan `100.00`.
- **Rung 2:** keadaan lampu `100.00` disalin ke `100.04` sebagai umpan balik kanal B.

1. Pindahkan PLC ke mode **PROGRAM** sebelum mentransfer program.
2. Transfer program ke PLC melalui USB peripheral.
3. Setelah transfer selesai, pindahkan PLC ke mode **MONITOR** atau **RUN** untuk pengujian.
4. Uji dahulu saklar `0.06` dan STOP `0.07` tanpa perintah IoT. Jangan melanjutkan jika STOP tidak memutus `100.00`.

> **⚠️ Hati-hati — Tunggu LED BKUP padam**
>
> Setelah transfer program atau *PLC Settings*, LED **BKUP** dapat menyala selama penulisan ke EEPROM. **Tunggu sampai LED BKUP padam sebelum mematikan catu untuk melakukan power cycle.** Mematikan PLC saat BKUP masih menyala dapat menyebabkan *memory error* saat PLC dinyalakan kembali.

### D. Menyiapkan dan mengunggah firmware ESP32

1. Buka Arduino IDE dan pastikan core board ESP32 telah terpasang.
2. Pasang pustaka **PubSubClient oleh Nick O'Leary** melalui Library Manager.
3. Pilih board **ESP32 Dev Module** dan port USB yang sesuai. Board wajib **ESP32 klasik DevKit V1**, bukan ESP32-C3/S2/S3.
4. Salin seluruh kode pada bagian **7. Kode Program Lengkap** ke sketch `jembatan_cp1e`.
5. Ganti `NAMA_WIFI`, `PASSWORD_WIFI`, dan `192.168.1.10` dengan SSID, sandi, serta alamat IP komputer yang menjalankan Mosquitto. Port MQTT yang digunakan adalah `1883`.
6. Klik **Verify**, lalu **Upload** setelah kompilasi berhasil.
7. Buka Serial Monitor pada **115200 baud** dan catat alamat IP ESP32 serta status koneksi MQTT.

> **💡 Tips**
>
> Komputer yang menjalankan Mosquitto/Node-RED dan ESP32 harus berada pada jaringan lokal yang dapat saling menjangkau. Gunakan alamat IP komputer yang terbaca pada jaringan tersebut, bukan menyalin alamat contoh.

### E. Menyiapkan Node-RED

1. Jalankan Mosquitto dan Node-RED pada komputer yang sama.
2. Di Node-RED, buka **Manage palette → Install** dan pasang **node-red-dashboard**.
3. Pilih **Import → Clipboard**, impor berkas `node-red/flow-cp1e.json`, lalu klik **Deploy**.
4. Flow menggunakan broker `127.0.0.1:1883` tanpa client ID.
5. Buka dashboard di `http://localhost:1880/ui`. Jika diakses dari perangkat lain, ganti `localhost` dengan alamat komputer Node-RED.
6. Pastikan indikator ESP32 menunjukkan online (`cp1e/esp32/online = 1`).

### F. Mengatur input constant dan melakukan power cycle

Pengaturan awal diukur pada **8 ms**, kemudian diulang pada **1 ms**, lalu **0 ms**. Lakukan urutan berikut setiap kali mengganti setelan:

1. Pindahkan PLC ke mode **PROGRAM** karena transfer *PLC Settings* hanya dapat dilakukan dalam mode ini.
2. Di *Project Workspace* CX-Programmer, klik ganda **Settings** untuk membuka **PLC Settings**.
3. Pilih tab **Input constant**.
4. Atur **`0CH: CIO 0`** ke `8 ms`, `1 ms`, atau `No filter (0 ms)` sesuai tahap pengujian.
5. Pilih **Transfer to PLC** dan centang **Settings**.
6. Catat setelan yang dipilih pada tabel pengamatan.
7. **Tunggu sampai LED BKUP padam**, lalu matikan dan nyalakan kembali PLC (*power cycle*) karena setelan hanya dibaca saat PLC dinyalakan.
8. Setelah PLC aktif, pindahkan ke mode **MONITOR** atau **RUN** untuk pengujian.
9. Uji kembali saklar dan STOP lokal sebelum menjalankan pengukuran.

> **⚠️ Hati-hati — BKUP dan satu setelan untuk semua input**
>
> **Jangan melakukan power cycle saat LED BKUP masih menyala.** Tunggu sampai LED padam setelah penulisan EEPROM selesai; mematikannya lebih awal dapat menyebabkan *memory error*.
>
> Perubahan `0CH: CIO 0` berlaku untuk semua input `0.00`–`0.11`, bukan hanya `0.04` dan `0.05`. Pada 0 ms atau 1 ms, tombol mekanik dan sensor lain dapat lebih mudah terpengaruh pantulan serta derau. Lakukan perubahan dengan pengawasan guru dan pastikan STOP lokal tetap berfungsi pada setiap setelan. Tanpa *power cycle*, pengukuran dapat tetap memakai setelan lama.

### G. Menguji fungsi

1. Pastikan STOP lokal dilepas dan input `0.07` berada pada keadaan normal.
2. Dari dashboard, berikan perintah A `1`, lalu `0`. Amati `0.04`, `100.03`, dan indikator status A.
3. Berikan perintah B `1`, lalu `0`. Amati lampu `100.00`, output `100.04`, dan indikator status B.
4. Aktifkan saklar lokal `0.06`. Lampu harus dapat menyala tanpa perintah IoT.
5. Saat lampu menyala melalui IoT atau saklar, tekan STOP lokal. Lampu harus mati dan tidak dapat dinyalakan oleh perintah IoT selama STOP aktif.
6. Lepaskan STOP dan kembalikan seluruh perintah ke OFF.
7. Isi tabel uji fungsi pada bagian 8.

### H. Mengukur latensi lokal kanal A

1. Gunakan setelan awal **input constant 8 ms** yang sudah ditransfer dan diaktifkan melalui *power cycle*.
2. Jangan mengirim perintah A lain selama pengujian karena kanal A dipakai oleh prosedur otomatis.
3. Tekan tombol **Uji latensi 100 sampel** pada dashboard. Tombol ini mengirim `100` ke topik `cp1e/uji/mulai`.
4. Firmware menjalankan pasangan ON/OFF, memberi jeda acak 100–300 ms, dan membatasi setiap sampel dengan *timeout* 200 ms.
5. Tunggu hasil JSON pada `cp1e/uji/hasil` dan catat statistik ON/OFF pada tabel 8 ms.
6. Ulangi prosedur pada **1 ms**, lalu **0 ms**. Untuk setiap perubahan, transfer *Settings*, lakukan *power cycle*, dan periksa kembali STOP.
7. Setelah pengujian selesai, tentukan setelan akhir bersama guru dengan mempertimbangkan hasil latensi dan kekebalan seluruh input panel terhadap derau.

### I. Mengukur latensi end-to-end Node-RED

1. Lakukan pengujian pada setelan **8 ms**, **1 ms**, lalu **0 ms**, mengikuti urutan dan *power cycle* pada bagian F.
2. Pastikan ESP32 online, tidak ada uji lokal yang sedang berjalan, dan kanal A tidak menerima perintah manual.
3. Tekan **Uji end-to-end 20 siklus** pada dashboard.
4. Node-RED mengirim `cp1e/perintah/a = 1` sambil mencatat waktu, menunggu `cp1e/status/a = 1`, lalu melakukan langkah yang sama untuk OFF. Setiap langkah mempunyai *timeout* 2 detik dan antarsiklus diberi jeda 300 ms.
5. Catat minimum, median, p95, maksimum, serta kejadian gagal/*timeout* secara terpisah untuk ON dan OFF pada tabel setelan yang sesuai.
6. Bandingkan hasil dengan uji lokal. Selisihnya mencakup jalur Node-RED, broker, WiFi, ESP32, dan MQTT yang tidak diukur oleh uji lokal saja.

> **⚠️ Hati-hati**
>
> Uji menggerakkan kontak relay berulang kali. Jalankan jumlah sampel sesuai prosedur dan hentikan bila timbul bunyi, panas, atau perilaku kontak yang tidak normal. Jangan membuat loop uji terus-menerus.

## 7. Kode Program Lengkap

Kode berikut sama dengan berkas `esp32/jembatan_cp1e/jembatan_cp1e.ino`.

```cpp
/*
  Jembatan I/O IoT untuk PLC Omron CP1E-E20SDR-A
  ------------------------------------------------
  CP1E-E20SDR-A tidak punya port serial maupun Ethernet, jadi ESP32 berkomunikasi
  dengan PLC lewat terminal I/O yang diisolasi optocoupler PC817:

    ESP32 GPIO26 (kanal A) --opto--> input PLC 0.04   (loopback uji latensi)
    ESP32 GPIO27 (kanal B) --opto--> input PLC 0.05   (perintah lampu dari IoT)
    output PLC 100.03 --opto--> ESP32 GPIO32 (kanal A, aktif LOW)
    output PLC 100.04 --opto--> ESP32 GPIO33 (kanal B, aktif LOW)

  MQTT (broker lokal, mis. Mosquitto):
    cp1e/perintah/a , cp1e/perintah/b   payload "1"/"0"  -> GPIO26/27
    cp1e/status/a   , cp1e/status/b     payload "1"/"0"  <- output PLC (saat berubah + sinkron tiap 5 s)
    cp1e/uji/mulai                      payload jumlah sampel (default 100, maks 500)
    cp1e/uji/hasil                      JSON statistik uji latensi lokal kanal A
    cp1e/esp32/online                   "1" saat tersambung, "0" (LWT) saat putus

  Board : ESP32 Dev Module (WAJIB ESP32 klasik / DevKit V1; bukan C3/S2/S3 karena ISR membaca register GPIO_IN1)
  Library: PubSubClient (Nick O'Leary)
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include "soc/soc.h"
#include "soc/gpio_reg.h"   // membaca register GPIO langsung di dalam ISR

// ======== GANTI SESUAI JARINGAN ========
const char* WIFI_SSID = "NAMA_WIFI";
const char* WIFI_PASS = "PASSWORD_WIFI";
const char* MQTT_HOST = "192.168.1.10";   // IP komputer/STB yang menjalankan Mosquitto
const uint16_t MQTT_PORT = 1883;
// =======================================

// Pin (hindari pin strapping 0, 2, 5, 12, 15)
const int PIN_OUT_A = 26;   // ke LED optocoupler -> input PLC 0.04
const int PIN_OUT_B = 27;   // ke LED optocoupler -> input PLC 0.05
const int PIN_IN_A  = 32;   // dari transistor optocoupler <- output PLC 100.03 (LOW = PLC ON)
const int PIN_IN_B  = 33;   // dari transistor optocoupler <- output PLC 100.04 (LOW = PLC ON)

const uint32_t JEDA_SINKRON_MS = 5000;   // kirim ulang semua status tiap 5 detik
const uint32_t KUNCI_PANTUL_MS = 5;      // abaikan pantulan kontak relay selama 5 ms
const uint32_t TIMEOUT_SAMPEL_MS = 200;  // batas tunggu satu sampel uji
const int MAKS_SAMPEL = 500;

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ---------- variabel yang diubah ISR ----------
volatile bool adaTepiA = false;
volatile bool adaTepiB = false;
volatile bool ujiSiaga = false;          // true = ISR sedang menunggu tepi pertama untuk uji
volatile uint32_t ujiLevelTarget = 0;    // level GPIO32 yang ditunggu (0 = LOW, 1 = HIGH)
volatile uint32_t ujiWaktuTepi = 0;      // micros() saat tepi pertama terdeteksi

// ---------- status yang sudah dikirim ----------
bool statusA = false, statusB = false;   // true = output PLC ON
bool kunciA = false, kunciB = false;
uint32_t tKunciA = 0, tKunciB = 0;
bool ujiBerjalan = false;
int ujiDiminta = 0;                      // >0 = ada permintaan uji dari MQTT
uint32_t tSinkronTerakhir = 0;
uint32_t tCobaMqtt = 0;

float sampelOn[MAKS_SAMPEL];
float sampelOff[MAKS_SAMPEL];

// GPIO32 dan GPIO33 ada di register GPIO_IN1 (bit 0 dan bit 1)
static inline uint32_t IRAM_ATTR levelPin3x(int pin) {
  return (REG_READ(GPIO_IN1_REG) >> (pin - 32)) & 1;
}

void IRAM_ATTR isrA() {
  uint32_t t = micros();
  if (ujiSiaga && levelPin3x(PIN_IN_A) == ujiLevelTarget) {
    ujiWaktuTepi = t;     // hanya tepi PERTAMA yang dicatat; pantulan berikutnya diabaikan
    ujiSiaga = false;
  }
  adaTepiA = true;
}

void IRAM_ATTR isrB() {
  adaTepiB = true;
}

// ---------- MQTT ----------
void kirimStatus(char kanal, bool nyala) {
  char topik[20];
  snprintf(topik, sizeof(topik), "cp1e/status/%c", kanal);
  mqtt.publish(topik, nyala ? "1" : "0");   // QoS 0: telemetri cepat
}

void saatPesanMasuk(char* topik, byte* isi, unsigned int panjang) {
  String t(topik);
  String p;
  for (unsigned int i = 0; i < panjang; i++) p += (char)isi[i];
  p.trim();

  if (t == "cp1e/perintah/a") {
    if (ujiBerjalan) return;                 // kanal A sedang dipakai uji latensi
    digitalWrite(PIN_OUT_A, p == "1" ? HIGH : LOW);
  } else if (t == "cp1e/perintah/b") {
    digitalWrite(PIN_OUT_B, p == "1" ? HIGH : LOW);
  } else if (t == "cp1e/uji/mulai") {
    if (ujiBerjalan) return;
    int n = p.toInt();
    if (n <= 0) n = 100;
    if (n > MAKS_SAMPEL) n = MAKS_SAMPEL;
    ujiDiminta = n;   // uji dijalankan dari loop(), bukan di dalam callback MQTT
  }
}

void sambungMqtt() {
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - tCobaMqtt < 2000) return;   // coba ulang tiap 2 detik tanpa memblok
  tCobaMqtt = millis();

  String id = "esp32-cp1e-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  // LWT: broker mengirim "0" (retain) bila ESP32 putus mendadak
  if (mqtt.connect(id.c_str(), "cp1e/esp32/online", 1, true, "0")) {
    espClient.setNoDelay(true);              // matikan algoritma Nagle (hindari jeda ±40 ms)
    mqtt.publish("cp1e/esp32/online", "1", true);
    mqtt.subscribe("cp1e/perintah/a", 1);    // perintah memakai QoS 1
    mqtt.subscribe("cp1e/perintah/b", 1);
    mqtt.subscribe("cp1e/uji/mulai", 1);
    kirimStatus('a', statusA);
    kirimStatus('b', statusB);
    Serial.println("MQTT tersambung.");
  } else {
    Serial.printf("MQTT gagal, kode %d\n", mqtt.state());
  }
}

// ---------- pembacaan status dengan penahan pantulan ----------
void periksaKanal(char kanal, int pin, volatile bool& adaTepi, bool& status, bool& kunci, uint32_t& tKunci) {
  if (adaTepi) {
    adaTepi = false;
    bool sekarang = (digitalRead(pin) == LOW);   // LOW = output PLC ON
    if (!kunci && sekarang != status) {
      status = sekarang;
      if (!(ujiBerjalan && kanal == 'a')) kirimStatus(kanal, status);   // kirim secepatnya
      kunci = true;
      tKunci = millis();
    }
  }
  if (kunci && millis() - tKunci >= KUNCI_PANTUL_MS) {
    kunci = false;
    bool sekarang = (digitalRead(pin) == LOW);
    if (sekarang != status) {                    // koreksi bila tepi tadi hanya pantulan
      status = sekarang;
      if (!(ujiBerjalan && kanal == 'a')) kirimStatus(kanal, status);
    }
  }
}

// ---------- uji latensi lokal: ESP32 -> PLC -> relay -> ESP32 ----------
void tungguMs(uint32_t ms) {
  uint32_t mulai = millis();
  while (millis() - mulai < ms) {
    sambungMqtt();   // sambung ulang bila MQTT putus di tengah uji
    mqtt.loop();     // jaga koneksi MQTT tetap hidup selama uji
    periksaKanal('b', PIN_IN_B, adaTepiB, statusB, kunciB, tKunciB);   // status B (lampu/STOP) tetap terkirim
    delay(1);
  }
}

// Satu sampel: ubah GPIO26 lalu tunggu tepi pertama di GPIO32. Mengembalikan ms, atau -1 bila timeout.
float ukurSatu(bool nyalakan) {
  ujiLevelTarget = nyalakan ? 0 : 1;   // relay ON -> opto ON -> GPIO32 LOW
  if ((uint32_t)digitalRead(PIN_IN_A) == ujiLevelTarget) {
    return -1;   // keadaan awal sudah sama dengan target: sampel tidak sah, hitung sebagai timeout
  }
  uint32_t t0 = micros();   // t0 dicatat SEBELUM ISR boleh mencatat tepi, jadi ujiWaktuTepi >= t0
  ujiSiaga = true;
  digitalWrite(PIN_OUT_A, nyalakan ? HIGH : LOW);
  uint32_t mulai = millis();
  while (ujiSiaga && millis() - mulai < TIMEOUT_SAMPEL_MS) {
    yield();   // tunggu tanpa mqtt.loop agar waktu tepi tidak tertunda
  }
  if (ujiSiaga) {          // tidak ada tepi sampai batas waktu
    ujiSiaga = false;
    return -1;
  }
  return (ujiWaktuTepi - t0) / 1000.0f;
}

void urutkan(float* a, int n) {   // insertion sort, cukup untuk <= 500 data
  for (int i = 1; i < n; i++) {
    float x = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; j--; }
    a[j + 1] = x;
  }
}

float persentil(float* a, int n, float p) {
  if (n == 0) return -1;
  int idx = (int)(p * (n - 1) + 0.5f);
  return a[idx];
}

void jalankanUji(int n) {
  ujiBerjalan = true;
  int nOn = 0, nOff = 0, timeout = 0;
  Serial.printf("Uji latensi kanal A: %d sampel...\n", n);

  digitalWrite(PIN_OUT_A, LOW);
  tungguMs(300);

  for (int i = 0; i < n; i++) {
    float on = ukurSatu(true);
    if (on < 0) timeout++; else sampelOn[nOn++] = on;
    tungguMs(random(100, 301));        // jeda acak 100–300 ms agar tidak "sinkron" dengan scan PLC

    float off = ukurSatu(false);
    if (off < 0) timeout++; else sampelOff[nOff++] = off;
    tungguMs(random(100, 301));
  }

  urutkan(sampelOn, nOn);
  urutkan(sampelOff, nOff);

  char json[400];
  snprintf(json, sizeof(json),
    "{\"n\":%d,\"timeout\":%d,"
    "\"on_min\":%.2f,\"on_median\":%.2f,\"on_p95\":%.2f,\"on_maks\":%.2f,"
    "\"off_min\":%.2f,\"off_median\":%.2f,\"off_p95\":%.2f,\"off_maks\":%.2f}",
    n, timeout,
    nOn ? sampelOn[0] : -1, persentil(sampelOn, nOn, 0.5f), persentil(sampelOn, nOn, 0.95f), nOn ? sampelOn[nOn - 1] : -1,
    nOff ? sampelOff[0] : -1, persentil(sampelOff, nOff, 0.5f), persentil(sampelOff, nOff, 0.95f), nOff ? sampelOff[nOff - 1] : -1);

  Serial.println(json);
  mqtt.publish("cp1e/uji/hasil", json);

  digitalWrite(PIN_OUT_A, LOW);
  tungguMs(50);          // biarkan relay stabil OFF
  adaTepiA = false;      // buang sisa tepi dari uji
  kunciA = false;
  ujiBerjalan = false;
  statusA = (digitalRead(PIN_IN_A) == LOW);
  kirimStatus('a', statusA);
}

// ---------- setup & loop ----------
void setup() {
  Serial.begin(115200);
  delay(500);

  digitalWrite(PIN_OUT_A, LOW);   // input PLC OFF saat awal (diset sebelum pinMode agar tidak ada kedip)
  digitalWrite(PIN_OUT_B, LOW);
  pinMode(PIN_OUT_A, OUTPUT);
  pinMode(PIN_OUT_B, OUTPUT);
  pinMode(PIN_IN_A, INPUT_PULLUP);   // tetap pasang pull-up luar 10 kΩ agar tepi cepat
  pinMode(PIN_IN_B, INPUT_PULLUP);

  statusA = (digitalRead(PIN_IN_A) == LOW);
  statusB = (digitalRead(PIN_IN_B) == LOW);
  attachInterrupt(digitalPinToInterrupt(PIN_IN_A), isrA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_IN_B), isrB, CHANGE);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);           // matikan modem sleep: sangat berpengaruh pada latensi WiFi
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan WiFi");
  int coba = 0;
  while (WiFi.status() != WL_CONNECTED && coba < 40) {
    delay(500);
    Serial.print(".");
    coba++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi tersambung, IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi belum tersambung; akan dicoba ulang otomatis.");
  }

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(saatPesanMasuk);
  mqtt.setBufferSize(512);         // cukup untuk JSON hasil uji
  mqtt.setKeepAlive(15);
  randomSeed(esp_random());
}

void loop() {
  sambungMqtt();
  mqtt.loop();

  periksaKanal('a', PIN_IN_A, adaTepiA, statusA, kunciA, tKunciA);
  periksaKanal('b', PIN_IN_B, adaTepiB, statusB, kunciB, tKunciB);

  if (ujiDiminta > 0) {
    int n = ujiDiminta;
    ujiDiminta = 0;
    jalankanUji(n);
  }

  if (millis() - tSinkronTerakhir >= JEDA_SINKRON_MS) {   // sinkronisasi berkala
    tSinkronTerakhir = millis();
    if (mqtt.connected()) {
      kirimStatus('a', statusA);
      kirimStatus('b', statusB);
    }
  }
}
```

### Cara kerja bagian penting program

1. `saatPesanMasuk()` menerima perintah A/B dan permintaan uji melalui MQTT.
2. `isrA()` dan `isrB()` mendeteksi perubahan output PLC melalui GPIO32/33. ISR kanal A juga mencatat tepi pertama saat pengukuran.
3. `periksaKanal()` menerjemahkan aktif LOW menjadi status logis, mengirim perubahan, dan menahan pantulan relay.
4. `ukurSatu()` mengukur waktu satu transisi lokal, sedangkan `jalankanUji()` mengumpulkan sampel dan menghitung statistik.
5. Status dikirim saat berubah dengan QoS 0 dan disinkronkan setiap 5 detik. Perintah memakai subscribe QoS 1.
6. Topik `cp1e/esp32/online` memakai *Last Will and Testament* (LWT): broker mempertahankan `0` bila ESP32 terputus mendadak dan firmware mengirim `1` saat tersambung.

## 8. Tabel Pengamatan

### 8.1 Uji fungsi

Isi `ON/OFF`, `1/0`, atau keterangan hasil pengamatan yang sesuai.

| No | Pengujian | Input/output PLC yang diamati | Indikator dashboard | Hasil dan keterangan |
|---:|---|---|---|---|
| 1 | Perintah A = `1` | `0.04` = ....; `100.03` = .... | Status A = .... |  |
| 2 | Perintah A = `0` | `0.04` = ....; `100.03` = .... | Status A = .... |  |
| 3 | Perintah B = `1` | `0.05` = ....; `100.00` = ....; `100.04` = .... | Status B = .... |  |
| 4 | Perintah B = `0` | `0.05` = ....; `100.00` = ....; `100.04` = .... | Status B = .... |  |
| 5 | Saklar lokal `0.06` diaktifkan | `100.00` = .... | Status B = .... |  |
| 6 | STOP ditekan saat perintah IoT meminta ON | `0.07` = ....; `100.00` = .... | Status B = .... |  |
| 7 | Perintah IoT ON saat STOP masih aktif | `100.00` = .... | Status B = .... |  |

Varian COM input yang digunakan: ............................................

Alamat IP ESP32: ..............................................................

### 8.2 Latensi dengan input constant 8 ms

Tanggal/kondisi jaringan: .......................................................

| Jenis pengukuran | Jumlah | Min (ms) | Median (ms) | p95 (ms) | Maks (ms) | Timeout/gagal |
|---|---:|---:|---:|---:|---:|---:|
| Lokal kanal A — ON | 100 sampel |  |  |  |  |  |
| Lokal kanal A — OFF | 100 sampel |  |  |  |  |  |
| End-to-end Node-RED — ON | 20 siklus |  |  |  |  |  |
| End-to-end Node-RED — OFF | 20 siklus |  |  |  |  |  |

### 8.3 Latensi dengan input constant 1 ms

Tanggal/kondisi jaringan: .......................................................

| Jenis pengukuran | Jumlah | Min (ms) | Median (ms) | p95 (ms) | Maks (ms) | Timeout/gagal |
|---|---:|---:|---:|---:|---:|---:|
| Lokal kanal A — ON | 100 sampel |  |  |  |  |  |
| Lokal kanal A — OFF | 100 sampel |  |  |  |  |  |
| End-to-end Node-RED — ON | 20 siklus |  |  |  |  |  |
| End-to-end Node-RED — OFF | 20 siklus |  |  |  |  |  |

### 8.4 Latensi dengan input constant 0 ms (*no filter*)

Tanggal/kondisi jaringan: .......................................................

| Jenis pengukuran | Jumlah | Min (ms) | Median (ms) | p95 (ms) | Maks (ms) | Timeout/gagal |
|---|---:|---:|---:|---:|---:|---:|
| Lokal kanal A — ON | 100 sampel |  |  |  |  |  |
| Lokal kanal A — OFF | 100 sampel |  |  |  |  |  |
| End-to-end Node-RED — ON | 20 siklus |  |  |  |  |  |
| End-to-end Node-RED — OFF | 20 siklus |  |  |  |  |  |

Catatan perbandingan dan perilaku tombol/sensor pada setiap setelan:

................................................................................

................................................................................

................................................................................

## 9. Pertanyaan

1. Mengapa ESP32 tidak dapat memakai protokol data serial atau Ethernet langsung pada CP1E-E20SDR-A, dan bagaimana jembatan I/O mengatasi keterbatasan tersebut?
2. Mengapa GND ESP32 harus terpisah dari 0 V PSU 24 VDC, dan mengapa COM3 tidak boleh dicampur dengan beban 220 VAC?
3. Tunjukkan perhitungan arus dan daya resistor 2,2 kΩ pada jalur PLC → ESP32. Mengapa nilai arus serta rating 0,5 W dipilih?
4. Bandingkan hasil lokal dan *end-to-end* pada input constant 8 ms, 1 ms, dan 0 ms. Jelaskan peran filter input, scan PLC, relay, WiFi sleep, dan Nagle terhadap hasil yang kalian ukur.
5. Mengapa perintah IoT tidak boleh mengalahkan STOP lokal, dan apa dampak pengaturan `0CH: CIO 0` terhadap STOP serta input lain di panel?

## 10. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan, hasil uji fungsi, dan data latensi yang diperoleh. Sertakan setelan yang menurut kelompok paling sesuai untuk panel beserta alasannya.

................................................................................

................................................................................

................................................................................

................................................................................

## 11. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| Input `0.04`/`0.05` tidak berubah | Varian polaritas COM tidak sesuai, LED/transistor PC817 terbalik, atau sambungan kendor | Matikan semua catu, periksa kembali COM panel, tabel varian, arah komponen, dan resistor 150 Ω |
| PSU 24 VDC mengalami hubung singkat setelah COM diubah | COM yang sudah +24 V disambung ke 0 V atau polaritas optocoupler salah | Matikan sumber segera; jangan nyalakan kembali sebelum guru/teknisi memeriksa seluruh kabel dan memilih varian yang benar |
| Output relay berubah tetapi GPIO32/33 tidak | Pull-up 10 kΩ, resistor 2,2 kΩ, arah LED, atau emitor ke GND ESP32 salah | Matikan catu lalu cocokkan setiap sambungan dengan tabel arah PLC → ESP32 |
| Status dashboard selalu terbalik | Pembacaan aktif LOW diartikan sebagai aktif HIGH | Gunakan firmware yang diberikan; pada sisi pin, LOW berarti output PLC ON dan dikirim sebagai status `1` |
| Kontak relay kurang andal pada rangkaian LED | Nilai resistor salah atau rating komponen tidak sesuai | Gunakan 2,2 kΩ 0,5 W sehingga arus rancangan sekitar 10,4 mA; periksa tegangan PSU 24 VDC |
| Lampu tidak dapat dikendalikan IoT atau saklar | STOP `0.07` aktif, kontak NC terbalik, atau polaritas saklar tidak sesuai varian COM | Kembalikan STOP ke kondisi normal dan periksa bahwa input `0.07` ON saat normal; perbaiki kabel dalam keadaan tanpa catu |
| Perintah IoT tetap menyalakan lampu saat STOP aktif | Urutan ladder salah atau rangkaian STOP tidak sesuai | Hentikan penggunaan IoT; periksa `LD 0.05`, `OR 0.06`, `AND 0.07`, `OUT 100.00` dan uji STOP secara lokal |
| ESP32 gagal terhubung ke WiFi | SSID/sandi salah atau jaringan bukan 2,4 GHz | Periksa konfigurasi firmware dan gunakan jaringan 2,4 GHz yang menjangkau komputer broker |
| ESP32 online di WiFi tetapi MQTT gagal | `MQTT_HOST` salah, Mosquitto belum berjalan, atau jaringan memisahkan klien | Gunakan IP komputer broker yang sebenarnya, jalankan Mosquitto, dan periksa jaringan lokal serta kode `mqtt.state()` |
| Dashboard tidak tersedia | Node-RED belum berjalan atau alamat salah | Jalankan Node-RED lalu buka `http://localhost:1880/ui` dari komputer server; gunakan IP server dari perangkat lain |
| Flow tidak lengkap setelah impor | Paket dashboard belum terpasang | Pasang `node-red-dashboard` melalui **Manage palette**, kemudian impor dan **Deploy** ulang |
| Kode gagal dikompilasi karena `PubSubClient` tidak ditemukan | Pustaka belum dipasang | Pasang PubSubClient oleh Nick O'Leary melalui Library Manager |
| Perubahan input constant tidak memengaruhi hasil | Settings belum ditransfer atau PLC belum mengalami *power cycle* | Transfer dengan opsi **Settings** dicentang, lalu matikan dan nyalakan kembali PLC |
| Uji lokal menghasilkan timeout | Loopback `0.04` → `100.03` tidak bekerja, kabel status A salah, atau relay/opto tidak merespons | Hentikan uji, periksa rung 0 dan seluruh jalur kanal A; pastikan tidak ada perintah A lain selama uji |
| Uji end-to-end gagal tetapi uji lokal berhasil | Broker, WiFi, MQTT, atau Node-RED terputus/lambat | Periksa status online ESP32, broker lokal, topik MQTT, dan jaringan; bedakan kegagalan komunikasi dari kegagalan loopback PLC |
| Tombol/sensor menjadi tidak stabil pada 0–1 ms | Filter kecil berlaku untuk semua input dan meneruskan pantulan/derau | Hentikan pengujian bila memengaruhi keselamatan; bersama guru pilih setelan yang sesuai untuk seluruh panel dan ulangi pemeriksaan setelah *power cycle* |

## 12. Sumber

1. Omron, **W479 — SYSMAC CP Series CP1E CPU Unit Hardware User's Manual**:  
   https://files.omron.eu/downloads/latest/manual/en/w479_cp1e_cpu_unit_hardware_users_manual_en.pdf
2. Omron, **W480 — SYSMAC CP Series CP1E CPU Unit Software User's Manual**:  
   https://files.omron.eu/downloads/latest/manual/en/w480_cp1e_cpu_unit_software_users_manual_en.pdf
3. Omron, **Katalog CP1E P061**:  
   https://www.fa.omron.co.jp/data_pdf/cat/cp1e_p061-e1_17_6_csm2118.pdf
4. **RFC 896 — Nagle**:  
   https://www.rfc-editor.org/rfc/rfc896
5. **RFC 1122 — Delayed ACK**:  
   https://www.rfc-editor.org/rfc/rfc1122
6. Marc Brooker, **Nagle dan Delayed ACK**:  
   https://brooker.co.za/blog/2024/05/09/nagle.html

Bahan praktikum pendamping: `_catatan/_spek.md`, `_catatan/_fakta-w479.md`, `node-red/README.md`, dan `../riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md`.
