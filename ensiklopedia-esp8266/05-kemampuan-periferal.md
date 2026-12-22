# 05. Kemampuan Periferal

Ringkasan semua yang bisa dilakukan pin ESP8266, lengkap dengan batasnya.

| Kemampuan | Jumlah | Perangkat keras atau software? | Batas penting |
|---|---|---|---|
| GPIO digital | ±9–11 praktis | Hardware | 3,3 V, 12 mA |
| Interrupt | Semua kecuali GPIO16 | Hardware | ISR wajib `IRAM_ATTR` |
| PWM | GPIO 0–16, kecuali 6–11 | **Software** | 100 Hz–40 kHz, bawaan 1 kHz |
| ADC | 1 kanal | Hardware | 10-bit |
| I2C | 1 bus, pin bebas | **Software** | Master; datasheet menyebut 100 kHz |
| SPI | 1 bebas (HSPI) | Hardware | SPI satunya dipakai flash |
| UART | 1 penuh + 1 kirim saja | Hardware | UART1 hanya TX di D4 |
| I2S | 1 masuk, 1 keluar | Hardware + DMA | Pin tetap; output memakai RX, D4, D8 |
| 1-Wire, IR, servo | Lewat pustaka | Software | Peka terhadap jeda WiFi |
| RTC timer | 1 | Hardware | Bukan jam kalender, melenceng beberapa persen |

## GPIO dan interrupt

```cpp
pinMode(D5, INPUT_PULLUP);            // tombol ke GND, ditekan = LOW
pinMode(D0, INPUT_PULLDOWN_16);       // hanya GPIO16 yang punya pull-down
attachInterrupt(digitalPinToInterrupt(D5), isr, FALLING);
```

Di dalam ISR **jangan** memakai `delay()`, `Serial`, `String`, atau `new`. Cukup ubah satu variabel `volatile`, lalu olah di `loop()`. Contoh: [`K03_interrupt_tombol`](kode/K03_interrupt_tombol/K03_interrupt_tombol.ino).

## PWM

```cpp
analogWriteFreq(1000);     // 100 sampai 40000 Hz
analogWriteRange(1023);    // bawaan core 3.x adalah 255
analogWrite(D1, 512);
```

> **Jebakan versi:** sebelum core 3.0, rentang bawaan adalah 0–1023. Tutorial lama yang memakai `analogWrite(pin, 1023)` perlu tambahan `analogWriteRange(1023)`.

PWM ini dikerjakan software, jadi LED kadang berkedip halus saat WiFi sibuk. Untuk banyak servo atau LED presisi, pakai modul **PCA9685** lewat I2C.

## ADC (A0)

```cpp
int mentah = analogRead(A0);              // 0-1023
float volt = mentah * 3.2 / 1023.0;       // pembagi 220k/100k di NodeMCU / D1 mini
```

- Pembagi di papan umumnya 220 kΩ + 100 kΩ, jadi bacaan sudah mentok pada sekitar 3,2 V. Untuk hasil teliti, kalibrasi dengan multimeter.
- Rata-ratakan 10–20 bacaan karena WiFi menimbulkan derau.
- Jangan membaca terus-menerus tanpa jeda. Dokumentasi core memperingatkan hal itu dapat menghentikan WiFi.
- Butuh lebih banyak kanal? Tambahkan **ADS1115** (4 kanal, 16-bit, I2C).
- Mengukur tegangan catu sendiri: tulis `ADC_MODE(ADC_VCC);` di luar fungsi, lalu panggil `ESP.getVcc()` (hasilnya milivolt). Syaratnya pin ADC chip benar-benar tidak tersambung. Pada NodeMCU/D1 mini, pembagi tegangan di papan tetap terpasang, jadi hasilnya bisa meleset.

## I2C

```cpp
Wire.begin(D2, D1);        // SDA, SCL
```

SDA dan SCL butuh **pull-up ke 3,3 V**, umumnya 4,7 kΩ. Kebanyakan modul sensor sudah memilikinya; chip polos belum.

Satu bus bisa dipakai OLED, BME280, RTC, dan lain-lain sekaligus asal alamatnya berbeda. Butuh banyak pin? Tambahkan **MCP23017** (+16 GPIO) atau PCF8574 (+8 GPIO). Cari alamat perangkat dengan [`K04_pindai_wifi_i2c`](kode/K04_pindai_wifi_i2c/K04_pindai_wifi_i2c.ino).

## SPI

Pin: SCK = D5, MISO = D6, MOSI = D7, CS = D8 atau pin lain. Dipakai untuk layar TFT, kartu SD, RFID RC522, dan LoRa SX1276.

## UART

- **UART0** (RX/TX): dipakai USB. `Serial.swap()` memindahkannya ke D7 (RX) dan D8 (TX).
- **UART1** (`Serial1`): hanya TX di D4, cocok untuk pesan debug.
- **SoftwareSerial**: untuk GPS atau modul serial lain, nyaman pada 9600–38400 bps.
- Baud pesan boot adalah **74880** pada papan dengan kristal 26 MHz. Itu sebabnya muncul huruf aneh saat reset bila Serial Monitor diset 115200.

## I2S

Bisa memutar audio lewat DAC seperti PCM5102 atau MAX98357A, dan dipakai pustaka LED WS2812 (NeoPixelBus) agar tidak terganggu WiFi. Karena output data I2S ada di pin RX, Serial Monitor tidak bisa menerima ketikan saat itu.

## Memori dan berkas

| Tempat | Ukuran | Bertahan saat | Untuk |
|---|---|---|---|
| Variabel biasa + heap | Sekitar 50 KB saat WiFi tersambung | Hidup | Data kerja |
| RTC memory | 512 B | Deep sleep, reset | Hitungan bangun, cache WiFi |
| EEPROM (tiruan di flash) | Maks. 4 KB | Listrik mati | Pengaturan kecil |
| LittleFS | Sesuai menu Flash Size | Listrik mati | Halaman web, konfigurasi, log |
| Kartu SD | Sesuai kartu | Listrik mati | Log panjang |

RTC memory perlu penanda atau CRC karena isinya acak setelah listrik putus. 128 byte pertamanya juga dipakai proses OTA.

Untuk mengunggah folder `data/` ke LittleFS, pasang plugin pengunggah LittleFS yang sesuai versi Arduino IDE. Plugin untuk IDE 1.8 tidak berjalan di IDE 2.x. Di PlatformIO, jalankan *Upload Filesystem Image*.

Flash hanya tahan sejumlah siklus hapus-tulis (umumnya disebut puluhan ribu sampai 100 ribu per sektor). **Tulis hanya kalau nilainya berubah.** Contoh: [`K12_littlefs_config`](kode/K12_littlefs_config/K12_littlefs_config.ino).

---
[Daftar isi](README.md) | Lanjut: [06. WiFi, protokol, dan OTA](06-wifi-protokol-ota.md)
