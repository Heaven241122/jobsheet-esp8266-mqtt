# Pemeriksaan bab 01, 02, 03, dan 12

## Ringkasan

Ditemukan **4 temuan penting** dan **6 temuan kecil**. Tidak ada salah ketik yang jelas; masalah bahasa yang dapat membingungkan dicatat di bawah.

Pada `01-sejarah.md` tidak ditemukan masalah yang cukup kuat untuk dijadikan temuan. Status NRND, komitmen ketersediaan sejak 1 Januari 2014, rilis stabil Arduino core 3.1.2, serta aktivitas repositori pada November 2026 sesuai sumber resmi: [datasheet ESP8266EX v7.1](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf), [Espressif Longevity Commitment](https://www.espressif.com/en/products/longevity-commitment), [rilis 3.1.2](https://github.com/esp8266/Arduino/releases/tag/3.1.2), dan [commit 18 November 2026](https://github.com/esp8266/Arduino/commit/7d5a4cec8f4639177995bd15f583a922ecd2f793).

## Temuan

### 1. Daya pancar pada dua tabel tampak bertentangan

- **File:** `02-anatomi-spesifikasi.md:24,35–37`
- **Kutipan:** “Daya pancar | 802.11b +20, g +17, n +14 dBm” dan “Mengirim, 802.11b (+17 dBm) | 170 mA”.
- **Masalah:** Angka +20 dan +17 dBm untuk 802.11b dapat dianggap kontradiksi. Angka pertama adalah karakteristik daya pancar, sedangkan angka pada tabel arus adalah kondisi pengujian konsumsi arus; perbedaan ini belum dijelaskan.
- **Usulan pengganti:** Tambahkan setelah tabel konsumsi arus: “Nilai daya pancar pada tabel arus adalah kondisi pengujian, bukan nilai maksimum pada tabel spesifikasi inti.”
- **Tingkat:** kecil
- **Sumber:** [Datasheet ESP8266EX v7.1, Tabel 1-1 dan Tabel 5-3](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf).

### 2. Definisi modul menganggap semua modul membawa antena

- **File:** `03-papan-modul.md:6`
- **Kutipan:** “Modul: chip + flash + kristal + antena, misalnya ESP-01 dan ESP-12F.”
- **Masalah:** Definisi ini terlalu mutlak. Ada modul dengan konektor untuk antena eksternal, misalnya ESP-WROOM-02U dengan konektor U.FL.
- **Usulan pengganti:** “Modul: chip + flash + kristal, dengan antena PCB atau konektor untuk antena eksternal, misalnya ESP-01 dan ESP-12F.”
- **Tingkat:** kecil
- **Sumber:** [Datasheet ESP-WROOM-02D/02U, bagian Overview](https://documentation.espressif.com/esp-wroom-02u_esp-wroom-02d_datasheet_en.pdf).

### 3. Kapasitas flash ESP-WROOM-02 keliru

- **File:** `03-papan-modul.md:38`
- **Kutipan:** “ESP-WROOM-02 | ±9 + ADC | Tidak | 2–4 MB | PCB produk”.
- **Masalah:** Datasheet resmi menyebut ESP-WROOM-02 mengintegrasikan flash SPI **2 MB**, bukan rentang 2–4 MB. Angka ini memengaruhi pilihan modul dan perhitungan ruang OTA.
- **Usulan pengganti:** “ESP-WROOM-02 | ±9 + ADC | Tidak | 2 MB | PCB produk”.
- **Tingkat:** penting
- **Sumber:** [Datasheet ESP-WROOM-02 v3.7, bagian 3.2.2 SPI Flash](https://documentation.espressif.com/0c-esp-wroom-02_datasheet_en.pdf).

### 4. Penempatan antena belum dibahas untuk penggunaan modul pada PCB

- **File:** `03-papan-modul.md:37–38`
- **Kutipan:** “ESP-12E/F … PCB buatan sendiri, alat baterai” dan “ESP-WROOM-02 … PCB produk”.
- **Masalah:** Penggunaan modul pada PCB memerlukan aturan penempatan antena. Tembaga atau penempatan modul yang salah dapat menurunkan kinerja radio; ini penting untuk pembaca yang mengikuti saran membuat PCB sendiri.
- **Usulan pengganti:** Tambahkan butir: “Untuk modul ber-antena PCB, letakkan antena di tepi PCB induk dan ikuti area bebas tembaga/komponen pada panduan modul. Untuk ESP-WROOM-02, Espressif menganjurkan jarak bebas minimal 5 mm di sekeliling antena dan tidak ada bidang tembaga PCB induk di bawah antena.”
- **Tingkat:** penting
- **Sumber:** [ESP-WROOM-02 PCB Design and Module Placement Guide, bagian 2, 3, dan 7](https://documentation.espressif.com/esp-wroom-02_pcb_design_and_module_placement_guide_0.pdf).

### 5. Klaim “3,3 V saja” perlu membedakan chip dan papan pengembangan

- **File:** `12-kelebihan-kelemahan.md:24`
- **Kutipan:** “3,3 V saja | Rusak bila diberi 5 V | Pembagi tegangan, level shifter”.
- **Masalah:** Kalimat ini dapat dibaca sebagai seluruh papan tidak boleh diberi 5 V, sehingga bertentangan dengan `03-papan-modul.md:44–45` yang menjelaskan pin `VU`/`Vin` 5 V. Batas 3,3 V berlaku pada catu dan GPIO chip; input papan pengembangan bergantung pada rangkaiannya.
- **Usulan pengganti:** “Catu dan GPIO chip 3,3 V | 5 V pada GPIO atau pin 3V3 dapat merusak chip; pin VIN/VU mengikuti dokumentasi papan | Pembagi tegangan atau level shifter untuk sinyal; gunakan input 5 V papan hanya bila memang disediakan”.
- **Tingkat:** penting
- **Sumber:** [Datasheet ESP8266EX v7.1, karakteristik tegangan kerja](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf) dan `03-papan-modul.md:44–46`.

### 6. Dampak ketiadaan WiFi 5 GHz belum dijelaskan

- **File:** `12-kelebihan-kelemahan.md:25`
- **Kutipan:** “Tanpa Bluetooth dan 5 GHz | Tidak bisa BLE | ESP32”.
- **Masalah:** Kolom dampak hanya menjelaskan Bluetooth/BLE, sedangkan akibat ketiadaan WiFi 5 GHz tidak disebut. Siswa dapat menganggap “5 GHz” bagian dari Bluetooth.
- **Usulan pengganti:** “Tanpa Bluetooth dan WiFi 5 GHz | Tidak bisa BLE dan tidak dapat tersambung ke jaringan yang hanya memakai 5 GHz | ESP32 untuk BLE; gunakan WiFi 2,4 GHz bila tetap memakai ESP8266”.
- **Tingkat:** kecil
- **Sumber:** [Datasheet ESP8266EX v7.1, bagian 1.1 dan 3.3](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf).

### 7. Dampak dan jalan keluar PWM/I2C tercampur

- **File:** `12-kelebihan-kelemahan.md:28`
- **Kutipan:** “PWM dan I2C software | Bisa bergetar saat WiFi sibuk | PCA9685”.
- **Masalah:** “Bergetar” tidak jelas dan hanya cocok untuk *jitter* PWM, bukan I2C. PCA9685 juga hanya menjadi jalan keluar untuk PWM, sehingga pembaca dapat mengira modul itu menyelesaikan keterbatasan I2C.
- **Usulan pengganti:** “PWM dan I2C diimplementasikan lewat software | PWM dapat mengalami jitter dan membebani CPU; pewaktuan I2C bergantung pada CPU | Untuk PWM gunakan PCA9685; untuk I2C yang kritis gunakan MCU dengan I2C hardware”.
- **Tingkat:** kecil
- **Sumber:** [Datasheet ESP8266EX v7.1, bagian 4.4 dan 4.7](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf) serta [ESP8266 Arduino Core Reference, Analog output](https://arduino-esp8266.readthedocs.io/en/latest/reference.html#analog-output).

### 8. Kegagalan OTA tidak selalu mengharuskan USB

- **File:** `12-kelebihan-kelemahan.md:29`
- **Kutipan:** “OTA tanpa rollback | Update gagal harus lewat USB | Uji bertahap”.
- **Masalah:** “Harus lewat USB” terlalu mutlak. Firmware baru mula-mula disimpan terpisah dan baru menggantikan firmware lama saat proses boot berikutnya; kegagalan unggah dapat dicoba lagi lewat OTA. Pemulihan serial/USB diperlukan bila firmware yang berjalan sudah tidak menyediakan OTA atau perangkat tidak dapat menjalankannya.
- **Usulan pengganti:** “OTA tanpa rollback otomatis | Firmware baru yang gagal berjalan dapat membuat OTA tidak tersedia; pemulihan lewat serial/USB mungkin diperlukan | Uji bertahap dan siapkan jalur pemulihan”.
- **Tingkat:** penting
- **Sumber:** [ESP8266 Arduino Core OTA Updates, Update process - memory view dan Web Browser](https://arduino-esp8266.readthedocs.io/en/latest/ota_updates/readme.html).

### 9. Kata “eksternal” pada ADC Pico W ambigu

- **File:** `12-kelebihan-kelemahan.md:39`
- **Kutipan:** “Raspberry Pi Pico W … 3 × 12-bit (eksternal)”.
- **Masalah:** Dapat dibaca seolah Pico W memerlukan ADC eksternal. ADC 12-bit sudah ada di dalam RP2040; tiga kanalnya tersedia bagi pengguna pada GPIO26–28.
- **Usulan pengganti:** “3 × 12-bit pada GPIO26–28 (ADC internal RP2040)”.
- **Tingkat:** kecil
- **Sumber:** [Raspberry Pi Pico W Datasheet, bagian 1, 3.2, dan 3.3](https://datasheets.raspberrypi.com/picow/pico-w-datasheet.pdf).

### 10. Jumlah ADC ESP32 klasik perlu catatan penggunaan bersama WiFi

- **File:** `12-kelebihan-kelemahan.md:39`
- **Kutipan:** “ESP32 (klasik) … 18 × 12-bit”.
- **Masalah:** Angka kanal hardware benar, tetapi tanpa catatan dapat dianggap semua kanal bebas dipakai saat WiFi aktif. ADC2 juga digunakan oleh driver WiFi, sehingga pembacaan analog pada ADC2 tidak bebas dilakukan bersama WiFi.
- **Usulan pengganti:** Pertahankan angka tabel dan tambahkan catatan: “Pada ESP32 klasik, ADC2 juga digunakan driver WiFi; gunakan kanal ADC1 untuk pembacaan analog bersamaan dengan WiFi.”
- **Tingkat:** kecil
- **Sumber:** [Datasheet ESP32, Advanced Peripheral Interfaces](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf) dan [ESP-IDF ADC documentation, ADC2 dan WiFi](https://docs.espressif.com/projects/esp-idf/en/v4.2/esp32/api-reference/peripherals/adc.html).
