# 01. Dua Belas Pola IoT

Hampir semua proyek IoT adalah campuran dari 12 pola ini. Kalau hafal polanya, ide baru tinggal dirakit: pilih masalah, pilih 2-4 pola, baru pilih alatnya.

## Intinya

- Mulai dari **P1 + P4**. Data tanpa tanda online/offline itu menipu.
- Begitu ada yang dikendalikan, wajib **P2**: tampilkan hasil nyata, bukan perintahnya.
- Internet sering putus? Tambah **P6**. Alat lama atau PLC? **P7**.
- P8 dan P10 paling keren, tapi baru berguna kalau data dasarnya sudah rapi.

## Pilih cepat

| Kebutuhan | Pola |
|---|---|
| Lihat angka dari sensor | P1, P4 |
| Menyalakan sesuatu dari HP | P2, P3, P4 |
| Dikabari kalau ada yang tidak beres | P5, P12 |
| Internet atau WiFi sering putus | P6 |
| Ada PLC atau alat lama | P7 |
| Datanya deras: getaran, suara, gambar | P8 |
| Pakai baterai | P9 |
| Mau tahu mesin mulai aneh sebelum rusak | P5, P8, P10 |
| Banyak alat, tidak ada router | P11 |

## P1 · Telemetri

![P1](gambar/p01.svg)

**Contoh:** suhu kelas, tinggi air tandon. **Topik:** `smk/lab1/suhu`

**Salah yang sering:** mengirim tiap detik padahal suhu berubah tiap menit. Kirim saat berubah cukup banyak, ditambah kiriman rutin tiap beberapa menit.

## P2 · Perintah + umpan balik

![P2](gambar/p02.svg)

**Contoh:** lampu, pompa. **Topik:** `.../perintah/lampu` dan `.../status/lampu`, jangan satu topik untuk dua-duanya.

**Salah yang sering:** tombol di HP langsung berubah hijau padahal ESP sedang mati. Kalau bebannya penting, status diambil dari kontak bantu atau sensor arus, bukan dari variabel program.

## P3 · Bayangan perangkat

![P3](gambar/p03.svg)

**Contoh:** dashboard langsung terisi begitu dibuka.

**Salah yang sering:** perintah dikirim dengan *retain*. Setelah listrik padam, relay menerima perintah lama dan menyala sendiri.

## P4 · Tahu perangkat mati

![P4](gambar/p04.svg)

**Cara:** saat menyambung, daftarkan *Last Will* `online = 0` (retained). Setelah tersambung, kirim `online = 1` (retained).

**Salah yang sering:** mengira offline terdeteksi seketika. Broker baru yakin setelah sekitar 1,5 kali *keep alive*; dengan 15 detik, itu sekitar 23 detik.

## P5 · Aturan dan alarm

![P5](gambar/p05.svg)

**Contoh:** suhu ruang server, level air. Alarm yang baik punya **batas, lama kejadian, dan batas balik**.

**Salah yang sering:** aturan pengaman ditaruh di cloud. Pengaman harus ada di alat atau PLC; cloud hanya mengabari.

## P6 · Simpan dulu, kirim nanti

![P6](gambar/p06.svg)

**Contoh:** kebun yang sinyalnya hilang-timbul, catatan energi.

**Salah yang sering:** jam ESP salah setelah listrik padam, jadi semua cap waktu kacau. Pakai modul RTC, atau tandai data yang jamnya belum sinkron.

## P7 · Gateway / jembatan

![P7](gambar/p07.svg)

**Contoh:** [jembatan CP1E punya kita](../iot-cp1e-e20-esp32/README.md): PLC bicara lewat I/O terisolasi, ESP32 yang bicara MQTT.

**Salah yang sering:** memindahkan logika mesin ke gateway. Biarkan PLC tetap jalan sendiri walau gateway dicabut.

## P8 · Pintar di tempat

![P8](gambar/p08.svg)

**Contoh:** suara mesin tidak normal, hitung barang dari kamera. ESP32 atau ESP32-S3 lebih pantas daripada ESP8266.

**Salah yang sering:** model dilatih di meja, dipakai di bengkel yang bising. Rekam data dari tempat aslinya.

## P9 · Tidur-bangun

![P9](gambar/p09.svg)

**Contoh:** sensor kebun, meteran di tempat tanpa stopkontak. Dasarnya ada di [bab daya ensiklopedia](../ensiklopedia-esp8266/08-daya-baterai.md) dan [JS12](../jobsheet-esp8266-smk/JS12-deep-sleep.md).

**Salah yang sering:** memakai papan NodeMCU utuh. Regulator, LED, dan chip USB-nya tetap makan arus saat ESP tidur.

## P10 · Kembaran digital

![P10](gambar/p10.svg)

**Contoh murah:** tandon. Dari debit pompa bisa dihitung tinggi air *seharusnya*. Kalau yang terukur lebih rendah terus, mungkin bocor.

**Salah yang sering:** membuat tampilan 3D dulu, padahal nilainya ada di selisih antara model dan kenyataan.

## P11 · Kawanan tanpa router

![P11](gambar/p11.svg)

**Contoh:** papan skor lapangan, lampu pawai yang kompak. ESP8266 dan ESP32 bisa saling kirim lewat ESP-NOW; contoh kodenya [K09 kirim](../ensiklopedia-esp8266/kode/K09_espnow_kirim/) dan [K10 terima](../ensiklopedia-esp8266/kode/K10_espnow_terima/).

**Salah yang sering:** ESP pusat ikut WiFi, kanalnya pindah mengikuti router, lalu semua anak buahnya hilang.

## P12 · Manusia ikut memutuskan

![P12](gambar/p12.svg)

**Contoh:** bot Telegram bertanya "Isi tandon sekarang?" dengan tombol Ya/Tidak. Dasarnya di [JS11](../jobsheet-esp8266-smk/JS11-bot-telegram-led.md).

**Salah yang sering:** persetujuan tanpa masa berlaku. Tombol "Ya" yang dipencet besok pagi tidak boleh menjalankan pompa.

## Cara meracik ide baru

1. Tulis satu kalimat: **siapa** kesal karena **apa**, dan **kapan** terjadinya.
2. Ambil satu pola mata (P1, P8), satu pola tangan (P2, P12), dan satu pola tahan banting (P4, P6).
3. Tukar satu bagian dengan yang tidak lazim: sensor lain, tempat lain, atau keluaran yang bukan layar.
4. Buat versi satu hari. Kalau dalam seminggu ada yang memakainya tanpa disuruh, baru buat versi serius.

| Racikan | Jadinya |
|---|---|
| P1 + P5 + P12 | Tandon yang bertanya sebelum mengisi |
| P7 + P10 + P5 | Mesin PLC yang mengeluh sebelum rusak |
| P9 + P6 + LoRa | Sensor kebun yang lupa-lupa ingat sinyal, tapi datanya utuh |
| P11 + P2 | Lampu pawai yang kompak tanpa internet |

## Sumber

- [Spesifikasi MQTT 3.1.1, OASIS](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html): retained, Will, dan aturan 1,5 kali keep alive
- [ESP-NOW, dokumentasi Espressif](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html)
- Teori protokol selengkapnya: [riset IoT bab 04](../riset-iot-lengkap/04-protokol.md)
