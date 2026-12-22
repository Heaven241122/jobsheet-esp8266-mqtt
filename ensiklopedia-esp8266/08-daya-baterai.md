# 08. Daya dan Baterai

![Siklus deep sleep](gambar/09-siklus-deep-sleep.svg)

## Mode tidur

| Mode | CPU | WiFi | Arus chip (khas) | Bangun oleh |
|---|---|---|---:|---|
| Aktif | Jalan | Jalan | 50–170 mA | - |
| Modem-sleep | Jalan | Radio tidur di sela beacon | 15 mA | Otomatis |
| Light-sleep | Jeda | Terjaga berkala | 0,9 mA | Timer, GPIO |
| Deep-sleep | Mati | Mati | 20 µA | Timer lewat D0–RST, atau pulsa LOW di RST |

Angka di atas adalah nilai khas, bukan puncak. Catu daya tetap harus sanggup 500 mA.

Deep sleep mematikan hampir semuanya. Setelah bangun, program **mulai lagi dari `setup()`**. Batas sekali tidur sekitar 3,5 jam; nilai persisnya dibaca dengan `ESP.deepSleepMax()`. Contoh: [`K08_deep_sleep_rtc`](kode/K08_deep_sleep_rtc/K08_deep_sleep_rtc.ino) dan jobsheet [JS12](../jobsheet-esp8266-smk/JS12-deep-sleep.md).

## Rumus umur baterai

```
arus rata-rata = (arus aktif x detik aktif + arus tidur x detik tidur) / total detik
umur (jam)     = kapasitas mAh x 0,8 / arus rata-rata
```

Dua contoh di gambar atas memakai baterai yang sama, tetapi hasilnya 280 hari dibanding 10 hari. Pembedanya hanya **arus tidur papan**. Regulator, chip USB, dan LED pada NodeMCU tetap makan arus walau ESP-nya tidur. Angka 8 mA pada contoh adalah perkiraan; ukur papan kamu sendiri dengan multimeter.

## Trik menghemat, dari yang paling berpengaruh

1. Pakai modul ESP-12F polos dengan regulator LDO ber-arus diam rendah, bukan papan NodeMCU. Cari yang sanggup ±500 mA. HT7333 dan MCP1700 memang irit, tetapi batasnya 250 mA, sehingga rawan reset saat WiFi memancar. AMS1117 tidak cocok untuk 18650 karena butuh selisih tegangan sekitar 1 V.
2. **Baca sensor dulu, nyalakan WiFi belakangan.**
3. Pakai IP statis, lalu simpan kanal dan BSSID router di RTC memory. Penyambungan jadi jauh lebih singkat.
4. Pakai ESP-NOW ke satu *gateway* yang selalu tercolok.
5. Kirim beberapa bacaan sekaligus, misalnya baca tiap 15 menit dan kirim tiap jam.
6. Putuskan daya sensor lewat MOSFET saat tidur.
7. Beri batas waktu: bila 10 detik gagal tersambung, tidur lagi. Tanpa ini, router mati berarti baterai habis dalam hitungan hari.

### Dua jebakan deep sleep

- **D0–RST menghalangi unggah.** Pakai jumper yang mudah dilepas, atau sambungkan lewat resistor 470 Ω–1 kΩ, lalu uji bahwa papan tetap bisa bangun dan diunggah.
- **`WAKE_RF_DISABLED` bukan jalan pintas biasa.** `ESP.deepSleep(us, WAKE_RF_DISABLED)` membuat ESP bangun dengan radio mati, bagus untuk siklus yang hanya membaca sensor. Namun WiFi **tidak bisa dinyalakan pada siklus itu**. Untuk mengirim data, tidur sebentar lagi dengan mode bawaan.

## Memilih sumber daya

| Sumber | Bisa? | Catatan |
|---|---|---|
| Adaptor USB 5 V 1 A | ✅ | Paling mudah |
| Li-ion 18650 | ✅ | 3,0–4,2 V, **wajib lewat regulator 3,3 V** dan modul proteksi |
| LiFePO4 | ⚠️ | 3,2 V nominal, tetapi pengisian bisa mencapai 3,65 V, melewati batas 3,6 V. Jangan diisi saat tersambung langsung ke ESP |
| 2 × AA alkaline | ⚠️ | Tegangan cepat turun di bawah batas; pakai *boost converter* |
| Koin CR2032 | ❌ | Tidak kuat memberi arus puncak WiFi secara wajar |
| 3,3 V dari Arduino Uno | ❌ | Arusnya tidak cukup |
| Panel surya + pengisi + 18650 | ⚠️ | Bisa untuk luar ruang, dengan syarat di bawah |

**Syarat memakai panel surya dan TP4056:**

- Pilih modul TP4056 **berproteksi** dan ambil beban dari `OUT+`/`OUT−`, bukan `B+`/`B−`.
- Beban yang menyala saat mengisi dapat mengganggu penghentian pengisian. Pakai pengisi dengan *load sharing* (*power path*).
- Panel "6 V" bisa mencapai 7–8 V tanpa beban. Pakai panel 5 V atau penurun tegangan.
- Jangan mengisi Li-ion di atas sekitar 45 °C. Kotak yang terkena matahari langsung mudah melewati suhu itu.

![ESP8266 dengan baterai koin](gambar/foto-coincell.jpg)

*Eksperimen menyalakan modul ESP8266 dengan baterai koin. Menarik sebagai percobaan, bukan contoh rancangan yang awet.*

> ⚠️ Baterai litium bisa terbakar bila korslet, tertusuk, atau diisi berlebihan. Pakai modul pengisi berproteksi dan jangan tinggalkan pengisian pertama tanpa diawasi.

---
[Daftar isi](README.md) | Lanjut: [09. Tips dan trik](09-tips-trik.md)
