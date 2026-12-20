# IoT untuk PLC Omron CP1E-E20SDR-A lewat Jembatan I/O ESP32

CP1E-E20SDR-A hanya punya port USB untuk programming: **tanpa RS-232C, tanpa slot option board, tanpa Ethernet**. Karena itu PLC tidak bisa "diajak bicara" lewat protokol data. Proyek ini menghubungkan PLC ke IoT lewat **terminal I/O** yang diisolasi optocoupler, lalu ESP32 meneruskannya ke MQTT dan Node-RED. Latensinya **diukur langsung** di PLC.

```
Node-RED ⇄ Mosquitto ⇄ (WiFi) ⇄ ESP32 ⇄ optocoupler PC817 ⇄ terminal I/O CP1E-E20SDR-A
```

| File/folder | Isi |
|---|---|
| [`JS-IOT-CP1E-jembatan-io.md`](JS-IOT-CP1E-jembatan-io.md) | Jobsheet praktikum: rakit, program, uji fungsi, ukur latensi |
| [`gambar/rangkaian-jembatan.svg`](gambar/rangkaian-jembatan.svg) | Skema rangkaian (varian polaritas COM input 0 V dan +24 V) |
| [`ladder/ladder_cp1e.md`](ladder/ladder_cp1e.md) | Alokasi I/O, program ladder (mnemonik + diagram teks), PLC Settings |
| [`esp32/jembatan_cp1e/jembatan_cp1e.ino`](esp32/jembatan_cp1e/jembatan_cp1e.ino) | Firmware ESP32: MQTT, status dengan interrupt, uji latensi lokal |
| [`node-red/flow-cp1e.json`](node-red/flow-cp1e.json) | Flow Node-RED Dashboard: kontrol, status, uji latensi lokal & end-to-end |
| [`_catatan/`](_catatan/) | Spesifikasi, fakta terverifikasi dari manual W479/W480 |

## Alokasi I/O (final, dicek di manual W479)

| Alamat | Fungsi | Grup COM |
|---|---|---|
| 0.04 | Dari ESP32 kanal A (uji latensi loopback) | COM input bersama |
| 0.05 | Dari ESP32 kanal B (perintah IoT nyalakan lampu) | COM input bersama |
| 0.06 | Saklar lokal (NO) | COM input bersama |
| 0.07 | Tombol STOP lokal (NC) — selalu menang atas IoT | COM input bersama |
| 100.00 | Lampu/beban contoh | COM1 |
| 100.03 | Ke ESP32 kanal A (umpan balik loopback) | COM3 (khusus jembatan) |
| 100.04 | Ke ESP32 kanal B (status lampu) | COM3 (khusus jembatan) |

## ⚠️ Keselamatan
- Rakit dengan **catu AC 220 V PLC dimatikan**. Terminal L1/L2 hanya dikerjakan guru/teknisi.
- **COM3 hanya untuk jembatan**, jangan dipakai beban 220 VAC.
- **GND ESP32 tidak boleh** tersambung ke 0 V 24 V atau rangkaian PLC (isolasi optocoupler).
- E20SDR-A **tidak punya** sumber 24 VDC bawaan → pakai PSU 24 VDC eksternal (bila panel sudah punya PSU 24 V untuk input, pakai yang sama).
- Polaritas COM input harus **mengikuti panel yang sudah ada** (lihat jobsheet).
- IoT hanya untuk monitoring & perintah non-kritis; **STOP lokal selalu menang**.

## Status
- Fakta PLC dicek di manual resmi Omron W479/W480 (oleh wakil, lihat `_catatan/_fakta-w479.md`).
- Firmware dan flow **belum dikompilasi/diuji di perangkat asli**; ukur dan isi tabel pengamatan di jobsheet.
- Latar belakang riset: [`../riset-iot-plc-omron/`](../riset-iot-plc-omron/).
