# 02. Broker: Gratis, Pasang Sendiri, atau Berbayar?

Broker itu kantor pos MQTT: semua perangkat mengirim ke sana, lalu broker membagikannya. Teorinya ada di [riset IoT bab 05](../riset-iot-lengkap/05-platform-data-analitik.md); di sini fokus ke **memilih**.

## Intinya

- **Praktikum dan bengkel:** Mosquitto di PC atau Raspberry Pi. Rp0, tanpa batas pesan, tetap jalan tanpa internet.
- **Perlu dilihat dari luar, alatnya sedikit:** EMQX Serverless. Kuota gratisnya cukup untuk sekitar 23 perangkat yang tersambung 24 jam.
- **Mau dashboard HP yang tinggal seret:** Blynk atau Adafruit IO, asal pesannya jarang.
- **Broker uji publik** cuma untuk coba-coba 5 menit. Semua orang bisa membaca pesanmu.
- **Berbayar** baru masuk akal kalau ada yang rugi saat sistem mati.

> Semua angka dibaca dari halaman resmi pada 2026-12-23, kecuali yang ditandai **belum pasti**. Paket gratis sering berubah, jadi cek tautannya sebelum dipakai mengajar.

## Hitung dulu kebutuhanmu

```text
pesan per bulan  = perangkat × (60 / jeda detik) × menit aktif per bulan
menit tersambung = perangkat × menit aktif per bulan      (24 jam × 30 hari = 43.200)
```

| Situasi | Pesan/bulan | Menit tersambung/bulan |
|---|---:|---:|
| 1 perangkat, tiap 10 detik, 24 jam | 259.200 | 43.200 |
| 1 perangkat, tiap 60 detik, 24 jam | 43.200 | 43.200 |
| 36 siswa, tiap 10 detik, praktik 8 jam/bulan | 103.680 | 17.280 |
| 36 perangkat, tiap 10 detik, 24 jam | 9.331.200 | 1.555.200 |

**Pelajarannya:** satu sensor yang mengirim tiap 10 detik sudah melewati jatah gratis Blynk (100.000). Kirim tiap 60 detik, dan masalahnya hilang.

## A. Broker uji publik

| Broker | Tanpa enkripsi | TLS | Catatan |
|---|---|---|---|
| [test.mosquitto.org](https://test.mosquitto.org/) | 1883 | 8883, 8886 | Sering menjalankan kode percobaan, bisa lambat atau restart |
| [broker.emqx.io](https://www.emqx.com/en/mqtt/public-mqtt5-broker) | 1883 | 8883 | Pengelolanya menulis: semua pesan terlihat pengguna lain |
| [broker.hivemq.com](https://www.hivemq.com/mqtt/public-mqtt-broker/) | 1883 | cek halamannya | Bukan untuk data pribadi atau produksi |

**Bahayanya bukan cuma dibaca.** Orang lain juga bisa *mengirim* ke topikmu. Jangan pernah menyambungkan relay, pompa, atau PLC ke broker publik.

## B. Pasang sendiri

| Broker | Cocok untuk | Yang perlu diketahui |
|---|---|---|
| **Mosquitto** | Hampir semua kebutuhan SMK | Ringan, bisa jadi *bridge* ke cloud. Wajib atur password dan ACL |
| **EMQX** | Banyak perangkat, butuh layar admin | Sejak 5.9 berlisensi BSL 1.1: satu node gratis dengan syarat, klaster perlu lisensi ([FAQ](https://www.emqx.com/en/content/license-faq)) |
| **HiveMQ Lab** | Belajar broker kelas industri | Gratis, 25 koneksi dan 25 pesan/detik, lisensi 30 hari yang diperpanjang manual ([harga](https://www.hivemq.com/pricing/)) |
| **NanoMQ, VerneMQ, HiveMQ CE** | Eksperimen | Ada, tapi lisensi terbarunya **belum dicek** |

Biayanya cuma listrik dan perawatan. Titik lemahnya juga jelas: kalau PC-nya mati, semuanya mati.

## C. Cloud dengan paket gratis

| Layanan | Jatah gratis | Berbayar mulai | Jebakan |
|---|---|---|---|
| [EMQX Serverless](https://docs.emqx.com/en/cloud/latest/price/pricing.html) | 1 juta menit sesi + 1 GB lalu lintas/bulan | $2 per juta menit, $0,15 per GB | Set *spend limit* 0 supaya tidak kena tagihan. Saat jatah habis, layanan berhenti |
| [Blynk](https://blynk.io/pricing) | 5 perangkat, 1 pengguna, 100.000 pesan, riwayat 1 minggu | $29/bulan | Jatah pesan cepat habis |
| [Adafruit IO](https://learn.adafruit.com/welcome-to-adafruit-io) | 10 feed, 5 dashboard, 30 data/menit, simpan 30 hari | IO+ sekitar $10/bulan (**belum pasti**) | 30 data/menit itu untuk satu akun, bukan per alat |
| [ThingsBoard Cloud](https://thingsboard.io/pricing/) | 5 perangkat, 5 aset, 1 juta titik data/bulan | $49/bulan | Tiap angka dihitung: suhu + kelembapan = 2 titik |
| [ThingSpeak](https://thingspeak.mathworks.com/pages/license_faq) | 3 juta pesan/tahun, 4 channel, jeda minimal 15 detik | lisensi tahunan | Cocok untuk grafik, bukan untuk tombol kendali |
| [Arduino Cloud](https://cloud.arduino.cc/plans/) | 2 Things | $72/tahun (Maker) | Dua alat habis jatahnya |

### HiveMQ Cloud gratis: jangan mulai di sini

Banyak tutorial menyarankan paket gratis HiveMQ Cloud ("100 koneksi, 10 GB"). [Dokumentasi resminya](https://docs.hivemq.com/hivemq-cloud/index.html) menyatakan paket Serverless, gratis maupun bayar sesuai pakai, **berhenti 31 Desember 2026**. Klaster baru sudah tidak bisa dibuat, dan data klaster lama dihapus. Kalau punya klaster lama, pindahkan sebelum tanggal itu. Penggantinya yang paling mirip: EMQX Serverless. Cloud HiveMQ yang tersisa mulai $0,34/jam.

## D. Berbayar dan kelas perusahaan

| Layanan | Biaya | Cocok untuk |
|---|---|---|
| [AWS IoT Core](https://aws.amazon.com/iot-core/pricing/) | Bayar per pemakaian. Contoh resminya $0,08 per juta menit tersambung (tarif berbeda per wilayah), pesan dihitung terpisah. Jatah gratis hanya 12 bulan | Produk yang akan tumbuh, tim yang paham cloud |
| [Azure IoT Hub](https://azure.microsoft.com/en-us/pricing/details/iot-hub/) | Gratis 8.000 pesan/hari; S1 400.000 pesan/hari, sekitar $25/bulan (harga **belum pasti**) | Perusahaan yang sudah memakai Microsoft |
| [HiveMQ self-managed](https://www.hivemq.com/pricing/) | Mulai $299/bulan | Pabrik, OPC UA, SCADA |

**Sudah atau segera tutup, jangan ikuti tutorial lamanya:**

- **HiveMQ Cloud Serverless:** berhenti 31 Desember 2026.
- **Google Cloud IoT Core:** berhenti [16 Agustus 2023](https://docs.cloud.google.com/dotnet/docs/reference/Google.Cloud.Iot.V1/latest).
- **CloudMQTT:** berhenti [27 Januari 2025](https://cloudmqtt.com/blog/end-of-life-announcement.html).

Itu sebabnya alamat broker jangan ditanam mati di program. Simpan di konfigurasi supaya bisa dipindah tanpa mengunggah ulang.

## Pilih yang mana?

| Situasi | Pilihan | Alasan |
|---|---|---|
| 36 siswa praktik di bengkel | **Mosquitto lokal** | Tidak tergantung internet, tiap kelompok bisa diberi akun sendiri |
| Memantau rumah atau kebun dari HP | **EMQX Serverless** | Alat cukup menyambung keluar, tanpa VPN |
| Bengkel tetap jalan saat internet putus, tapi mau dilihat dari luar | **Mosquitto + bridge** ke cloud | Satu koneksi keluar untuk semua alat ([bab 03](03-jaringan-akses.md)) |
| Demo cepat ke kepala sekolah | **Blynk** | Tampilan HP jadi dalam sejam |
| PLC atau mesin | **Mosquitto lokal** | Data keluar boleh, perintah dari internet jangan |

## Aturan wajib

1. Satu akun per alat atau kelompok, bukan satu password untuk semua.
2. Lewat internet wajib TLS (biasanya port 8883). ESP8266 bisa, tapi RAM-nya mepet; ESP32 lebih lega.
3. ACL: alat suhu cukup boleh *mengirim* ke topiknya sendiri.
4. Password jangan masuk GitHub.
