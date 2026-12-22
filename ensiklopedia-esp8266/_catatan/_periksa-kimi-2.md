# Pemeriksaan bab 04, 05, 06, dan 08 — Kimi

Ringkasan: ditemukan **7 masalah penting dan 6 masalah kecil**. Hitungan pada diagram yang diperiksa semuanya benar. Tidak ditemukan pertentangan angka antar bab untuk batas GPIO 12 mA, arus deep-sleep 20 µA, atau rentang ADC; konteks ADC chip polos dan papan berpembagi sudah dibedakan.

## 04-pin-kelistrikan.md

### 01 — TX disebut tidak dapat menjadi input
- **File/kutipan:** `04-pin-kelistrikan.md:21` — “| TX | 1 | ❌ | ⚠️ | Dipakai Serial/USB. Mengeluarkan data saat boot |”
- **Masalah:** GPIO1 secara perangkat keras dapat menjadi input maupun output. Tanda ❌ pada kolom input menyatakan keterbatasan yang tidak ada; masalah sebenarnya adalah konflik dengan USB-serial dan fungsi boot/debug.
- **Usulan pengganti:** “| TX | 1 | ⚠️ | ⚠️ | Dapat menjadi GPIO setelah boot, tetapi terhubung USB-serial dan mengeluarkan data saat boot; hindari untuk pemula |”.
- **Tingkat:** kecil.
- **Sumber:** S3, bagian *Digital IO* dan *Serial*.

### 02 — “Pin pembangun deep sleep” membingungkan
- **File/kutipan:** `04-pin-kelistrikan.md:16` — “Pin pembangun deep sleep”.
- **Masalah:** D0/GPIO16 bukan membangun deep sleep, melainkan membangunkan chip dari deep sleep melalui RST. Istilah “pembangun” juga tidak lazim bagi siswa.
- **Usulan pengganti:** “Pin untuk membangunkan chip dari deep sleep melalui RST”.
- **Tingkat:** kecil.
- **Sumber:** S4, bagian *ESP-specific APIs*, `ESP.deepSleep()`.

## 05-kemampuan-periferal.md

### 03 — Bagian I2C tidak membahas pull-up wajib
- **File/kutipan:** `05-kemampuan-periferal.md:52-58` — “`Wire.begin(D2, D1); // SDA, SCL` … Satu bus bisa dipakai OLED, BME280, RTC, dan lain-lain sekaligus …”.
- **Masalah:** SDA dan SCL memerlukan pull-up ke 3,3 V. Siswa yang memakai sensor tanpa modul ber-pull-up dapat mengira `Wire.begin()` sudah mencukupi. Beberapa modul memang sudah membawa resistor, tetapi hal itu perlu diperiksa.
- **Usulan pengganti:** Tambahkan setelah contoh: “SDA dan SCL memerlukan pull-up ke 3,3 V, umumnya sekitar 4,7 kΩ sebagai titik awal. Banyak modul sudah memasangnya; jangan menambah set identik pada setiap modul tanpa memperhitungkan nilai paralelnya.”
- **Tingkat:** penting.
- **Sumber:** S6, bagian 3.1.1 *SDA and SCL signals*; S3/S4 untuk konfigurasi pin I2C.

### 04 — Petunjuk `ADC_VCC` belum membedakan TOUT dari soket A0
- **File/kutipan:** `05-kemampuan-periferal.md:50` — “tulis `ADC_MODE(ADC_VCC);` di luar fungsi, biarkan A0 tidak tersambung, lalu panggil `ESP.getVcc()`.”
- **Masalah:** Syarat resminya adalah pin chip **TOUT harus terputus/floating**. Pada papan dengan pembagi ADC permanen, membiarkan soket A0 kosong belum tentu memenuhi syarat itu. Petunjuk sekarang dapat mengecoh pengguna NodeMCU/D1 mini yang menjadi contoh bab.
- **Usulan pengganti:** “Gunakan hanya bila TOUT benar-benar floating. Pada papan dengan pembagi A0 permanen, membiarkan soket A0 kosong tidak sama dengan melepas pembagi; cek skematik papan. Pengukuran Vcc dan ADC eksternal tidak dapat digunakan bersamaan.”
- **Tingkat:** kecil.
- **Sumber:** S3, bagian *Analog input*; S4, keterangan `ESP.getVcc()`.

### 05 — RAM untuk “variabel biasa” dilebihkan
- **File/kutipan:** `05-kemampuan-periferal.md:79` — “| Variabel biasa | ±80 KB | Hidup | Data kerja |”.
- **Masalah:** Angka itu mudah dibaca sebagai RAM bebas yang dapat dipakai program. Datasheet menyebut heap+data maksimum sekitar **50 kB saat Station terhubung ke router**, dan jumlah bebas aktual berkurang menurut WiFi, pustaka, serta fragmentasi.
- **Usulan pengganti:** “| Heap + data program | Sekitar 50 kB saat Station terhubung; sisa bebas bervariasi | Hidup | Data kerja; cek `ESP.getFreeHeap()` |”.
- **Tingkat:** penting.
- **Sumber:** S1, bagian 3.1.2 *Memory*; S4, keterangan `ESP.getFreeHeap()`.

### 06 — Retensi RTC memory tidak menyebut pengecualian OTA
- **File/kutipan:** `05-kemampuan-periferal.md:80` — “| RTC memory | 512 B | Deep sleep, reset | Hitungan bangun, cache WiFi |”.
- **Masalah:** Tabel benar untuk siklus deep-sleep, tetapi 32 blok pertama (128 byte) dipakai core/bootloader dan hilang setelah OTA. Ini relevan karena bab 06 mengajarkan OTA dan tabel menyarankan cache WiFi.
- **Usulan pengganti:** Tambahkan catatan: “Setelah OTA, 128 byte pertama RTC user memory ditimpa core/bootloader; jangan menaruh satu-satunya salinan data penting di wilayah itu.”
- **Tingkat:** kecil.
- **Sumber:** S4, keterangan `ESP.rtcUserMemoryRead/Write()`; S5, bagian *Using RTC memory*.

## 06-wifi-protokol-ota.md

### 07 — Last Will tidak hanya berarti “ESP hilang”
- **File/kutipan:** `06-wifi-protokol-ota.md:49` — “Last Will: broker mengumumkan ‘offline’ ketika ESP hilang.”
- **Masalah:** “Hilang” belum menjelaskan bahwa Will dikirim pada putus tidak normal, galat jaringan, atau keep-alive habis. Will dihapus dan tidak dikirim jika klien menutup sesi secara normal dengan DISCONNECT.
- **Usulan pengganti:** “Last Will: broker mengumumkan ‘offline’ bila koneksi putus tidak normal atau keep-alive habis; pada disconnect normal, Will tidak dikirim.”
- **Tingkat:** kecil.
- **Sumber:** S12, MQTT 3.1.1 bagian 3.1.2.5 *Will Flag*.

### 08 — “Aturan aman OTA” melewatkan batas keamanan password/MD5
- **File/kutipan:** `06-wifi-protokol-ota.md:81` — “Aturan aman OTA: pakai password, pastikan sketch muat dua kali di flash …”.
- **Masalah:** Dokumentasi resmi menyebut password dan MD5 sebagai perlindungan yang lemah. Tanpa catatan ini, siswa dapat menganggap password saja cukup untuk perangkat terpasang. Mekanisme signed updates yang tersedia juga belum disebut.
- **Usulan pengganti:** Tambahkan: “Password dan MD5 hanya perlindungan dasar yang lemah. Batasi akses jaringan OTA; gunakan HTTPS untuk pengunduhan dan pertimbangkan signed updates untuk perangkat yang memerlukan keamanan lebih tinggi.”
- **Tingkat:** penting.
- **Sumber:** S5, bagian *Security Disclaimer*, *Basic Security*, dan *Advanced Security — Signed Updates*.

### 09 — Pemulihan program OTA rusak terlalu mutlak lewat USB
- **File/kutipan:** `06-wifi-protokol-ota.md:81` — “program baru yang rusak harus diperbaiki lewat USB.”
- **Masalah:** Jika program baru masih boot dan rutinitas OTA masih berjalan, perbaikan dapat diunggah lagi lewat WiFi. USB diperlukan bila boot atau fungsi OTA ikut rusak/tidak tersedia.
- **Usulan pengganti:** “Jika program baru masih boot dan OTA masih berfungsi, unggah perbaikan lewat WiFi; jika boot atau OTA rusak, pulihkan lewat USB.”
- **Tingkat:** kecil.
- **Sumber:** S5, bagian *Introduction* dan *Web Browser*.

## 08-daya-baterai.md

### 10 — Arus pada tabel tidak diberi label tipikal
- **File/kutipan:** `08-daya-baterai.md:7-12` — kolom “Arus chip” dan baris “Aktif … 50–170 mA”.
- **Masalah:** Angka-angka datasheet tersebut adalah kondisi tipikal/contoh pengukuran, bukan batas puncak untuk merancang catu. Tanpa label ini, pembaca dapat memilih adaptor atau regulator 170 mA. Pedoman perangkat keras Espressif merekomendasikan keluaran catu 500 mA untuk satu catu.
- **Usulan pengganti:** Ubah judul kolom menjadi “Arus chip (tipikal; lihat kondisi datasheet)” dan tambahkan: “Angka ini bukan arus puncak desain; sediakan catu 3,3 V yang mampu sekitar 500 mA serta kapasitor yang sesuai.”
- **Tingkat:** penting.
- **Sumber:** S1, tabel 3-4 dan bagian 5.2; S2, bagian 1.4.1.2 *Analog Power Supply*.

### 11 — Contoh regulator tidak memenuhi rekomendasi arus ESP8266
- **File/kutipan:** `08-daya-baterai.md:27` — “regulator ber-arus diam rendah (misalnya HT7333 atau MCP1700)”.
- **Masalah:** HT7333/seri HT73xx dan MCP1700 sama-sama hanya berperingkat **250 mA**, sedangkan pedoman Espressif merekomendasikan catu **500 mA**. Arus diam kecil saja tidak cukup; dropout, respons transien, dan kapasitor juga menentukan kestabilan WiFi.
- **Usulan pengganti:** “Pakai modul ESP-12F polos dengan LDO 3,3 V ber-arus diam rendah, dropout rendah, dan kemampuan keluaran mengikuti pedoman 500 mA; periksa kapasitor serta respons transien pada datasheet regulator.” Hindari HT7333/MCP1700 sebagai contoh tanpa validasi khusus.
- **Tingkat:** penting.
- **Sumber:** S2, rekomendasi 500 mA; S7, MCP1700 250 mA; S8, HT73xx maksimum 250 mA.

### 12 — LiFePO4 “bisa langsung” berisiko melewati 3,6 V
- **File/kutipan:** `08-daya-baterai.md:41` — “LiFePO4 | ✅ | 3,2 V nominal, bisa langsung; saat penuh 3,6 V tepat di batas atas”.
- **Masalah:** Rentang pengisian LiFePO4 dapat mencapai **3,65 V** menurut TI, melewati batas 3,6 V ESP8266. Pernyataan tunggal 3,6 V dan tanda ✅ terlalu longgar untuk koneksi langsung.
- **Usulan pengganti:** “| LiFePO4 | ⚠️ | 3,2 V nominal; koneksi langsung hanya jika tegangan maksimum sel menurut datasheet/charger dijamin tidak melewati 3,6 V. Untuk pengisian sampai 3,65 V, gunakan rangkaian catu yang membatasi tegangan ESP. |”
- **Tingkat:** penting.
- **Sumber:** S1, batas VDD3P3 3,6 V; S9, bagian 2 *Charge Profile and SOC vs OCV* (VOREG sekitar 3,5–3,65 V).

### 13 — Kombinasi panel surya + TP4056 + beban belum membahas load sharing
- **File/kutipan:** `08-daya-baterai.md:45` — “Panel surya + TP4056 + 18650 | ✅ | Bagus untuk sensor luar ruang”.
- **Masalah:** Modul TP4056 biasa tidak mempunyai power-path/load sharing. Beban ESP yang tetap terpasang saat pengisian dapat mencegah arus turun ke ambang terminasi C/10, sehingga siklus pengisian tidak berakhir normal. Ini penting untuk keselamatan baterai.
- **Usulan pengganti:** Tambahkan: “Gunakan charger dengan power-path/load sharing atau rangkaian khusus bila ESP tetap terhubung saat mengisi. TP4056 polos menghentikan pengisian berdasarkan arus C/10; beban langsung pada baterai dapat mengganggu terminasi. Pastikan pula regulator 3,3 V, proteksi sel, dan kesesuaian panel/charger.”
- **Tingkat:** penting.
- **Sumber:** S10, bagian *Charge Termination*; S11, bagian *Select the System Load Supply Circuit*.

## Hasil pemeriksaan hitungan

Semua hitungan berikut sudah benar dan tidak perlu diubah:

- **Pembagi 5 V pada bab 04/diagram:** `5 × 2k / (1k + 2k) = 3,333 V`.
- **Optocoupler 24 V pada diagram bab 04:** arus LED `(24 − 1,2) / 2.200 = 10,36 mA`; disipasi resistor `(24 − 1,2)² / 2.200 = 0,236 W`, sehingga resistor 0,5 W masuk akal.
- **Kapasitas terpakai contoh baterai:** `2.500 mAh × 0,8 = 2.000 mAh`.
- **Chip polos:** `(80 × 3 / 900) + 0,02 = 0,286667 mA`; `2.000 / 0,286667 = 6.976,74 jam = 290,70 hari`, cocok dengan sekitar 290 hari.
- **NodeMCU:** `(80 × 3 / 900) + 8 = 8,266667 mA`; `2.000 / 8,266667 = 241,94 jam = 10,08 hari`, cocok dengan sekitar 10 hari.

Faktor 0,8 adalah asumsi kapasitas terpakai, bukan konstanta universal; diagram sudah menyatakannya dan sudah mengingatkan pengaruh self-discharge, regulator, serta sinyal buruk.

## Sumber

- **S1:** Espressif, [ESP8266EX Datasheet](https://documentation.espressif.com/0a-esp8266ex_datasheet_en.pdf), terutama bagian 3.1.2, 3.5, dan 5.
- **S2:** Espressif, [ESP8266 Hardware Design Guidelines](https://documentation.espressif.com/esp8266_hardware_design_guidelines_en.pdf), bagian 1.4.1.2.
- **S3:** ESP8266 Arduino Core, [Reference](https://arduino-esp8266.readthedocs.io/en/latest/reference.html).
- **S4:** ESP8266 Arduino Core, [Libraries dan ESP-specific APIs](https://arduino-esp8266.readthedocs.io/en/latest/libraries.html).
- **S5:** ESP8266 Arduino Core, [OTA Updates](https://arduino-esp8266.readthedocs.io/en/latest/ota_updates/readme.html).
- **S6:** NXP, [UM10204 — I2C-bus specification and user manual](https://www.nxp.com/docs/en/user-guide/UM10204.pdf), bagian 3.1.1.
- **S7:** Microchip, [MCP1700 Low Quiescent Current LDO](https://ww1.microchip.com/downloads/en/DeviceDoc/MCP1700-Data-Sheet-20001826F.pdf).
- **S8:** Holtek, [HT73xx product series](https://www.holtek.com/page/vg/HT73xx), spesifikasi maksimum 250 mA.
- **S9:** Texas Instruments, [LiFePO4 Design Considerations (SLUAAR1)](https://www.ti.com/lit/pdf/sluaar1).
- **S10:** NanJing Top Power, [TP4056 Datasheet Rev. 2.0](https://www.toppwr.com/uploadfile/file/20230304/640301eae1260.pdf).
- **S11:** Microchip, [AN1149 — Design a Load Sharing System Power Path Management](https://ww1.microchip.com/downloads/en/appnotes/01149a.pdf).
- **S12:** OASIS, [MQTT Version 3.1.1](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html), bagian 3.1.2.5.
