# 02 · Perangkat Keras IoT

## Ringkasan

Perangkat keras IoT mengubah kondisi fisik menjadi data, memproses data tersebut, lalu menggerakkan peralatan atau mengirimkannya ke sistem lain. Pusatnya dapat berupa mikrokontroler (*microcontroller unit*/MCU), *system on chip* (SoC), atau komputer papan tunggal (*single-board computer*/SBC), dengan pilihan yang ditentukan oleh kebutuhan komputasi, konektivitas, daya, biaya, dan lingkungan kerja. Sensor dan aktuator memerlukan antarmuka listrik yang sesuai, sedangkan catu daya, PCB, dan enclosure menentukan keandalan di luar meja praktik. Karena itu, perancangan perangkat IoT perlu dinilai sebagai satu sistem, bukan sekadar memilih papan pengembangan yang sedang populer.

## 1. MCU, SoC, modul, dan papan pengembangan

MCU memadukan prosesor, memori, pengatur waktu, serta antarmuka masukan/keluaran dalam satu chip. MCU cocok untuk pembacaan sensor, kendali, dan operasi berbaterai. SoC memiliki pengertian yang lebih luas: beberapa fungsi sistem dipadukan dalam satu chip. ESP32, misalnya, merupakan SoC yang berisi MCU beserta radio nirkabel. Pada SBC, SoC umumnya menjalankan Linux dan menggunakan RAM serta penyimpanan eksternal.

Sebuah **chip**, **modul**, dan **papan pengembangan** tidak sama. Modul biasanya memuat chip, memori flash, rangkaian osilator, dan antena atau konektor antena; sebagian modul juga memiliki sertifikasi radio. Papan pengembangan seperti NodeMCU, ESP32 DevKit, atau Raspberry Pi Pico menambahkan regulator, USB, tombol, dan header agar mudah dipakai. Untuk produk akhir, modul sering lebih praktis daripada merancang rangkaian radio dari chip mentah.

### 1.1 Keluarga ESP8266 dan ESP32

Keluarga Espressif populer karena radio terintegrasi dan dokumentasi yang luas. Tabel berikut memakai spesifikasi chip; flash modul dapat berbeda.

| Perangkat | Prosesor dan konektivitas utama | Karakter serta penggunaan yang sesuai |
|---|---|---|
| ESP8266EX | Satu inti Tensilica 32-bit hingga 160 MHz; Wi-Fi 2,4 GHz 802.11 b/g/n | Pilihan lama untuk node Wi-Fi sederhana; memori dan fitur keamanan lebih terbatas daripada ESP32. |
| ESP32 klasik | Hingga dua inti Xtensa LX6 240 MHz; Wi-Fi 2,4 GHz, Bluetooth Classic, dan BLE | Serbaguna untuk sensor, kendali, audio sederhana, dan gateway kecil. |
| ESP32-C3 | Satu inti RISC-V 32-bit hingga 160 MHz; Wi-Fi 2,4 GHz dan Bluetooth 5 LE | Node Wi-Fi/BLE berbiaya rendah dengan arsitektur RISC-V. |
| ESP32-S3 | Dua inti Xtensa LX7 hingga 240 MHz; Wi-Fi 2,4 GHz dan Bluetooth 5 LE | Percepatan AI dan USB OTG; tanpa Bluetooth Classic. |
| ESP32-C6 | RISC-V; Wi-Fi 6 2,4 GHz, Bluetooth 5 LE, dan IEEE 802.15.4 | Wi-Fi hemat daya serta perangkat Thread/Zigbee. |

Nilai frekuensi di atas mengikuti varian dan bersifat tipikal. Wi-Fi 2,4 GHz bukan dukungan 5 GHz. Konsumsi pengiriman data jauh lebih besar daripada *deep sleep* dan harus diukur pada papan nyata.

### 1.2 STM32 dan nRF52

STM32 mencakup MCU Arm Cortex-M beragam. STM32L/U berdaya rendah, STM32F/G4 untuk kendali, dan STM32H untuk komputasi tinggi. STM32WB/WBA memiliki radio 2,4 GHz (BLE/IEEE 802.15.4), sedangkan STM32WL memiliki radio sub-GHz/LoRa terintegrasi. Varian STM32 lain tanpa radio; Wi-Fi memerlukan modul atau koprosesor eksternal. Papan Nucleo dan SWD mendukung evaluasi perangkat keras.

Keluarga nRF52 berfokus pada nirkabel berdaya rendah. nRF52832 memakai Cortex-M4 64 MHz untuk BLE; nRF52840 menyediakan 1 MB flash, 256 KB RAM, USB, serta radio IEEE 802.15.4 untuk Thread/Zigbee. Konsumsi aktual ditentukan interval koneksi, daya pancar, sensor, dan regulator, bukan hanya angka arus tidur.

### 1.3 RP2040, RP2350, dan Arduino

RP2040 memiliki dua inti Cortex-M0+ nominal 133 MHz dan resmi didukung hingga 200 MHz sejak Pico SDK 2.1.1, SRAM 264 KB, USB, dan blok *Programmable I/O* (PIO) untuk antarmuka digital berpewaktuan ketat. Flash bersifat eksternal dan chip tidak memiliki radio; Wi-Fi/Bluetooth pada Pico W berasal dari chip tambahan. RP2350 meningkatkan SRAM menjadi 520 KB dan kecepatan tipikal hingga 150 MHz, dengan pilihan inti Cortex-M33 atau RISC-V Hazard3 serta fitur keamanan tambahan. Pico 2 W juga memakai chip radio terpisah.

Arduino adalah ekosistem papan dan format ekspansi, bukan satu jenis MCU. UNO R3 menggunakan ATmega328P 16 MHz, SRAM 2 KB, flash 32 KB, dan logika 5 V. UNO R4 Minima/WiFi memakai Renesas RA4M1 Cortex-M4 48 MHz, SRAM 32 KB, dan flash 256 KB; versi WiFi menambahkan modul ESP32-S3. Kompatibilitas pin tidak otomatis berarti kompatibilitas tegangan, arus, atau pewaktuan.

### 1.4 Raspberry Pi sebagai SBC

Raspberry Pi adalah SBC Linux dengan filesystem, jaringan, USB, dan pilihan bahasa pemrograman. Raspberry Pi 5 memakai BCM2712 empat inti Cortex-A76 64-bit 2,4 GHz dengan beberapa pilihan RAM. Perangkat ini sesuai untuk gateway, Node-RED, broker MQTT lokal, basis data kecil, visi komputer, atau agregasi sensor.

SBC memerlukan daya dan waktu boot lebih besar daripada MCU. Kartu microSD dapat aus atau korupsi saat listrik terputus; kurangi penulisan log dan rancang pemadaman aman. Raspberry Pi 5 direkomendasikan memakai catu USB-C 5 V/5 A berkualitas, dengan kebutuhan nyata bergantung pada beban dan USB. GPIO-nya memakai logika 3,3 V dan tidak tahan 5 V.

Kombinasi keduanya sering ideal: MCU menangani I/O dan penyakelaran presisi, sedangkan SBC mengolah data dan menyediakan layanan jaringan.

## 2. Antarmuka level papan

Antarmuka papan menghubungkan MCU atau SBC dengan komponen lain. Selain pinout, periksa tegangan absolut maksimum, arus, arah sinyal, dan kebutuhan ground bersama pada datasheet.

| Antarmuka | Fungsi dan hal yang perlu diperiksa |
|---|---|
| GPIO | Masukan/keluaran digital. Gunakan pull-up/pull-down agar masukan tidak mengambang; patuhi batas arus per pin dan total chip. |
| ADC | Mengubah tegangan analog menjadi angka. Resolusi bit bukan jaminan akurasi; perhatikan tegangan referensi, rentang masukan, impedansi sumber, derau, dan waktu cuplik. |
| DAC | Menghasilkan tegangan analog dan hanya tersedia pada varian tertentu. Keluarannya mungkin memerlukan buffer; PWM yang difilter bukan pengganti setara untuk semua beban. |
| PWM | Pulsa digital dengan duty cycle variabel untuk daya rata-rata, servo, atau driver. Pilih frekuensi dan resolusi sesuai beban; jangan menghubungkan beban berdaya langsung ke pin. |
| I²C | Bus dua kawat dengan pull-up, alamat perangkat, dan jalur open-drain. Kecepatan 100 atau 400 kbit/s adalah nilai tipikal; kapasitansi kabel dan konflik alamat membatasi desain. |
| SPI | Bus cepat dengan SCK, COPI/CIPO, dan chip-select. Periksa mode clock serta urutan bit; 1–10 Mbit/s adalah rentang tipikal pada modul sensor, bergantung pada perangkat dan kabel. |
| UART | Komunikasi asinkron TX/RX yang disilangkan dengan ground bersama. Samakan baud dan level logika; UART TTL bukan port RS-232 yang memakai tegangan berbeda. |
| 1-Wire | Satu jalur data selain ground, biasanya dengan pull-up. Mendukung identitas unik dan kabel sederhana; mode catu parasit harus didukung perangkat serta memenuhi kebutuhan arusnya. |
| CAN | Bus diferensial CANH/CANL melalui transceiver, bukan langsung dari GPIO. Classical CAN umumnya memakai 125 kbit/s–1 Mbit/s, tipikal; pasang terminasi 120 Ω di kedua ujung bus. CAN FD memerlukan pengendali dan transceiver yang sesuai. |

### 2.1 Pergeseran level 3,3 V dan 5 V

Pin 3,3 V seperti pada ESP32 dan Raspberry Pi tidak selalu tahan 5 V. Pembagi resistor dapat menurunkan sinyal 5 V ke 3,3 V untuk satu arah, sedangkan keluaran 3,3 V harus diperiksa apakah telah melewati ambang tinggi masukan 5 V. Gunakan *level shifter* MOSFET dua arah untuk bus open-drain seperti I²C, atau konverter logika khusus dengan arah dan kecepatan yang sesuai untuk SPI/UART. Jangan memakai modul pergeseran I²C secara otomatis untuk semua sinyal push-pull berkecepatan tinggi.

## 3. Sensor: dari besaran fisik menjadi data

Sensor menghasilkan representasi listrik dari suhu, cahaya, tekanan, gerak, konsentrasi gas, atau besaran lain. Transduser adalah pengubah satu bentuk energi ke bentuk lain; dalam praktik, istilah sensor sering mencakup elemen penginderaan dan rangkaian pengkondisian sinyalnya.

Parameter pemilihan meliputi rentang ukur, resolusi, akurasi, presisi, waktu respons, laju cuplik, drift, hysteresis, dan linearitas. Resolusi adalah perubahan terkecil yang dapat dibedakan, bukan jaminan kebenaran. Akurasi menunjukkan kedekatan terhadap acuan, sedangkan presisi menunjukkan keterulangan. Kondisi suhu, kelembapan, getaran, debu, bahan kimia, dan interferensi juga harus dinilai.

Contoh pilihan sensor adalah DS18B20 untuk suhu digital, BME280 untuk suhu-kelembapan-tekanan melalui I²C/SPI, fotodioda atau sensor lux untuk cahaya, PIR untuk perubahan radiasi inframerah akibat gerakan, serta akselerometer/gyroscope untuk gerak dan orientasi. Sensor ultrasonik mengukur waktu pantul gelombang suara, sedangkan sensor *time-of-flight* optik mengestimasi jarak dari cahaya. Sensor gas murah sering memerlukan pemanas, waktu stabilisasi, kompensasi lingkungan, dan kalibrasi; keluarannya tidak boleh langsung dianggap sebagai kadar gas yang akurat atau alat keselamatan.

Antarmuka sensor dapat berupa tegangan analog, pulsa digital, I²C, SPI, UART, atau 1-Wire seperti dibahas pada bagian sebelumnya. Untuk lingkungan industri, sinyal 4–20 mA dan RS-485 lebih tahan terhadap jarak serta derau daripada kabel sinyal logika panjang, dengan konverter yang tepat.

Kalibrasi membandingkan keluaran dengan acuan lalu menyimpan koreksi. Penempatan sensor sama pentingnya: sensor suhu di dekat regulator panas akan membaca panas papan, sedangkan sensor kelembapan di enclosure tertutup dapat tertinggal jauh dari kondisi luar. Gunakan rata-rata atau median untuk meredam derau sesuai kebutuhan, tetapi jangan menyembunyikan kesalahan kabel atau sensor rusak melalui pemfilteran berlebihan.

## 4. Aktuator dan penggerak daya

Aktuator mengubah perintah listrik menjadi aksi fisik. LED, buzzer, relay, katup solenoid, motor DC, motor langkah, pompa, pemanas, dan servo memiliki kebutuhan arus serta pola kendali berbeda. GPIO hanya mengeluarkan sinyal kendali; GPIO umumnya tidak boleh langsung menggerakkan motor, solenoid, pemanas, atau beban yang melebihi batas arus pin.

Rangkaian antarmuka yang lazim digunakan adalah:

- **Transistor atau MOSFET** untuk menyakelar beban DC dengan rating tegangan, arus, dan disipasi panas yang memadai.
- **Dioda flyback** pada beban induktif DC untuk memberi jalur arus ketika sakelar dibuka dan menekan lonjakan tegangan. Kumparan relay memerlukan transistor atau driver dan dioda ini, kecuali rangkaian tersebut sudah terpasang pada modul.
- **Driver H-bridge** untuk mengatur arah dan kecepatan motor DC; driver khusus diperlukan untuk motor langkah.
- **Modul relay atau solid-state relay** untuk pemisahan dan penyakelaran beban sesuai ratingnya. Kontak relay memiliki umur mekanis dan menimbulkan bunyi serta pantulan kontak.
- **Optocoupler (optoisolator) atau isolasi galvanis** bila pemisahan listrik diperlukan, dengan catu dan layout yang benar-benar mempertahankan pemisahan tersebut. Optocoupler mengirim sinyal melalui cahaya, bukan menguatkan arus beban.

PWM mengatur nilai rata-rata daya pada beban yang sesuai, seperti LED atau motor melalui driver. Servo memerlukan pulsa kendali dan catu terpisah yang mampu menangani arus stall; ground sinyal dan ground daya perlu dirancang sesuai skematik. Tentukan keadaan aman saat reset: selama boot, pin dapat mengambang sehingga resistor pull-up/pull-down eksternal mungkin diperlukan agar aktuator tidak aktif mendadak. Pekerjaan listrik PLN harus menggunakan komponen bersertifikat, jarak isolasi, pengaman, dan prosedur keselamatan yang sesuai.

## 5. Catu daya dan strategi hemat energi

### 5.1 Anggaran daya

Langkah awal adalah mencatat tegangan, arus rata-rata, arus puncak, dan durasi setiap mode: tidur, membaca sensor, memproses, menghubungkan radio, mengirim, serta menggerakkan aktuator. Hubungan dasar daya adalah **P = V × I**, sedangkan energi adalah daya dikali waktu. Radio Wi-Fi pada MCU dapat menarik puluhan hingga ratusan miliampere saat aktif, dengan puncak yang lebih tinggi; nilai pastinya harus diukur pada konfigurasi nyata. Konsumsi papan pengembangan juga mencakup regulator, LED, dan konverter USB.

Contoh tipikal: sebuah node tidur pada 20 µA selama 59 detik, lalu aktif pada 120 mA selama 1 detik. Arus rata-ratanya sekitar `(0,02 × 59 + 120) / 60 = 2,02 mA`. Baterai ideal 2.400 mAh secara teori bertahan sekitar 49 hari. Umur nyata lebih pendek karena arus puncak, self-discharge, efisiensi regulator, suhu, usia baterai, retransmisi radio, dan batas tegangan minimum. Perhitungan awal harus diberi margin dan diverifikasi dengan pengukuran sepanjang siklus.

### 5.2 Tidur, regulator, dan baterai

*Deep sleep* menyisakan sumber bangun tertentu seperti timer, RTC, atau pin; *light sleep* mempertahankan lebih banyak konteks agar bangun lebih cepat. Fitur keduanya berbeda per perangkat. Interval kirim panjang menghemat energi tetapi menurunkan kebaruan data. Matikan juga sensor dan radio eksternal melalui pin enable atau load switch bila tersedia.

LDO sederhana dan rendah derau, tetapi membuang selisih tegangan sebagai panas. Buck lebih efisien untuk penurunan besar, sedangkan boost/buck-boost menangani tegangan baterai di bawah atau melintasi kebutuhan sistem. Periksa arus diam, efisiensi beban rendah, decoupling, dan arus puncak radio agar tidak terjadi *brownout*.

Pilihan baterai meliputi alkaline, lithium primer, Li-ion/Li-polymer, dan LiFePO4. Sel koin cocok untuk arus sangat kecil, bukan puncak Wi-Fi besar. Li-ion/Li-polymer memerlukan charger dan proteksi yang sesuai. Untuk pemasangan lama, pertimbangkan akses penggantian, suhu kerja, kebocoran, dan keselamatan baterai.

### 5.3 Energy harvesting

*Energy harvesting* mengumpulkan energi kecil dari cahaya, getaran, atau perbedaan suhu melalui panel surya, elemen piezo, atau *thermoelectric generator*. Pengelola daya khusus menyimpan energi tidak kontinu dalam baterai atau superkapasitor, sering kali dengan *maximum power point tracking* pada panel.

Rancangan harus mengikuti kondisi terburuk, misalnya beberapa hari tanpa cahaya. Superkapasitor menyediakan banyak siklus dan arus puncak, tetapi karakteristik simpannya berbeda dari baterai. Sistem pemanen cocok untuk sensor jarang mengirim; aktuator besar umumnya memerlukan sumber daya lain.

## 6. PCB, enclosure, dan keandalan fisik

### 6.1 Dari breadboard ke perangkat lapangan

Breadboard baik untuk membuktikan konsep, tetapi perangkat lapangan membutuhkan sambungan, proteksi, dan konstruksi yang lebih andal.

| Aspek | Prototipe breadboard | Perangkat lapangan |
|---|---|---|
| Sambungan | Kontak gesek dan kabel dupont; mudah longgar | PCB, terminal, dan konektor berkunci; tahan getaran |
| Listrik | Kabel panjang, derau, dan arus terbatas | Jalur daya terukur, ground baik, proteksi polaritas/ESD |
| Lingkungan | Meja kerja relatif terkendali | Debu, air, panas, getaran, dan interferensi |
| Perawatan | Mudah dibongkar dan diukur | Test point, label, akses servis, dan penggantian baterai |

Sebelum membuat PCB, periksa skematik, pinout, level logika, kebutuhan arus, dan footprint. Sediakan kapasitor decoupling dekat pin daya, konektor berkunci, proteksi polaritas, serta test point untuk daya, reset, UART/SWD, dan sinyal penting. Ikuti desain referensi modul radio, terutama area bebas tembaga di sekitar antena. Pisahkan sinyal analog dari PWM, motor, dan relay. Lakukan *design rule check*, tinjau skematik/layout, lalu uji beberapa prototipe sebelum produksi.

### 6.2 Proteksi ESD, EMI/EMC, dan termal

*Electrostatic discharge* (ESD) dari sentuhan manusia atau kabel dapat merusak pin. Pada konektor eksternal, gunakan dioda TVS dengan tegangan kerja dan kapasitansi sesuai sinyal, resistor seri bila memadai, serta jalur singkat ke ground sesuai desain referensi. Komponen proteksi ditempatkan dekat titik masuk dan tidak menggantikan prosedur penanganan antistatis.

*Electromagnetic interference* (EMI) adalah gangguan elektromagnetik, sedangkan *electromagnetic compatibility* (EMC) adalah kemampuan perangkat berfungsi tanpa menimbulkan atau menerima gangguan berlebihan. Kurangi luas loop arus pulsa, sediakan ground return, jauhkan kabel motor dari sensor, gunakan kabel twisted-pair/shield sesuai kebutuhan, dan tambahkan filter pada masukan daya. Kepatuhan EMC produk perlu diverifikasi melalui pengujian yang berlaku.

Panas berasal dari regulator, prosesor, driver, dan beban. Hitung disipasi, periksa suhu junction serta ambient, lalu sediakan area tembaga, heatsink, atau aliran udara bila perlu. Jangan menempatkan sensor suhu di dekat sumber panas papan. Uji pada beban dan suhu lingkungan tertinggi yang diharapkan, bukan hanya pada meja ber-AC.

### 6.3 Enclosure dan lingkungan

Enclosure melindungi dari sentuhan, debu, air, benturan, dan perubahan suhu. Kode *Ingress Protection* (IP) menjelaskan tingkat perlindungan berdasarkan kondisi uji tertentu; IP65, misalnya, tidak otomatis berarti dapat direndam. Pilih cable gland, gasket, sekrup, dan bahan yang sesuai. Kondensasi tetap dapat terjadi karena siklus suhu, sehingga membran ventilasi tahan air atau drainase mungkin diperlukan.

Sensor lingkungan memerlukan paparan udara tanpa membiarkan air masuk, sedangkan komponen panas memerlukan jalur pembuangan panas. Kotak logam dapat membuang panas tetapi melemahkan radio; antena eksternal atau jendela plastik perlu dipertimbangkan. Beri ruang untuk konektor, radius tekuk kabel, penggantian baterai, label, dan akses servis. Keselamatan listrik, ketahanan bahan, serta sertifikasi radio produk komersial perlu diverifikasi sesuai wilayah pemasaran.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Proyek yang seimbang adalah node monitoring lingkungan berbasis ESP32 dengan BME280 dan satu aktuator. ESP32 membaca sensor melalui I²C, memeriksa kewajaran data, lalu menerbitkan topik seperti `smk/ruang01/suhu` melalui MQTT. Node-RED di Raspberry Pi atau komputer menampilkan data dan dapat mengirim perintah ke topik aktuator. Motor atau lampu tetap dihubungkan melalui driver, bukan langsung ke GPIO.

```mermaid
flowchart LR
    A[BME280] -->|I2C| B[ESP32]
    B -->|MQTT/Wi-Fi| C[Broker MQTT]
    C --> D[Node-RED dashboard]
    D -->|Perintah MQTT| B
    B --> E[Driver MOSFET/relay]
    E --> F[Aktuator]
    G[Catu terukur] --> B
    G --> E
```

Praktik dapat dibagi menjadi empat tahap. Pertama, ukur tegangan dan arus papan sebelum memasang sensor. Kedua, baca identitas sensor dan uji nilai terhadap alat acuan; catat galat, bukan hanya angka mentah. Ketiga, uji MQTT ketika broker terputus dan pastikan aktuator memiliki kondisi gagal-aman. Keempat, bandingkan konsumsi mode aktif dan *deep sleep*, lalu hitung perkiraan umur baterai dari data pengukuran.

Bandingkan fungsi yang sama pada ESP8266 dan ESP32 untuk mengamati pin ADC, memori, waktu koneksi, dan konsumsi papan. Sebelum diberi listrik, periksa polaritas, level 3,3 V/5 V, ground bersama, serta rating beban. Pada gateway Raspberry Pi, praktikkan pemadaman aman.

## Rangkuman poin

- MCU cocok untuk kendali hemat daya; SBC cocok untuk Linux, gateway, dan komputasi yang lebih berat.
- GPIO, ADC/DAC, PWM, I²C, SPI, UART, 1-Wire, dan CAN memerlukan pemeriksaan pinout, level tegangan, arus, serta antarmuka tambahan yang tepat.
- Varian ESP32 tidak identik: arsitektur, radio, USB, memori, dan fitur keamanannya harus diperiksa per model.
- STM32 menawarkan keluarga sangat luas, nRF52 unggul pada nirkabel berdaya rendah, sedangkan RP2040/RP2350 menonjol pada fleksibilitas I/O dan biaya.
- Pemilihan sensor harus mempertimbangkan akurasi, resolusi, rentang, waktu respons, lingkungan, antarmuka, dan kalibrasi.
- Aktuator berdaya memerlukan driver, proteksi lonjakan, kapasitas arus puncak, serta kondisi gagal-aman.
- Umur baterai dihitung dari konsumsi rata-rata dan puncak seluruh sistem, lalu dibuktikan melalui pengukuran.
- PCB dan enclosure perangkat lapangan harus menangani ESD, EMI/EMC, panas, IP, getaran, antena, dan kemudahan pengujian.

## Sumber rujukan

- Espressif Systems, [ESP8266 Wi-Fi SoC](https://www.espressif.com/en/products/socs/esp8266) dan halaman produk ESP32, ESP32-C3, ESP32-S3, serta [ESP32-C6](https://www.espressif.com/en/products/socs/esp32-c6).
- Espressif Systems, ESP32 Series Datasheet dan datasheet masing-masing SoC/modul untuk mode daya serta antarmuka perangkat keras.
- STMicroelectronics, [STM32 Ultra Low Power Microcontrollers](https://www.st.com/en/microcontrollers-microprocessors/stm32-ultra-low-power-mcus.html) dan dokumentasi keluarga STM32.
- Nordic Semiconductor, [nRF52840 Product Specification](https://docs.nordicsemi.com/r/bundle/ps_nrf52840/page/keyfeatures_html5.html) serta nRF52832 Product Specification.
- Raspberry Pi, [RP2040 Specifications](https://www.raspberrypi.com/products/rp2040/specifications/), [dokumentasi RP2350](https://www.raspberrypi.com/documentation/microcontrollers/rp2350.html), catatan rilis Pico SDK 2.1.1, dan datasheet Pico/Pico 2.
- Raspberry Pi, [Raspberry Pi 5](https://www.raspberrypi.com/products/raspberry-pi-5/) dan dokumentasi GPIO serta catu daya resminya.
- Arduino, [Arduino Hardware](https://www.arduino.cc/hardware/) serta datasheet UNO R3, UNO R4 Minima, dan UNO R4 WiFi.
- Bosch Sensortec, [BME280 Product Page](https://www.bosch-sensortec.com/products/environmental-sensors/humidity-sensors-bme280/) dan BME280 Datasheet.
- Texas Instruments, [Indoor Light Energy Harvesting Reference Design](https://www.ti.com/lit/pdf/tidu235) dan dokumentasi bq25505.
- IEC, standar IEC 60529 tentang tingkat perlindungan enclosure (Kode IP), IEC 61000-4-2 tentang kekebalan ESD, dan seri IEC 61000 tentang EMC.
- NXP Semiconductors, I2C-bus Specification and User Manual (UM10204); Robert Bosch GmbH, CAN Specification Version 2.0.
- Texas Instruments, dokumentasi Voltage-Level Translation dan dioda TVS untuk proteksi antarmuka.
