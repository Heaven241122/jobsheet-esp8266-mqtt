# 04. Pin dan Kelistrikan

Bab ini paling berguna untuk ditempel di meja kerja.

![Pinout NodeMCU](gambar/03-pinout-nodemcu.svg)

## Tabel pin lengkap

| Label | GPIO | Input | Output | Catatan |
|---|---:|---|---|---|
| D1 | 5 | ✅ | ✅ | Paling aman. SCL bawaan |
| D2 | 4 | ✅ | ✅ | Paling aman. SDA bawaan |
| D5 | 14 | ✅ | ✅ | Aman. SCK (HSPI) |
| D6 | 12 | ✅ | ✅ | Aman. MISO |
| D7 | 13 | ✅ | ✅ | Aman. MOSI |
| D0 | 16 | ⚠️ | ⚠️ | Tanpa interrupt dan tanpa pull-up internal. HIGH saat boot. Membangunkan chip dari deep sleep lewat RST |
| D3 | 0 | ⚠️ | ⚠️ | Harus HIGH saat boot. Terhubung tombol FLASH |
| D4 | 2 | ⚠️ | ⚠️ | Harus HIGH saat boot. LED bawaan dan TX1 |
| D8 | 15 | ⚠️ | ⚠️ | Harus LOW saat boot. Punya pull-down di papan, jadi jangan beri pull-up |
| RX | 3 | ⚠️ | ⚠️ | Dipakai Serial/USB |
| TX | 1 | ⚠️ | ⚠️ | Dipakai Serial/USB. Mengeluarkan data saat boot; sebaiknya dihindari |
| SD0–SD3, CLK, CMD | 6–11 | ❌ | ❌ | Jalur flash. Program akan crash |
| A0 | ADC | analog | ❌ | sekitar 0–3,2 V di NodeMCU/D1 mini, **0–1,0 V di modul polos** |

**Urutan memilih pin:** D1, D2, D5, D6, D7, baru kemudian D0, D3, D4, D8.

## Mode boot

![Mode boot ESP8266](gambar/04-mode-boot.svg)

| GPIO15 | GPIO0 | GPIO2 | Hasil |
|:---:|:---:|:---:|---|
| LOW | HIGH | HIGH | Program berjalan normal |
| LOW | LOW | HIGH | Mode unggah lewat UART |
| LOW | bebas | LOW | Gagal boot, bukan mode yang sah |
| HIGH | bebas | bebas | Mode SDIO, program tidak jalan |

## Lima aturan listrik

1. **Semua sinyal 3,3 V.** Datasheet membatasi tegangan input pada 3,6 V. Ada orang yang berhasil memberi 5 V, tetapi itu di luar spesifikasi.
2. **Maksimal 12 mA per GPIO.** LED memakai resistor 220–330 Ω.
3. **GND harus sama** di semua bagian yang bertukar sinyal, kecuali yang memang diisolasi optocoupler.
4. **Kapasitor di dekat modul.** Pasang 100 nF + 100–470 µF di jalur 3,3 V bila ESP suka reset sendiri.
5. **Cabut daya sebelum mengubah kabel.**

## Sinyal 5 V dan 24 V

![Penurun level tegangan](gambar/07-level-tegangan.svg)

- Sensor 5 V satu arah (misalnya Echo HC-SR04): pembagi tegangan 1 kΩ + 2 kΩ.
- I2C 5 V: modul *level shifter* dua arah berbasis MOSFET.
- Serial 5 V dari Arduino Uno: TX Uno → pembagi tegangan → RX ESP. Arah sebaliknya biasanya bisa langsung karena 3,3 V terbaca HIGH oleh Uno.
- RS-485: pakai pengubah 3,3 V seperti MAX3485, bukan MAX485 yang butuh 5 V.
- Sensor industri atau PLC 24 V: optocoupler. Resistor 2,2 kΩ di gambar membuang sekitar 0,24 W, jadi **wajib tipe 0,5 W**. Dioda 1N4148 melindungi LED optocoupler, yang hanya tahan tegangan balik sekitar 6 V.
- Pada optocoupler, **jangan satukan** 0 V sisi 24 V dengan GND ESP. Isolasinya jadi percuma. Kaki PC817: 1 anoda, 2 katoda, 3 emitor, 4 kolektor. Contoh lengkap ada di proyek [CP1E + ESP32](../iot-cp1e-e20-esp32/README.md).

## Menggerakkan beban

![Rangkaian penggerak relay](gambar/08-menggerakkan-beban.svg)

Rangkaian di atas **aktif HIGH**. Banyak modul relay siap pakai justru **aktif LOW**. Kenali dulu jenisnya, lalu sesuaikan satu konstanta:

```cpp
const uint8_t PIN_RELAY   = D1;
const uint8_t RELAY_HIDUP = HIGH;          // modul relay aktif LOW: ganti jadi LOW
const uint8_t RELAY_MATI  = !RELAY_HIDUP;

void setup() {
  digitalWrite(PIN_RELAY, RELAY_MATI);     // tulis keadaan mati dulu
  pinMode(PIN_RELAY, OUTPUT);              // baru jadikan output: tidak "klik" saat boot
}
```

**Jebakan modul relay 5 V aktif LOW.** Masukannya ditarik ke 5 V, sehingga HIGH 3,3 V dari ESP kadang tidak cukup untuk mematikan relay. Pilihan yang aman:

1. Pakai modul yang memang mendukung kontrol 3,3 V.
2. Pada modul dengan jumper `JD-VCC`: lepas jumpernya, beri `JD-VCC` 5 V dan `VCC` 3,3 V, lalu uji.
3. Pakai rangkaian transistor di atas.

> ⚡ **Beban 220 VAC bisa mematikan.** Siswa hanya boleh mengerjakannya bersama guru atau teknisi yang kompeten. Aturan minimumnya:
>
> - Padamkan listrik dan pastikan mati dengan alat ukur sebelum menyentuh apa pun.
> - Relay memutus kabel **fasa**, bukan netral, dan jalurnya diberi sekering.
> - Bagian belakang modul relay bertegangan terbuka: wajib masuk kotak tertutup.
> - Pompa dan motor menarik arus awal besar. Pakai kontaktor yang sesuai, bukan relay modul kecil langsung.
> - Di dekat air, wajib ada ELCB/RCCB dan pentanahan.

---
[Daftar isi](README.md) | Lanjut: [05. Kemampuan periferal](05-kemampuan-periferal.md)
