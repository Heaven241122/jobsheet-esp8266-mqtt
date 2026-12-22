# 11. Pemecahan Masalah

Prinsip: periksa **daya → kabel → pin → kode → jaringan**, dalam urutan itu.

## Unggah gagal

| Gejala | Kemungkinan | Tindakan |
|---|---|---|
| Port COM tidak muncul | Kabel khusus isi daya, atau driver belum ada | Ganti kabel; pasang driver CP2102/CH340 |
| `Timed out waiting for packet header` | Tidak masuk mode unggah | Tahan FLASH, tekan RST, lepas FLASH, unggah lagi |
| `Access is denied` pada COM | Port dipakai program lain | Tutup Serial Monitor dan aplikasi lain |
| Berhenti di tengah | Kabel buruk atau terlalu cepat | Upload Speed 115200 |
| Gagal hanya saat rangkaian terpasang | Beban di D3, D4, D8, RX, TX, atau jumper D0–RST | Lepas dulu saat mengunggah |

## Papan reset terus

Lihat baris pertama Serial Monitor pada **74880 baud**, misalnya `rst cause:2, boot mode:(3,6)`.

| `rst cause` | Arti |
|---:|---|
| 1 | Baru diberi daya |
| 2 | Pin RST, termasuk bangun dari deep sleep |
| 3 | Reset software |
| 4 | Watchdog hardware |

| `boot mode` angka pertama | Arti |
|---:|---|
| 3 | Normal, dari flash |
| 1 | Mode unggah: GPIO0 tertarik LOW |
| 0 atau 2 | Tidak sah: GPIO2 (D4) tertarik LOW |
| 4–7 | SDIO: GPIO15 tertarik HIGH |

- Reset tepat saat WiFi mulai: **daya kurang**. Ganti adaptor/kabel, tambah kapasitor 470 µF.
- Reset saat relay bekerja: pisahkan catu relay, periksa dioda.
- `Exception` atau `Soft WDT`: masalah kode, lihat [bab 07](07-pemrograman.md#membaca-pesan-crash).

## WiFi

| Gejala | Tindakan |
|---|---|
| Tidak pernah tersambung | Pastikan 2,4 GHz, WPA2, huruf besar-kecil SSID benar |
| SSID tidak terlihat saat pindai | Router hanya memancarkan 5 GHz, atau memakai kanal 12–14: untuk uji, pindahkan ke kanal 1, 6, atau 11 |
| Tersambung lalu putus | Cek RSSI, cek daya, cari perulangan yang memblokir |
| Terhubung tapi web tidak terbuka | HP harus di jaringan yang sama; matikan data seluler; cek *AP/client isolation* |
| `esp-lab.local` tidak terbuka | Pakai alamat IP; dukungan mDNS berbeda-beda di tiap perangkat |
| MQTT `state() = -2` | Broker tidak terjangkau: cek IP dan firewall |
| MQTT `state() = 5` | Username, password, atau hak akses salah |
| MQTT putus bergantian | Client ID kembar |

## Sensor dan output

| Gejala | Tindakan |
|---|---|
| DHT selalu `nan` | Cek pull-up 10 kΩ (tipe 4 pin), jeda baca minimal 2 detik |
| I2C tidak ditemukan | SDA/SCL tertukar, atau alamat lain (0x3C/0x3D untuk OLED) |
| DS18B20 menampilkan 85 °C | Dibaca sebelum konversi selesai, atau dayanya bermasalah |
| DS18B20 menampilkan −127 °C | Tidak terhubung; cek pull-up 4,7 kΩ |
| A0 selalu 1023 | Tegangan melebihi rentang |
| LED menyala terbalik | LED bawaan aktif LOW |
| Relay aktif sesaat ketika boot | Pindah ke D1/D2, lihat [bab 04](04-pin-kelistrikan.md#menggerakkan-beban) |
| Huruf aneh di Serial | Samakan baud; satu baris aneh saat boot itu normal |

## Kapan harus menyerah pada sebuah papan?

Tukar dengan papan yang diketahui baik. Jika program dan rangkaian yang sama langsung jalan, papan lama kemungkinan rusak. Tanda umumnya: chip sangat panas tanpa beban, 3V3 tidak mencapai sekitar 3,3 V, atau `flash_id` pada esptool tidak terbaca.

---
[Daftar isi](README.md) | Lanjut: [12. Kelebihan dan kelemahan](12-kelebihan-kelemahan.md)
