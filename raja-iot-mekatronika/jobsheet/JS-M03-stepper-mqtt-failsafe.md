# JS-M03 — Motor Stepper melalui MQTT dengan Fail-Safe

## 1. Identitas

| Keterangan | Isian |
|---|---|
| Mata pelajaran | ........................................................ |
| Kelas/program keahlian | ........................................................ |
| Waktu | 6 × 45 menit |
| Nama/NIS | ........................................................ |
| Prefix perangkat MQTT | `pabrik/lab/stepper1` |
| Versi perangkat lunak acuan | Arduino core esp32 keluarga **3.x**, AccelStepper, PubSubClient **2.8**, ArduinoJson **7.x**. Kode lolos kompilasi tanpa error/warning pada core **3.3.13** dan **4.0.0** dengan AccelStepper 1.64 dan ArduinoJson 7.4.3 (Desember 2026); belum diuji di hardware |

## 2. Tujuan Praktikum

Setelah praktikum, siswa diharapkan mampu:

1. Merangkai ESP32 DevKit V1, driver A4988, dan motor NEMA17 dengan catu motor 12 V yang benar.
2. Mengatur arus motor melalui Vref dan memilih konfigurasi microstepping.
3. Mengendalikan posisi, kecepatan, homing, stop, dan reset melalui satu topik perintah JSON pada broker Mosquitto lokal ber-autentikasi.
4. Membuat program non-blocking dengan `millis()`, AccelStepper, serta auto-reconnect Wi-Fi dan MQTT yang tidak memblokir pulsa stepper saat motor bergerak.
5. Memasang limit switch home dan akhir berlogika NC (normally closed).
6. Menerapkan e-stop NC yang memutus daya driver secara hardware, mengunci state `ESTOP_LATCHED`, dan dilaporkan ke topik `state` serta `alarm` MQTT.
7. Membuat dashboard Node-RED sederhana dan menguji fungsi fail-safe secara sistematis.

## 3. Dasar Teori Singkat

### Motor stepper dan driver STEP/DIR

NEMA17 adalah ukuran kerangka motor, bukan jaminan nilai arus atau torsi. Motor stepper memiliki dua belitan yang diberi arus secara bergantian agar poros bergerak dalam langkah-langkah. Motor hibrida yang umum dipakai mempunyai 200 langkah penuh per putaran, yaitu 1,8° per langkah.

ESP32 tidak boleh menggerakkan belitan motor secara langsung. Driver A4988 mengatur arus belitan berdasarkan pulsa pada pin STEP dan arah pada pin DIR. Satu pulsa STEP menghasilkan satu langkah atau satu microstep. Pin EN bersifat aktif LOW: LOW mengaktifkan keluaran driver, sedangkan HIGH mematikan keluaran. Kehilangan holding torque saat EN HIGH dapat membuat beban bergerak karena gravitasi, sehingga sumbu vertikal memerlukan rem mekanis.

TMC2208 dapat digunakan sebagai pengganti selama modulnya mendukung mode STEP/DIR. Nama pin modul dapat berbeda: VCC_IO setara catu logika, VM setara VMOT, dan EN umumnya aktif LOW. Mode UART tidak digunakan pada jobsheet ini.

### Microstepping dan arus Vref

Microstepping membagi satu langkah penuh menjadi langkah yang lebih kecil. Pada A4988, MS1, MS2, dan MS3 yang semuanya HIGH memilih 1/16 langkah. Dengan motor 200 langkah per putaran:

```text
Jumlah pulsa per putaran = 200 × 16 = 3.200 pulsa
```

Microstepping membuat gerakan lebih halus dan mengurangi resonansi. Resolusi perintah memang membesar, tetapi akurasi mekanis tidak otomatis menjadi 16 kali lebih baik. Torsi per microstep juga berbeda dari torsi holding pada langkah penuh.

Vref menentukan batas arus driver. Pada A4988 yang memakai rumus umum, hubungan arus puncak per fase adalah:

```text
Itrip = Vref / (8 × Rs)       atau       Vref = Itrip × 8 × Rs
```

`Rs` adalah resistor sense pada modul, bukan resistor belitan motor. Contoh untuk target Itrip 0,7 A: dengan Rs 0,05 Ω diperoleh Vref 0,28 V; dengan Rs 0,10 Ω diperoleh Vref 0,56 V. Modul tiruan dapat memakai nilai Rs dan rumus berbeda. Periksa skema atau dokumentasi produsen modul. Untuk TMC2208, gunakan rumus arus RMS dari produsen modul karena tidak sama dengan rumus A4988.

Pilih arus yang tidak melebihi rating motor dan kemampuan pendinginan driver. Arus terlalu besar menyebabkan motor dan driver panas; arus terlalu kecil menyebabkan langkah hilang. Potensiometer Vref hanya diputar sedikit dengan obeng isolasi yang sesuai.

### Fail-safe, limit switch NC, dan e-stop

**Fail-safe** berarti kegagalan membawa sistem ke kondisi lebih aman. Limit switch NC dipasang antara input dan GND dengan **pull-up eksternal 4,7 kΩ ke 3V3**. Kapasitor **100 nF** antara GPIO dan GND menapis derau pada kabel. Saat kabel baik dan saklar tidak ditekan, input membaca LOW. Saat saklar aktif, kabel putus, atau konektor lepas, input menjadi HIGH. Dengan demikian, kabel putus tidak terlihat sebagai kondisi normal.

E-stop berbeda dari perintah stop MQTT. Perintah stop adalah fungsi operasional yang masih bergantung pada program dan jaringan. E-stop adalah alat keselamatan yang harus bekerja tanpa ESP32, Wi-Fi, MQTT, atau Node-RED. Kontak NC e-stop dihubungkan secara hardwired ke **relai safety dengan reset manual**, yang mengendalikan kontaktor atau relai daya untuk memutus +12 V menuju VMOT. Melepas e-stop tidak langsung menghidupkan daya; operator harus memeriksa area lalu menekan reset manual. Kontak bantu NC relai safety memberi sinyal ke ESP32 sehingga firmware mengunci state `ESTOP_LATCHED`. Setelah reset manual pada relai safety, operator masih wajib mengirim perintah `reset` untuk membuka kunci ke `IDLE` (dengan motor tetap mati) lalu melakukan **homing ulang** sebelum gerak posisi diizinkan. ESP32 tetap mendapat daya melalui USB agar alarm dapat dikirim.

Limit home menetapkan titik nol. Limit akhir mencegah gerakan positif melewati batas. Program juga memakai batas posisi perangkat lunak, tetapi batas ini tidak menggantikan saklar fisik.

### Kontrak topik MQTT, state machine, dan Node-RED

MQTT memakai pola publish/subscribe melalui broker Mosquitto lokal dengan **autentikasi username dan password** (bukan anonim). Seluruh topik mengikuti kontrak bersama `pabrik/<area>/<perangkat>/<jenis>` untuk perangkat **`pabrik/lab/stepper1`**:

| Topik | Arah | Retain | QoS | Isi |
|---|---|---:|---:|---|
| `pabrik/lab/stepper1/cmd` | Node-RED / operator → ESP32 | tidak | 1 | JSON perintah: `move`, `speed`, `home`, `stop`, `reset` |
| `pabrik/lab/stepper1/state` | ESP32 → broker | ya | 0* | JSON state mesin (`IDLE`, `HOMING`, `RUN`, `ESTOP_LATCHED`, `LIMIT_FAULT`) |
| `pabrik/lab/stepper1/telemetry` | ESP32 → broker | tidak | 0 | JSON posisi dan kecepatan motor |
| `pabrik/lab/stepper1/alarm` | ESP32 → broker | ya | 0* | JSON kejadian alarm keselamatan / pemulihan |
| `pabrik/lab/stepper1/status` | ESP32 → broker (LWT) | ya | 1 (LWT) | Teks biasa `online` atau `offline` |

*\*Catatan pustaka:* `PubSubClient` v2.8 mendukung **QoS 1** untuk `subscribe()` dan **Last Will (`willQos = 1`)**, sedangkan `publish()` mengirim pada QoS 0. `ts_ms` pada praktikum mandiri ini memakai `millis()` (milidetik sejak boot); bila kelak disambungkan ke stack Capstone (Telegraf + InfluxDB 2), ubah `ts_ms` ke epoch Unix milidetik melalui NTP agar grafik waktu akurat.

Contoh payload JSON per topik:

- **Perintah (`pabrik/lab/stepper1/cmd`):**
  ```json
  {"ts_ms":1766400000000,"cmd":"move","value":3200,"unit":"step","quality":"good"}
  ```
  Nilai `cmd` yang valid:
  - `"move"` dengan `value` integer `0` sampai `32000` (posisi target dalam langkah).
  - `"speed"` dengan `value` angka `50` sampai `4000` (kecepatan dalam langkah/s).
  - `"home"` (`value`: `null`) untuk memulai sekuens homing 3 tahap.
  - `"stop"` (`value`: `null`) untuk perlambatan operasional terkendali lalu mematikan EN.
  - `"reset"` (`value`: `null`) untuk membuka kunci `ESTOP_LATCHED` atau `LIMIT_FAULT` kembali ke `IDLE` setelah kondisi fisik aman (homing ulang tetap wajib sebelum `move`).

- **State (`pabrik/lab/stepper1/state`, retained):**
  ```json
  {"ts_ms":125000,"value":"IDLE","unit":"state","quality":"good","homed":true,"phase":"none","home":false,"end":false,"estop":false,"target":0,"speed_set":1600}
  ```

- **Telemetry (`pabrik/lab/stepper1/telemetry`):**
  ```json
  {"ts_ms":125000,"position":3200,"target":3200,"speed_actual":0.0,"speed_set":1600,"unit":"step","quality":"good"}
  ```

- **Alarm (`pabrik/lab/stepper1/alarm`, retained untuk alarm keselamatan):**
  ```json
  {"ts_ms":125000,"value":"ESTOP","unit":"alarm","quality":"fault","active":true,"message":"E-stop aktif atau kabel NC putus"}
  ```

- **Status (`pabrik/lab/stepper1/status`, LWT retained):** teks biasa `online` atau `offline`.

Ringkasan lima keadaan (*state*) mesin:
1. **`IDLE`**: motor berhenti. Perintah `move` hanya diterima jika `homed == true`.
2. **`HOMING`**: sumbu menjalankan sekuens cepat → mundur → lambat menuju limit home (`phase`: `fast`, `backoff`, `slow`).
3. **`RUN`**: motor bergerak menuju posisi target atau melambat terkendali saat menerima `stop`.
4. **`ESTOP_LATCHED`**: terkunci karena e-stop NC aktif atau kabel putus; driver dimatikan segera (`EN = HIGH`). Tidak otomatis pulih saat e-stop dilepas—wajib reset manual relai safety, kirim `cmd: "reset"` ke `IDLE`, lalu `cmd: "home"`.
5. **`LIMIT_FAULT`**: terkunci karena menyentuh limit akhir saat gerak positif, menyentuh limit home di luar homing, timeout homing, atau switch home tidak terlepas; driver dimatikan segera. Pemulihan wajib kirim `cmd: "reset"` ke `IDLE` lalu `cmd: "home"`.

Jika broker atau Wi-Fi terputus saat motor sedang bergerak (`RUN`/`HOMING`), firmware **menunda** upaya reconnect sampai motor berhenti agar `stepper.run()` tidak tersendat atau kehilangan langkah. Saat diam, timeout soket dibatasi **2 detik** (`mqtt.setSocketTimeout(2)`) sehingga pemantauan keselamatan lokal tetap responsif.

## 4. Alat dan Bahan

| No | Nama | Jumlah | Keterangan |
|---:|---|---:|---|
| 1 | ESP32 DevKit V1 | 1 | ESP32-WROOM-32, Arduino core esp32 3.x |
| 2 | Driver A4988 | 1 | Dapat diganti TMC2208 mode STEP/DIR |
| 3 | Motor NEMA17 | 1 | Dua fase, diketahui arus ratingnya |
| 4 | Catu 12 VDC | 1 | Arus sesuai motor, dengan pembatas arus/sekring |
| 5 | E-stop NC dua kanal | 1 | Dihubungkan ke input relai safety |
| 6 | Relai safety dan kontaktor/relai daya DC | 1 set | Dengan reset manual dan kontak bantu NC |
| 7 | Limit switch NC | 2 | Untuk home dan akhir |
| 8 | Resistor 4,7 kΩ | 2 | Pull-up eksternal GPIO32 dan GPIO33 ke 3V3 |
| 9 | Kapasitor keramik 100 nF | 2 | Filter dari GPIO32 dan GPIO33 ke GND |
| 10 | Kapasitor elektrolit minimal 100 µF, 25 V | 1 | Wajib dekat VMOT dan GND driver |
| 11 | Heatsink driver | 1 | Dipasang sesuai petunjuk modul |
| 12 | Breadboard, terminal sekrup, dan kabel | Secukupnya | Kabel daya motor jangan memakai jumper tipis |
| 13 | Obeng trim isolasi dan multimeter | 1 | Pengaturan serta pengukuran Vref |
| 14 | Komputer, router Wi-Fi 2,4 GHz | 1 | Arduino IDE, Mosquitto, dan Node-RED |
| 15 | Rel mekanis dan dudukan motor | 1 | Motor dan carriage harus terpasang kokoh |

## Catatan Keselamatan

> **Bahaya gerak dan listrik**
>
> Matikan catu 12 V dan cabut USB sebelum merangkai atau mengubah kabel. Jangan mencolok atau melepas motor saat driver berdaya karena lonjakan dapat merusak driver. Perhatikan polaritas kapasitor. Jangan memasukkan 12 V ke pin ESP32 atau VDD driver.

1. Pasang motor pada dudukan dan jauhkan rambut, pakaian longgar, serta jari dari bagian bergerak. Uji pertama dilakukan tanpa beban dan pada kecepatan rendah.
2. **E-stop NC wajib terhubung hardwired ke relai safety dan memutus catu motor VMOT melalui kontaktor/relai daya.** Pin EN, perintah MQTT, dan kode `disableOutputs()` hanya lapisan tambahan, bukan pengganti pemutus daya hardware.
3. Relai safety harus memakai **reset manual**. Setelah e-stop dilepas, periksa area, tekan reset manual untuk memulihkan catu, kirim `reset` untuk membuka kunci state, lalu lakukan homing ulang. Kontak daya harus memiliki rating arus dan tegangan DC yang memadai. Mesin sesungguhnya juga memerlukan proteksi dan penilaian risiko sesuai standar.
4. Sumbu vertikal dapat jatuh ketika VMOT terputus. Gunakan rem, counterbalance, atau penahan mekanis. Praktikum ini menggunakan sumbu horizontal.
5. Jangan menahan poros motor dengan tangan. Jangan melakukan pengujian limit dengan carriage berkecepatan tinggi.
6. Driver dapat menjadi panas. Sediakan heatsink dan ventilasi, lalu matikan daya sebelum menyentuh atau mengubah Vref secara mekanis.

## 5. Skema Rangkaian

Gunakan jalur daya dan jalur sinyal yang rapi. GND catu 12 V, GND driver, dan GND ESP32 dihubungkan menjadi referensi bersama. Jalur +12 V ke VMOT melewati kontak daya kontaktor/relai yang dikendalikan relai safety. USB tetap menghidupkan ESP32 ketika e-stop ditekan.

### Tabel Koneksi Pin

| No | Bagian | Terhubung ke | Keterangan |
|---:|---|---|---|
| 1 | STEP A4988/TMC2208 | GPIO26 ESP32 | Pulsa langkah |
| 2 | DIR A4988/TMC2208 | GPIO27 ESP32 | Arah putaran |
| 3 | EN A4988/TMC2208 | GPIO25 ESP32 | Aktif LOW; pemati keluaran oleh software |
| 4 | VDD/VCC_IO | 3V3 ESP32 | Logika 3,3 V |
| 5 | GND logika | GND ESP32 dan GND catu 12 V | Referensi bersama |
| 6 | VMOT/VM | +12 V melalui kontak daya kontaktor/relai safety | Daya driver terputus saat e-stop aktif sampai reset manual |
| 7 | GND daya driver | GND catu 12 V | Wajib kapasitor elektrolit ≥100 µF dekat VMOT–GND |
| 8 | A4988 RESET dan SLEEP | Keduanya dihubungkan ke 3V3 | Driver aktif; ikuti petunjuk modul |
| 9 | A4988 MS1, MS2, MS3 | 3V3 | Microstepping 1/16 pada A4988 |
| 10 | Belitan motor fase 1 | 1A dan 1B | Pasangan kabel satu belitan |
| 11 | Belitan motor fase 2 | 2A dan 2B | Pasangan kabel belitan lainnya |
| 12 | Limit home NC | GPIO32 dan GND | `INPUT`; HIGH berarti aktif/kabel putus |
| 13 | Pull-up home 4,7 kΩ | Antara GPIO32 dan 3V3 | Wajib pull-up eksternal |
| 14 | Kapasitor home 100 nF | Antara GPIO32 dan GND | Filter derau, sedekat mungkin dengan ESP32 |
| 15 | Limit akhir NC | GPIO33 dan GND | `INPUT`; HIGH berarti aktif/kabel putus |
| 16 | Pull-up akhir 4,7 kΩ | Antara GPIO33 dan 3V3 | Wajib pull-up eksternal |
| 17 | Kapasitor akhir 100 nF | Antara GPIO33 dan GND | Filter derau, sedekat mungkin dengan ESP32 |
| 18 | Kontak bantu NC relai safety | GPIO19 dan GND | `INPUT_PULLUP`; HIGH saat e-stop aktif/belum reset |

Pasangan belitan motor dapat diketahui dari datasheet atau dengan mengukur resistansinya. Jangan menebak hanya dari warna kabel. Pada TMC2208, pengaturan MS1/MS2 mengikuti tabel modul; MS3 dan pasangan RESET–SLEEP khusus A4988 tidak dipindahkan begitu saja.

STEP/DIR/EN memakai GPIO26/27/25, sehingga tidak menggunakan GPIO1/3 untuk UART0 maupun GPIO5/14/15 yang dapat mengeluarkan sinyal saat boot. GPIO6–11 untuk flash juga tidak digunakan. ADC1 pada ESP32-WROOM-32 hanya tersedia di GPIO32–36 dan GPIO39; jobsheet ini memakai GPIO32/33 sebagai input digital, bukan ADC.

## 6. Langkah Kerja

### A. Menyiapkan perangkat lunak dan Mosquitto ber-autentikasi

1. Pasang Arduino IDE dan paket board **esp32 by Espressif Systems** keluarga 3.x (teruji kompilasi pada 3.3.13; versi 4.0.0 juga lolos) melalui Boards Manager.
2. Pilih **Tools → Board → esp32 → ESP32 Dev Module**, kemudian pilih port board dan Serial Monitor 115200 baud.
3. Melalui Library Manager, pasang:
   - **AccelStepper versi 1.61** karya Mike McCauley,
   - **PubSubClient versi 2.8** karya Nick O'Leary, dan
   - **ArduinoJson versi 7.2.0** karya Benoit Blanchon.
4. Pasang Mosquitto dan Node-RED pada komputer praktikum. Buat akun broker Mosquitto (jangan memakai mode anonim):

   ```bash
   mosquitto_passwd -b -c passwd pabrik "PASSWORD_MQTT_ANDA"
   ```

   Buat file `mosquitto-stepper.conf`:

   ```text
   listener 1883 0.0.0.0
   allow_anonymous false
   password_file passwd
   ```

   Jalankan Mosquitto dengan `mosquitto -c mosquitto-stepper.conf -v`.
5. Catat alamat IP komputer broker, misalnya `192.168.1.10`. ESP32, Node-RED, dan broker harus berada pada jaringan privat lokal yang dapat saling menjangkau.
6. Buka terminal pemantau untuk melihat seluruh topik stepper:

   ```bash
   mosquitto_sub -h 192.168.1.10 -u pabrik -P "PASSWORD_MQTT_ANDA" -t "pabrik/lab/stepper1/#" -v
   ```

### B. Merangkai dan mengatur driver

1. Lepaskan semua sumber daya. Rakit e-stop NC ke relai safety, reset manual, dan kontaktor/relai daya pada jalur +12 V menuju VMOT sesuai tabel serta petunjuk perangkat.
2. Pasang pull-up eksternal 4,7 kΩ dan kapasitor 100 nF untuk setiap limit. Periksa pasangan belitan, kapasitor elektrolit ≥100 µF dekat VMOT, GND bersama, dan polaritas catu. Pastikan carriage dapat bergerak bebas di antara kedua limit.
3. Identifikasi resistor sense dan rumus Vref modul. Hitung Vref dari arus motor yang dipilih.
4. Ikuti prosedur pengukuran Vref dari produsen modul menggunakan multimeter. Putar trimmer sedikit demi sedikit. Jangan menyentuh bagian rangkaian lain dengan obeng.
5. Atur microstepping 1/16 untuk A4988 sesuai tabel. Untuk TMC2208, cocokkan tabel mode STEP/DIR modul yang digunakan.

### C. Memprogram ESP32

1. Salin kode lengkap pada bagian 7 ke sketch `JS_M03_Stepper_MQTT_Failsafe`.
2. Ganti `NAMA_WIFI`, `PASSWORD_WIFI`, `IP_BROKER`, `USER_MQTT`, dan `PASS_MQTT`. Gunakan Wi-Fi 2,4 GHz dan kredensial broker lokal Anda (jangan meng-commit password asli ke Git).
3. Periksa kembali enam nomor pin pada kode (`26/27/25/32/33/19`). Jika `POSISI_MAKS` diubah, sesuaikan pula panjang rel nyata.
4. Klik **Verify**, lalu **Upload**. Program tidak menerima perintah `move` sebelum homing berhasil (`homed: true`).
5. Amati Serial Monitor dan terminal `mosquitto_sub`. Pastikan `pabrik/lab/stepper1/status` bernilai `online` dan `pabrik/lab/stepper1/state` bernilai `IDLE` (dengan `"homed":false`).

### D. Menyiapkan Node-RED dashboard

Pasang palette `node-red-dashboard`. Gunakan satu tab bernama **Pabrik** dan satu grup bernama **Stepper 1**. Pada konfigurasi `mqtt-broker`, isi alamat broker lokal serta tab **Security** dengan `USER_MQTT` dan `PASS_MQTT` yang sama.

| Node | Pengaturan utama | Keluaran/masukan |
|---|---|---|
| `mqtt in` | Topik `pabrik/lab/stepper1/state`, Output: `a parsed JSON object` | Cabangkan ke node `ui_text` Status dan Switch |
| `ui_text` | Label State; value `{{msg.payload.value}} (homed={{msg.payload.homed}})` | Menampilkan `IDLE`/`HOMING`/`RUN`/`ESTOP_LATCHED`/`LIMIT_FAULT` |
| `ui_text` | Label Switch NC; value `H={{msg.payload.home}} E={{msg.payload.end}} ES={{msg.payload.estop}}` | Memantau input limit dan e-stop |
| `mqtt in` | Topik `pabrik/lab/stepper1/telemetry`, Output: `a parsed JSON object` | Cabangkan ke `ui_text` Posisi & Kecepatan |
| `ui_text` | Label Posisi; value `{{msg.payload.position}} / {{msg.payload.target}} step` | Menampilkan posisi aktual dan target |
| `ui_text` | Label Kecepatan; value `{{msg.payload.speed_actual}} step/s (set {{msg.payload.speed_set}})` | Menampilkan kecepatan aktual |
| `mqtt in` | Topik `pabrik/lab/stepper1/alarm`, Output: `a parsed JSON object` | Ke `ui_text` Alarm (`{{msg.payload.value}}: {{msg.payload.message}} [aktif={{msg.payload.active}}]`) |
| `mqtt in` | Topik `pabrik/lab/stepper1/status`, Output: `a String` | Ke `ui_text` Koneksi (`online` / `offline` dari LWT) |
| `ui_numeric` | Posisi target `0–32000`, `msg.topic = "move"` | Ke node `function` pembentuk JSON `cmd` |
| `ui_slider` | Kecepatan `50–4000`, `msg.topic = "speed"` | Ke node `function` pembentuk JSON `cmd` |
| `ui_button` | Label `HOME`, payload `null`, `msg.topic = "home"` | Ke node `function` pembentuk JSON `cmd` |
| `ui_button` | Label `STOP`, payload `null`, `msg.topic = "stop"` | Ke node `function` pembentuk JSON `cmd` |
| `ui_button` | Label `RESET ALARM`, payload `null`, `msg.topic = "reset"` | Ke node `function` pembentuk JSON `cmd` |
| `function` | Membentuk JSON kontrak `cmd` (lihat skrip di bawah) | Ke satu node `mqtt out` topik `pabrik/lab/stepper1/cmd` (QoS 1, Retain `false`) |

Isi node `function` pembentuk JSON perintah menuju `pabrik/lab/stepper1/cmd`:

```javascript
const cmd = msg.topic;
const unitMap = { move: 'step', speed: 'step/s', home: 'action', stop: 'action', reset: 'action' };
msg.payload = JSON.stringify({
  ts_ms: Date.now(),
  cmd: cmd,
  value: (cmd === 'move' || cmd === 'speed') ? Number(msg.payload) : null,
  unit: unitMap[cmd] || 'action',
  quality: 'good'
});
return msg;
```

Beri warna berbeda untuk tombol `STOP`, tetapi jangan memberi label **E-Stop** pada tombol dashboard. Tombol layar tidak memutus VMOT. Deploy flow, lalu buka `/ui` pada alamat Node-RED.

### E. Menguji sistem

Anda juga dapat menguji perintah langsung dari terminal memakai `mosquitto_pub`:

```bash
# Contoh homing
mosquitto_pub -h 192.168.1.10 -u pabrik -P "PASSWORD_MQTT_ANDA" -q 1 \
  -t "pabrik/lab/stepper1/cmd" \
  -m '{"ts_ms":1766400000000,"cmd":"home","value":null,"unit":"action","quality":"good"}'

# Contoh gerak ke posisi 3200
mosquitto_pub -h 192.168.1.10 -u pabrik -P "PASSWORD_MQTT_ANDA" -q 1 \
  -t "pabrik/lab/stepper1/cmd" \
  -m '{"ts_ms":1766400001000,"cmd":"move","value":3200,"unit":"step","quality":"good"}'

# Contoh reset setelah alarm aman
mosquitto_pub -h 192.168.1.10 -u pabrik -P "PASSWORD_MQTT_ANDA" -q 1 \
  -t "pabrik/lab/stepper1/cmd" \
  -m '{"ts_ms":1766400002000,"cmd":"reset","value":null,"unit":"action","quality":"good"}'
```

Urutan pengujian:

1. Dalam keadaan tanpa beban, coba kirim `cmd: "move"` sebelum homing; pastikan perintah ditolak dan `alarm` melaporkan penolakan. Lalu tekan `HOME`. Sumbu bergerak cepat menuju home (`HOMING`), mundur sebentar, lalu mendekat perlahan. Setelah berhasil, posisi menjadi `0`, state `IDLE`, dan `homed: true`.
2. Kirim `cmd: "move"` dengan `value: 3200` dan amati satu putaran pada 1/16 microstep (state `RUN`, lalu kembali `IDLE`). Kirim kembali `value: 0`. Catat arah; jika arah perlu dibalik, tukar `move()` homing dan batas posisi bersama logika limit, jangan hanya menukar kabel saat berdaya.
3. Uji beberapa nilai `cmd: "speed"` (mis. `200` dan `1600`). Nilai berlaku sebagai langkah/s dan dapat diubah saat gerakan berjalan.
4. Uji `cmd: "stop"` pada kecepatan rendah. Motor melambat berdasarkan akselerasi, lalu EN dimatikan dan state kembali `IDLE`.
5. Saat motor bergerak panjang (mis. `0` ke `16000` dengan kecepatan `800`), hentikan Mosquitto sementara atau matikan Wi-Fi. Amati bahwa pulsa motor **tetap halus tanpa tersendat** sampai target tercapai; begitu berhenti di `IDLE`, hidupkan kembali broker/Wi-Fi dan pastikan ESP32 reconnect otomatis tanpa restart serta mengirim `status` `online`.
6. Uji limit akhir dengan gerakan positif yang sangat lambat dan ruang aman. Saat aktif, keluaran dimatikan, state terkunci `LIMIT_FAULT`, dan `alarm` aktif. Pastikan `cmd: "move"` ditolak. Kirim `cmd: "reset"` (state ke `IDLE`, `homed: false`), lalu kirim `cmd: "home"` yang bergerak negatif menjauhi limit akhir.
7. Tekan e-stop fisik pada gerakan lambat. Pastikan VMOT benar-benar terputus, motor kehilangan daya, state menjadi `ESTOP_LATCHED`, dan `alarm` `ESTOP` aktif. Lepaskan e-stop; catu dan motor tidak boleh aktif sebelum reset manual relai safety ditekan. Setelah reset manual ditekan, state harus **tetap `ESTOP_LATCHED`** sampai operator mengirim `cmd: "reset"` (state ke `IDLE`, `homed: false`), lalu `move` tetap ditolak sampai `cmd: "home"` (homing ulang) berhasil.
8. Dengan daya dimatikan, simulasikan kabel NC terputus. Nyalakan kembali dan pastikan kondisi tersebut terbaca aktif (fail-safe). Jangan menguji kegagalan kabel dengan mencabut kabel saat rangkaian berdaya.

## 7. Kode Program Lengkap

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
#include <AccelStepper.h>
#include <ArduinoJson.h>
#include <math.h>
#include <string.h>

const char* NAMA_WIFI = "NAMA_WIFI";
const char* PASSWORD_WIFI = "PASSWORD_WIFI";
const char* IP_BROKER = "192.168.1.10";
const uint16_t PORT_MQTT = 1883;
const char* USER_MQTT = "pabrik";
const char* PASS_MQTT = "ganti_password_anda";

// Kontrak topik bersama: pabrik/lab/stepper1/<jenis>
const char* TOPIK_CMD = "pabrik/lab/stepper1/cmd";
const char* TOPIK_STATE = "pabrik/lab/stepper1/state";
const char* TOPIK_TELEMETRY = "pabrik/lab/stepper1/telemetry";
const char* TOPIK_ALARM = "pabrik/lab/stepper1/alarm";
const char* TOPIK_STATUS = "pabrik/lab/stepper1/status";

// Pin ESP32 DevKit V1 (tidak memakai strapping/UART0/glitch boot)
const uint8_t PIN_STEP = 26;
const uint8_t PIN_DIR = 27;
const uint8_t PIN_EN = 25;
const uint8_t PIN_HOME_NC = 32;
const uint8_t PIN_END_NC = 33;
const uint8_t PIN_ESTOP_NC = 19;

const float AKSELERASI = 1600.0;
const float SPEED_HOMING_CEPAT = 800.0;
const float SPEED_HOMING_LAMBAT = 200.0;
const long LANGKAH_MUNDUR_HOME = 640;
const long PERJALANAN_HOMING = 200000;
const long POSISI_MAKS = 32000;
const unsigned long TIMEOUT_HOMING = 30000;

AccelStepper stepper(AccelStepper::DRIVER, PIN_STEP, PIN_DIR);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

enum StateMesin {
  STATE_IDLE,
  STATE_HOMING,
  STATE_RUN,
  STATE_ESTOP_LATCHED,
  STATE_LIMIT_FAULT
};

enum FaseHoming {
  FASE_NONE,
  FASE_FAST,
  FASE_BACKOFF,
  FASE_SLOW
};

StateMesin stateMesin = STATE_IDLE;
FaseHoming faseHoming = FASE_NONE;
bool sedangStop = false;
bool sudahHoming = false;
bool homeAktif = false;
bool endAktif = false;
bool estopAktif = false;
bool stateBerubah = true;
bool alarmTerkirim = true;

String kodeAlarmAktif = "";
String pesanAlarmAktif = "";
float speedPerintah = 1600.0;

unsigned long wifiCobaSebelumnya = 0;
unsigned long mqttCobaSebelumnya = 0;
unsigned long stateSebelumnya = 0;
unsigned long telemetrySebelumnya = 0;
unsigned long homingMulai = 0;
bool wifiPernahTerhubung = false;

void bacaInput() {
  // Semua input NC: LOW normal, HIGH aktif atau kabel putus.
  // Limit memakai pull-up eksternal 4,7 kΩ ke 3V3 dan kapasitor 100 nF ke GND.
  homeAktif = digitalRead(PIN_HOME_NC) == HIGH;
  endAktif = digitalRead(PIN_END_NC) == HIGH;
  estopAktif = digitalRead(PIN_ESTOP_NC) == HIGH;
}

const char* namaState() {
  switch (stateMesin) {
    case STATE_IDLE: return "IDLE";
    case STATE_HOMING: return "HOMING";
    case STATE_RUN: return "RUN";
    case STATE_ESTOP_LATCHED: return "ESTOP_LATCHED";
    case STATE_LIMIT_FAULT: return "LIMIT_FAULT";
  }
  return "IDLE";
}

const char* namaFase() {
  switch (faseHoming) {
    case FASE_NONE: return "none";
    case FASE_FAST: return "fast";
    case FASE_BACKOFF: return "backoff";
    case FASE_SLOW: return "slow";
  }
  return "none";
}

bool sedangFault() {
  return stateMesin == STATE_ESTOP_LATCHED || stateMesin == STATE_LIMIT_FAULT;
}

bool motorSedangAktif() {
  return stateMesin == STATE_RUN ||
         stateMesin == STATE_HOMING ||
         stepper.distanceToGo() != 0;
}

void kirimAlarm(const char* kode, bool aktif, const char* pesan, bool retained) {
  if (!mqtt.connected()) return;

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["value"] = kode;
  doc["unit"] = "alarm";
  doc["quality"] = aktif ? "fault" : "good";
  doc["active"] = aktif;
  doc["message"] = pesan;

  char buf[320];
  size_t n = serializeJson(doc, buf, sizeof(buf));
  if (n > 0 && n < sizeof(buf)) {
    mqtt.publish(TOPIK_ALARM, buf, retained);
  }
}

void publikasikanState() {
  if (!mqtt.connected()) return;

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["value"] = namaState();
  doc["unit"] = "state";
  doc["quality"] = sedangFault() ? "fault" : "good";
  doc["homed"] = sudahHoming;
  doc["phase"] = namaFase();
  doc["home"] = homeAktif;
  doc["end"] = endAktif;
  doc["estop"] = estopAktif;
  doc["target"] = stepper.targetPosition();
  doc["speed_set"] = roundf(speedPerintah);

  char buf[384];
  size_t n = serializeJson(doc, buf, sizeof(buf));
  if (n > 0 && n < sizeof(buf)) {
    mqtt.publish(TOPIK_STATE, buf, true);
  }
  stateBerubah = false;
}

void publikasikanTelemetry() {
  if (!mqtt.connected()) return;

  JsonDocument doc;
  doc["ts_ms"] = millis();
  doc["position"] = stepper.currentPosition();
  doc["target"] = stepper.targetPosition();
  doc["speed_actual"] = roundf(stepper.speed() * 10.0f) / 10.0f;
  doc["speed_set"] = roundf(speedPerintah);
  doc["unit"] = "step";
  doc["quality"] = sedangFault() ? "fault" : "good";

  char buf[256];
  size_t n = serializeJson(doc, buf, sizeof(buf));
  if (n > 0 && n < sizeof(buf)) {
    mqtt.publish(TOPIK_TELEMETRY, buf, false);
  }
}

void tolakPerintah(const char* pesan) {
  Serial.print("Perintah ditolak: ");
  Serial.println(pesan);
  // Tidak retained agar tidak menimpa alarm keselamatan yang sedang terkunci.
  kirimAlarm("CMD_REJECTED", false, pesan, false);
}

void kunciFault(StateMesin stateBaru, const char* kode, const char* pesan) {
  if (stateMesin == stateBaru && kodeAlarmAktif == kode) return;

  stateMesin = stateBaru;
  faseHoming = FASE_NONE;
  sedangStop = false;
  sudahHoming = false;
  kodeAlarmAktif = kode;
  pesanAlarmAktif = pesan;

  stepper.setCurrentPosition(stepper.currentPosition());
  stepper.disableOutputs();

  Serial.print("ALARM [");
  Serial.print(kode);
  Serial.print("]: ");
  Serial.println(pesan);

  if (mqtt.connected()) {
    kirimAlarm(kode, true, pesan, true);
    alarmTerkirim = true;
  } else {
    alarmTerkirim = false;
  }
  stateBerubah = true;
}

void periksaKeselamatan() {
  // E-stop NC selalu prioritas tertinggi dan mengunci ESTOP_LATCHED.
  if (estopAktif) {
    kunciFault(STATE_ESTOP_LATCHED, "ESTOP", "E-stop aktif atau kabel NC putus");
    return;
  }

  // Gerak positif menuju limit akhir mengunci LIMIT_FAULT.
  // Homing (gerak negatif) tetap diizinkan setelah reset untuk menjauh dari limit akhir.
  if (endAktif && stepper.speed() > 1.0f) {
    kunciFault(STATE_LIMIT_FAULT, "LIMIT_END", "Limit akhir aktif saat gerak positif");
    return;
  }

  if (stateMesin != STATE_HOMING && homeAktif && stepper.speed() < -1.0f) {
    kunciFault(STATE_LIMIT_FAULT, "LIMIT_HOME", "Limit home aktif di luar homing");
  }
}

void perintahReset() {
  if (estopAktif) {
    tolakPerintah("E-stop fisik masih aktif atau relai safety belum direset manual");
    return;
  }
  if (stateMesin == STATE_RUN || stateMesin == STATE_HOMING) {
    tolakPerintah("Hentikan motor dahulu sebelum reset");
    return;
  }
  if (!sedangFault()) {
    stateBerubah = true;
    return;
  }

  String kodeLama = kodeAlarmAktif;
  stateMesin = STATE_IDLE;
  faseHoming = FASE_NONE;
  sedangStop = false;
  sudahHoming = false;  // Homing ulang wajib sebelum perintah move
  kodeAlarmAktif = "";
  pesanAlarmAktif = "";
  alarmTerkirim = true;
  stepper.disableOutputs();

  Serial.println("Alarm direset ke IDLE. Lakukan homing ulang sebelum move.");
  kirimAlarm(kodeLama.c_str(), false, "Alarm direset, wajib homing ulang", true);
  stateBerubah = true;
}

void mulaiHoming() {
  if (estopAktif || stateMesin == STATE_ESTOP_LATCHED) {
    tolakPerintah("Lepas e-stop, tekan reset manual relai safety, lalu kirim cmd reset");
    return;
  }
  if (stateMesin == STATE_LIMIT_FAULT) {
    tolakPerintah("Kirim cmd reset dahulu sebelum homing ulang");
    return;
  }
  if (stateMesin == STATE_HOMING) {
    tolakPerintah("Homing sedang berjalan");
    return;
  }

  sudahHoming = false;
  sedangStop = false;
  homingMulai = millis();
  stateMesin = STATE_HOMING;
  stepper.enableOutputs();
  stepper.setAcceleration(AKSELERASI);

  if (homeAktif) {
    faseHoming = FASE_BACKOFF;
    stepper.setMaxSpeed(SPEED_HOMING_LAMBAT);
    stepper.move(LANGKAH_MUNDUR_HOME);
  } else {
    faseHoming = FASE_FAST;
    stepper.setMaxSpeed(SPEED_HOMING_CEPAT);
    stepper.move(-PERJALANAN_HOMING);
  }
  stateBerubah = true;
}

void prosesHoming() {
  if (stateMesin != STATE_HOMING) return;

  if (millis() - homingMulai >= TIMEOUT_HOMING) {
    kunciFault(STATE_LIMIT_FAULT, "HOMING_TIMEOUT", "Timeout homing 30 detik terlewati");
    return;
  }

  if (faseHoming == FASE_FAST && homeAktif) {
    faseHoming = FASE_BACKOFF;
    stepper.setMaxSpeed(SPEED_HOMING_LAMBAT);
    stepper.move(LANGKAH_MUNDUR_HOME);
    stateBerubah = true;
  } else if (faseHoming == FASE_BACKOFF && stepper.distanceToGo() == 0) {
    if (homeAktif) {
      kunciFault(STATE_LIMIT_FAULT, "HOME_STUCK", "Switch home tidak terlepas saat mundur");
      return;
    }
    faseHoming = FASE_SLOW;
    stepper.setMaxSpeed(SPEED_HOMING_LAMBAT);
    stepper.move(-PERJALANAN_HOMING);
    stateBerubah = true;
  } else if (faseHoming == FASE_SLOW && homeAktif) {
    if (endAktif) {
      kunciFault(STATE_LIMIT_FAULT, "LIMIT_END_STUCK", "Limit akhir masih aktif saat home tercapai");
      return;
    }
    stepper.setCurrentPosition(0);
    stepper.setMaxSpeed(speedPerintah);
    sudahHoming = true;
    faseHoming = FASE_NONE;
    stateMesin = STATE_IDLE;
    Serial.println("Homing selesai. Posisi = 0, state = IDLE.");
    stateBerubah = true;
  }
}

void perintahMove(long posisi) {
  if (sedangFault() || estopAktif) {
    tolakPerintah("Selesaikan kondisi fault, kirim reset, lalu homing ulang");
    return;
  }
  if (!sudahHoming) {
    tolakPerintah("Wajib homing dahulu sebelum perintah move");
    return;
  }
  if ((stateMesin != STATE_IDLE && stateMesin != STATE_RUN) || sedangStop) {
    tolakPerintah("Mesin sedang sibuk atau berhenti");
    return;
  }
  if (posisi < 0 || posisi > POSISI_MAKS) {
    tolakPerintah("Posisi target di luar rentang 0 sampai POSISI_MAKS");
    return;
  }

  stepper.enableOutputs();
  stepper.setMaxSpeed(speedPerintah);
  stepper.moveTo(posisi);
  stateMesin = STATE_RUN;
  stateBerubah = true;
}

void perintahSpeed(float speed) {
  if (!isfinite(speed) || speed < 50.0f || speed > 4000.0f) {
    tolakPerintah("Kecepatan harus 50 sampai 4000 langkah/s");
    return;
  }
  speedPerintah = speed;
  if (stateMesin == STATE_RUN && !sedangStop) {
    stepper.setMaxSpeed(speedPerintah);
  }
  stateBerubah = true;
}

void perintahStop() {
  if (estopAktif) {
    kunciFault(STATE_ESTOP_LATCHED, "ESTOP", "E-stop aktif atau kabel NC putus");
    return;
  }
  if (sedangFault()) return;

  // Stop operasional melambat terkendali. E-stop hardware tetap
  // merupakan penghentian darurat yang memutus daya VMOT.
  if (stateMesin == STATE_HOMING) {
    faseHoming = FASE_NONE;
    sudahHoming = false;
    stateMesin = STATE_RUN;
  }
  if (stateMesin == STATE_RUN) {
    stepper.stop();
    sedangStop = true;
    stateBerubah = true;
  } else {
    stepper.disableOutputs();
    stateBerubah = true;
  }
}

void callbackMqtt(char* topik, byte* payload, unsigned int panjang) {
  if (strcmp(topik, TOPIK_CMD) != 0) return;

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, reinterpret_cast<const char*>(payload), panjang);
  if (err) {
    tolakPerintah("Payload JSON cmd tidak valid");
    return;
  }

  const char* cmd = doc["cmd"] | "";
  Serial.print("MQTT cmd = ");
  Serial.println(cmd);

  if (strcmp(cmd, "stop") == 0) {
    perintahStop();
  } else if (strcmp(cmd, "reset") == 0) {
    perintahReset();
  } else if (strcmp(cmd, "home") == 0) {
    mulaiHoming();
  } else if (strcmp(cmd, "move") == 0) {
    if (doc["value"].is<long>()) {
      perintahMove(doc["value"].as<long>());
    } else {
      tolakPerintah("Field value untuk move harus bilangan bulat");
    }
  } else if (strcmp(cmd, "speed") == 0) {
    if (doc["value"].is<float>()) {
      perintahSpeed(doc["value"].as<float>());
    } else {
      tolakPerintah("Field value untuk speed harus angka");
    }
  } else {
    tolakPerintah("Perintah cmd tidak dikenal (gunakan move/speed/home/stop/reset)");
  }
}

void kelolaWiFi(unsigned long sekarang) {
  if (WiFi.status() == WL_CONNECTED) {
    if (!wifiPernahTerhubung) {
      wifiPernahTerhubung = true;
      Serial.print("Wi-Fi terhubung, IP: ");
      Serial.println(WiFi.localIP());
    }
    return;
  }

  wifiPernahTerhubung = false;
  if (sekarang - wifiCobaSebelumnya >= 5000) {
    wifiCobaSebelumnya = sekarang;
    Serial.println("Mencoba menghubungkan Wi-Fi...");
    WiFi.disconnect();
    WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);
  }
}

void kelolaMqtt(unsigned long sekarang) {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (sekarang - mqttCobaSebelumnya < 5000) return;

  mqttCobaSebelumnya = sekarang;
  String id = "esp32-stepper1-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("Mencoba MQTT... ");

  // Autentikasi wajib + LWT retained QoS 1 pada topik status.
  if (mqtt.connect(id.c_str(), USER_MQTT, PASS_MQTT, TOPIK_STATUS, 1, true, "offline")) {
    Serial.println("terhubung.");
    mqtt.publish(TOPIK_STATUS, "online", true);
    mqtt.subscribe(TOPIK_CMD, 1);
    if (sedangFault() && !alarmTerkirim) {
      kirimAlarm(kodeAlarmAktif.c_str(), true, pesanAlarmAktif.c_str(), true);
      alarmTerkirim = true;
    }
    stateBerubah = true;
  } else {
    Serial.print("gagal, rc=");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);

  // Limit memakai pull-up eksternal 4,7 kΩ ke 3V3 dan 100 nF ke GND.
  pinMode(PIN_HOME_NC, INPUT);
  pinMode(PIN_END_NC, INPUT);
  pinMode(PIN_ESTOP_NC, INPUT_PULLUP);
  pinMode(PIN_EN, OUTPUT);
  digitalWrite(PIN_EN, HIGH);  // EN aktif LOW: HIGH = driver mati saat boot

  stepper.setEnablePin(PIN_EN);
  // enableInvert = true agar enableOutputs() -> LOW dan disableOutputs() -> HIGH.
  stepper.setPinsInverted(false, false, true);
  stepper.disableOutputs();
  stepper.setAcceleration(AKSELERASI);
  stepper.setMaxSpeed(speedPerintah);

  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(NAMA_WIFI, PASSWORD_WIFI);

  mqtt.setServer(IP_BROKER, PORT_MQTT);
  // Batasi timeout soket PubSubClient ke 2 detik (bawaan 15 s) agar reconnect tidak menggantung lama.
  mqtt.setSocketTimeout(2);
  mqtt.setCallback(callbackMqtt);
  mqtt.setBufferSize(512);

  bacaInput();
  if (estopAktif) {
    kunciFault(STATE_ESTOP_LATCHED, "ESTOP", "E-stop aktif atau kabel NC putus saat boot");
  }
  Serial.println("Sistem siap. Homing wajib sebelum perintah move.");
}

void loop() {
  unsigned long sekarang = millis();

  bacaInput();
  periksaKeselamatan();
  prosesHoming();

  if (!sedangFault()) {
    stepper.run();
  }

  if (stateMesin == STATE_RUN && stepper.distanceToGo() == 0) {
    if (sedangStop) {
      stepper.disableOutputs();
      sedangStop = false;
    }
    stateMesin = STATE_IDLE;
    stateBerubah = true;
  }

  // Reconnect Wi-Fi/MQTT hanya saat motor diam agar tidak memblokir pulsa stepper.
  if (!motorSedangAktif()) {
    kelolaWiFi(sekarang);
    kelolaMqtt(sekarang);
  }
  if (mqtt.connected()) {
    mqtt.loop();
  }

  if (mqtt.connected() &&
      (stateBerubah || sekarang - stateSebelumnya >= 1000)) {
    stateSebelumnya = sekarang;
    publikasikanState();
  }

  unsigned long intervalTelemetry = motorSedangAktif() ? 500 : 1000;
  if (mqtt.connected() && (sekarang - telemetrySebelumnya >= intervalTelemetry)) {
    telemetrySebelumnya = sekarang;
    publikasikanTelemetry();
  }
}
```

### Cara kerja program

1. Saat boot, `PIN_EN` langsung dibuat `HIGH` dan `stepper.setPinsInverted(false, false, true)` mengonfigurasi polaritas aktif-LOW untuk A4988/TMC2208 sehingga `disableOutputs()` mengeluarkan `HIGH` (driver mati) dan `enableOutputs()` mengeluarkan `LOW` (driver aktif). Jika e-stop aktif saat boot, state langsung terkunci `ESTOP_LATCHED`.
2. Homing terdiri dari tiga fase (`fast`, `backoff`, `slow`) di dalam state `HOMING`. Timeout 30 detik mencegah motor terus mencari switch yang rusak dan memicu `LIMIT_FAULT`.
3. `stepper.run()` dipanggil berulang tanpa `delay()`. Fungsi ini menghasilkan pulsa berdasarkan target, kecepatan, dan akselerasi.
4. Input e-stop dan limit diperiksa pada setiap iterasi loop. E-stop mengunci `ESTOP_LATCHED`, sedangkan pelanggaran limit mengunci `LIMIT_FAULT`, keduanya segera mematikan driver (`EN = HIGH`) dan mempublish alarm retained. Setelah e-stop, operator harus melepas e-stop, memeriksa area, menekan **reset manual** relai safety, mengirim `cmd: "reset"` (ke `IDLE`, `homed: false`), lalu mengirim `cmd: "home"` (homing ulang) sebelum perintah `move` diterima kembali.
5. Seluruh perintah masuk melalui satu topik `pabrik/lab/stepper1/cmd` dalam format JSON yang diurai dengan `ArduinoJson` v7. Perintah `stop` memakai `stepper.stop()` untuk melambat terkendali lalu mematikan EN—berbeda dari e-stop hardware yang langsung memutus VMOT.
6. Reconnect Wi-Fi dan MQTT memakai autentikasi (`USER_MQTT`/`PASS_MQTT`), LWT retained `offline` (`willQos = 1`) pada `pabrik/lab/stepper1/status`, serta timeout soket **2 detik** (`mqtt.setSocketTimeout(2)`). Upaya reconnect hanya dijalankan ketika motor diam (`!motorSedangAktif()`) sehingga pulsa stepper saat `RUN` atau `HOMING` tidak pernah terblokir.
7. State JSON (`pabrik/lab/stepper1/state`, retained) dikirim tiap 1 detik atau segera saat berubah; telemetry posisi & kecepatan (`pabrik/lab/stepper1/telemetry`) dikirim tiap 500 ms saat bergerak dan 1 detik saat diam.

## 8. Tabel Pengamatan

| No | Pengujian | Hasil yang diharapkan | Hasil pengamatan |
|---:|---|---|---|
| 1 | Boot sebelum homing | State `IDLE` (`homed: false`), `status` = `online`, perintah `move` ditolak |  |
| 2 | Kirim `cmd: "home"` | State `HOMING` (cepat → mundur → lambat), lalu `IDLE`, `position: 0`, `homed: true` |  |
| 3 | Kirim `cmd: "move"` `3200` lalu `0` | State `RUN` satu putaran lalu `IDLE`, kembali ke `0` |  |
| 4 | Kirim `cmd: "speed"` `200` dan `1600` | Perbedaan kecepatan terlihat pada motor & `telemetry` tanpa langkah hilang |  |
| 5 | Kirim `cmd: "stop"` saat gerak | Melambat terkendali, EN nonaktif, kembali ke `IDLE` |  |
| 6 | Limit akhir saat gerak positif | State terkunci `LIMIT_FAULT`, `alarm` aktif, driver nonaktif; pulih setelah `reset` + `home` |  |
| 7 | E-stop ditekan saat gerak | VMOT terputus, state `ESTOP_LATCHED`, `alarm` `ESTOP` aktif |  |
| 8 | E-stop dilepas, lalu reset manual relai safety | Catu pulih hanya setelah reset manual; state tetap `ESTOP_LATCHED` sampai `cmd: "reset"` lalu wajib `cmd: "home"` |  |
| 9 | Broker/Wi-Fi diputus saat motor bergerak | Pulsa motor tetap halus hingga berhenti; begitu diam, reconnect otomatis & `status` kembali `online` |  |
| 10 | Salah satu kabel NC disimulasikan putus tanpa daya | Input terbaca `true` (aktif/fail-safe) pada topik `state` |  |

Vref terukur: ................ V. Nilai Rs: ................ Ω. Arus motor yang dipilih: ................ A.

Alamat IP broker: ............................... Topik utama: `pabrik/lab/stepper1/...` Suhu driver setelah 10 menit: ................ °C.

## 9. Pertanyaan

1. Mengapa NEMA17 tidak cukup untuk menentukan nilai Vref?
2. Hitung Vref A4988 untuk Itrip 0,5 A jika Rs 0,10 Ω.
3. Mengapa microstepping 1/16 tidak otomatis membuat akurasi mekanis 16 kali lebih baik?
4. Jelaskan perbedaan fungsi pin EN, perintah `cmd: "stop"` MQTT, dan kontak daya e-stop hardwired.
5. Mengapa limit NC memakai pull-up eksternal 4,7 kΩ dan kapasitor 100 nF? Jelaskan fungsi masing-masing komponen.
6. Mengapa setelah `LIMIT_FAULT` pada limit akhir lalu `cmd: "reset"`, perintah `cmd: "home"` tetap aman dan diperbolehkan bergerak?
7. Apa fungsi Last Will `offline` (`willQos = 1`, retained) pada topik `pabrik/lab/stepper1/status`?
8. Mengapa perintah `cmd: "move"` tetap ditolak sebelum homing dan setelah `cmd: "reset"` dari `ESTOP_LATCHED`?
9. Mengapa upaya reconnect Wi-Fi/MQTT ditunda selama motor sedang bergerak, dan apa guna `mqtt.setSocketTimeout(2)`?

## 10. Tantangan Level Raja

1. **Konversi satuan:** Tambahkan pitch leadscrew dalam mm/putaran, lalu dukung perintah posisi dalam mm tanpa menghilangkan batas langkah. Kirim posisi dalam mm dan langkah pada `pabrik/lab/stepper1/telemetry`.
2. **Dua mesin:** Jalankan dua ESP32 dengan prefix topik `pabrik/lab/stepper1/...` dan `pabrik/lab/stepper2/...` mengikuti kontrak `pabrik/<area>/<perangkat>/<jenis>` tanpa tabrakan client ID dan dengan akun broker terpisah.
3. **Uji kegagalan terukur:** Buat checklist dan video pengujian untuk broker mati saat gerak, Wi-Fi mati, home tidak terlepas, timeout homing, limit akhir, serta e-stop. Catat waktu reconnect dan kondisi motor pada setiap kejadian.
4. **Validasi mekanis:** Ukur repeatability homing sebanyak sepuluh kali menggunakan dial indicator. Bandingkan kecepatan homing cepat dan lambat, lalu jelaskan hasilnya.
5. **Safety yang lebih nyata:** Rancang diagram kontaktor dengan safety relay dan dua kanal e-stop untuk mesin sumbu vertikal. Jelaskan bagaimana rem mekanis bekerja saat daya hilang.
6. **Integrasi Capstone Mini-SCADA:** Sinkronkan `ts_ms` dengan NTP (epoch Unix ms) lalu sambungkan topik `pabrik/lab/stepper1/{state,telemetry,alarm}` ke Telegraf + InfluxDB 2 + Grafana dari folder `capstone-mini-scada/`.

## 11. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan dan hasil pengamatan, terutama hubungan antara kontrol MQTT terstruktur (`pabrik/lab/stepper1/...`), non-blocking stepper, dan keselamatan lokal.

................................................................................

................................................................................

................................................................................

## 12. Troubleshooting

| Masalah | Penyebab yang mungkin | Solusi |
|---|---|---|
| Motor hanya bergetar | Pasangan belitan salah atau arus terlalu kecil | Matikan daya, periksa dua pasang belitan dan pengaturan Vref |
| Motor tidak bergerak walau state `RUN` | Polaritas pin EN terbalik (`setPinsInverted`) atau VMOT belum masuk | Pastikan `stepper.setPinsInverted(false, false, true)` untuk EN aktif LOW dan cek tegangan +12 V di VMOT |
| Driver segera panas | Vref terlalu tinggi atau pendinginan kurang | Matikan daya, hitung ulang Vref dan pasang heatsink/ventilasi |
| Motor kehilangan langkah | Akselerasi/speed terlalu tinggi atau beban besar | Turunkan speed dan akselerasi, periksa mekanik serta arus |
| Homing tidak selesai (`LIMIT_FAULT`) | Arah salah, switch longgar, atau home tidak terlepas | Periksa arah, field `home`/`end` pada `state` JSON, kabel NC, dan timeout |
| Selalu membaca switch aktif | Saklar NO, kabel putus, atau pull-up eksternal belum terpasang | Gunakan kontak NC, periksa kontinuitas tanpa daya, dan pasang 4,7 kΩ ke 3V3 |
| Pembacaan limit sering berubah karena derau | Filter 100 nF belum terpasang atau kabel sinyal berdekatan dengan kabel motor | Pasang 100 nF dekat GPIO–GND dan rapikan jalur kabel |
| State terkunci `LIMIT_FAULT` atau `ESTOP_LATCHED` | Fitur keselamatan bekerja dan sengaja dikunci | Pastikan area aman (tekan reset manual relai safety jika e-stop), kirim `cmd: "reset"`, lalu `cmd: "home"` |
| E-stop hanya mengubah dashboard | Relai safety atau kontak daya VMOT belum terpasang benar | Matikan sistem, perbaiki pemutusan +12 V hardwired sebelum menguji lagi |
| E-stop sudah dilepas tetapi catu belum pulih | Relai safety menunggu reset manual atau ada kanal yang belum tertutup | Periksa kedua kanal NC, pastikan area aman, lalu tekan reset manual |
| ESP32 ikut mati saat e-stop | ESP32 dicatu dari jalur yang diputus | Pisahkan catu logika/USB dari pemutusan VMOT sesuai rancangan |
| MQTT gagal dengan `rc=5` (not authorized) | `USER_MQTT` atau `PASS_MQTT` tidak cocok dengan file `passwd` Mosquitto | Samakan kredensial di kode, Node-RED, dan `mosquitto_passwd` |
| MQTT gagal dengan `rc=-2` | IP broker, Wi-Fi, port 1883, atau firewall salah | Cocokkan IP lokal, gunakan Wi-Fi 2,4 GHz, dan izinkan port 1883 di jaringan privat |
| Perintah dari dashboard diabaikan | Format JSON `cmd` salah atau belum homing | Pantau topik `pabrik/lab/stepper1/alarm` dan `state` via `mosquitto_sub` untuk melihat alasan penolakan |
| Gerakan tersendat saat jaringan terganggu | Kode diubah sehingga `kelolaMqtt()` dipanggil saat motor bergerak | Pertahankan penjagaan `if (!motorSedangAktif())` serta `setSocketTimeout(2)` dan panggil `stepper.run()` tiap loop |
| Gagal kompilasi `JsonDocument` | Versi pustaka ArduinoJson terlalu lama (v6) | Pasang **ArduinoJson versi 7.2.0** melalui Library Manager |
| Posisi tidak sesuai putaran | Microstepping tidak sesuai asumsi | Periksa MS1–MS3 A4988 dan hitung kembali 3.200 pulsa/putaran |

## 13. Sumber

1. Allegro MicroSystems, **A4988 DMOS Microstepping Driver with Translator**, datasheet: https://www.allegromicro.com/-/media/files/datasheets/a4988-datasheet.pdf
2. Mike McCauley, **AccelStepper Class Reference**: https://www.airspayce.com/mikem/arduino/AccelStepper/classAccelStepper.html
3. Nick O'Leary, **PubSubClient API Documentation**: https://pubsubclient.knolleary.net/api
4. Benoit Blanchon, **ArduinoJson v7 API Reference**: https://arduinojson.org/v7/api/
5. Espressif Systems, **Arduino ESP32 Wi-Fi API**: https://docs.espressif.com/projects/arduino-esp32/en/latest/api/wifi.html
6. Analog Devices, **TMC2208/TMC2224 Datasheet**: https://www.analog.com/media/en/technical-documentation/data-sheets/tmc2208_datasheet_rev1_18.pdf
