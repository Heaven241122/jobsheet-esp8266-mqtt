# 03. Keluarga Papan dan Modul

Bedakan tiga hal ini:

1. **Chip**: ESP8266EX, keping hitam kecil.
2. **Modul**: chip + flash + kristal, dengan antena PCB atau konektor antena luar, misalnya ESP-01 dan ESP-12F.
3. **Papan pengembangan**: modul + USB + regulator 3,3 V, misalnya NodeMCU dan D1 mini.

## Galeri

| NodeMCU (modul ESP-12E) | NodeMCU versi LoLin |
|---|---|
| ![NodeMCU ESP-12E](gambar/foto-board.jpg) | ![NodeMCU LoLin](gambar/foto-modul-a.jpg) |

| D1 mini, depan | D1 mini, belakang |
|---|---|
| ![D1 mini depan](gambar/foto-d1mini-depan.jpg) | ![D1 mini belakang](gambar/foto-d1mini-belakang.jpg) |

| WeMos D1 (bentuk Arduino Uno) | ESP-WROOM-02 (modul buatan Espressif) |
|---|---|
| ![WeMos D1](gambar/foto-wemos-d1.jpg) | ![ESP-WROOM-02](gambar/foto-wroom02.jpg) |

| ESP-01 dari dekat | ESP-01 di atas papan DHT11 |
|---|---|
| ![ESP-01](gambar/foto-make.jpg) | ![ESP-01 dan DHT11](gambar/foto-dht11.jpg) |

Pada foto ESP-01 kiri terlihat jelas dua chip: ESP8266EX (atas) dan flash (bawah).

## Perbandingan

| Papan/modul | GPIO yang nyaman dipakai | USB | Flash umum | Cocok untuk |
|---|---:|---|---|---|
| NodeMCU V2/V3 | ±9 + A0 | Ada | 4 MB | Belajar dan praktikum |
| D1 mini | ±9 + A0 | Ada | 4 MB | Proyek jadi yang ringkas, banyak *shield* |
| WeMos D1 | ±9 + A0 | Ada | 4 MB | Memakai shield Uno (ingat: tetap 3,3 V) |
| ESP-01 / 01S | 2 (+ RX/TX) | Tidak | 512 KB–1 MB | Satu relay atau satu sensor |
| ESP-12E/F | ±9 + ADC | Tidak | 4 MB | PCB buatan sendiri, alat baterai |
| ESP-WROOM-02 | ±9 + ADC | Tidak | 2 MB | PCB produk |

## Hal yang sering menipu

- **NodeMCU V3 LoLin lebih lebar** dari V2, sehingga menutup hampir seluruh lubang breadboard. Solusinya: dua breadboard berdampingan, atau pakai V2 / D1 mini.
- **Chip USB berbeda-beda.** CP2102 dan CH340 butuh driver yang berbeda. Lihat tulisan pada chip di dekat port USB.
- **Dua pin di bawah A0 berbeda pada LoLin V3.** Di sana tertulis `G` (GND) dan `VU` (**5 V** dari USB), sedangkan pada V2 keduanya RSV dan kosong.
- **WeMos D1 bentuk Uno punya beberapa revisi.** Pada revisi lama (R1), nomor GPIO di balik label `D*` berbeda dari D1 mini. Cocokkan nomor GPIO sebelum menyalin kode, dan pilih papan yang sesuai di Arduino IDE.
- **Jangan memberi daya dari dua arah.** Cabut USB bila papan sedang dicatu lewat `3V3`, atau lewat `Vin` tanpa dioda pemisah.
- **`Vin` NodeMCU dan pin 5V D1 mini bukan untuk 12 V.** Isi dengan 5 V. Regulator kecil di papan cepat panas bila diberi tegangan tinggi.
- **ESP-01 tidak punya regulator**, jadi 5 V langsung merusaknya.
- **LED bawaan aktif LOW**: `digitalWrite(LED_BUILTIN, LOW)` justru menyalakannya.
- **Klaim "+25 dBm" di kaleng modul** jangan dijadikan patokan. Datasheet menyebut +20 dBm untuk 802.11b.

## Memakai modul polos (ESP-01, ESP-12F)

Modul tanpa papan butuh komponen tambahan supaya mau boot:

| Pin | Sambungan | Keterangan |
|---|---|---|
| VCC | 3,3 V, minimal 500 mA | + kapasitor 100 nF dan 100–470 µF sedekat mungkin |
| EN / CH_PD | 10 kΩ ke 3,3 V | Tanpa ini chip mati |
| RST | 10 kΩ ke 3,3 V | Tombol reset ke GND |
| GPIO0 | 10 kΩ ke 3,3 V | Tarik ke GND saat reset untuk mengunggah |
| GPIO2 | 10 kΩ ke 3,3 V | Harus HIGH saat boot |
| GPIO15 | 10 kΩ ke GND | Hanya ada di ESP-12; pada ESP-01 sudah terhubung di dalam |

Cara mengunggah dengan adaptor USB-to-TTL:

1. Pastikan sinyal adaptor **3,3 V**, bukan 5 V.
2. Hubungkan TX adaptor ke RX ESP, RX ke TX, dan GND ke GND.
3. Catu ESP dari regulator 3,3 V tersendiri. Pin 3,3 V pada banyak adaptor tidak cukup kuat.
4. Hubungkan GPIO0 ke GND, tekan reset, lalu unggah.
5. Lepas GPIO0 dari GND dan reset lagi untuk menjalankan program.

**Bila membuat PCB sendiri:** letakkan antena di tepi PCB, tanpa tembaga di bawahnya. Untuk ESP-WROOM-02, Espressif menganjurkan jarak bebas minimal 5 mm di sekeliling antena.

## Cara memeriksa papan yang baru dibeli

1. Unggah [`K01_info_chip`](kode/K01_info_chip/K01_info_chip.ino).
2. Bandingkan "Flash asli" dengan yang dijanjikan penjual.
3. Unggah [`K04_pindai_wifi_i2c`](kode/K04_pindai_wifi_i2c/K04_pindai_wifi_i2c.ino). Router di ruangan yang sama wajarnya terbaca sekitar −30 sampai −60 dBm.
4. Beri label pada papan: jenis, nomor, dan hasil tes.

---
[Daftar isi](README.md) | Lanjut: [04. Pin dan kelistrikan](04-pin-kelistrikan.md)
