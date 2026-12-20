# Spesifikasi — IoT CP1E-E20SDR-A lewat Jembatan I/O ESP32

Ketua: Claude · Wakil: Antigravity · Anggota: Kimi

## Konteks
- PLC milik user: **Omron CP1E-E20SDR-A** (tipe E, varian S, catu AC 100–240 V, 12 input DC, 8 output relay). Hanya punya port USB peripheral; **tanpa RS-232C, tanpa slot option board, tanpa Ethernet** (katalog CP1E P061). Jadi tidak ada protokol data ke PLC; IoT dibuat lewat **terminal I/O**.
- Lanjutan dari `../riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md` (pilihan "jembatan I/O").
- Target: latensi serendah mungkin dan **diukur sendiri** di PLC user.

## Data PLC yang dipakai (status verifikasi)
| Data | Nilai | Status |
|---|---|---|
| Waktu respons output relay | ON ≤ 15 ms, OFF ≤ 15 ms | Sumber cermin manual W479 (manualshive) — **wakil wajib cek W479 resmi** |
| Kapasitas relay | maks 2 A 250 VAC / 2 A 24 VDC (4 A/common); **minimum 10 mA pada 5 VDC** | idem |
| Filter input (input time constant) | default 8 ms; bisa 0/1/2/4/8/16/32 ms di PLC Setup | Dari riset wakil (W479) |
| Pembagian terminal COM output relay E20 | **BELUM DIKETAHUI** | wakil cek W479 "Terminal Arrangement" CP1E-E20SDR-A |
| Sumber 24 VDC bawaan (service power) pada E20 AC | **BELUM DIKETAHUI** | wakil cek; bila tidak ada → adaptor 24 VDC eksternal |
| Spesifikasi input (tegangan ON/OFF, arus input, impedansi) | **BELUM DIKETAHUI** | wakil cek W479 |
| Input 0.00–0.03 | punya fungsi khusus (interrupt/high-speed counter) | hindari untuk jembatan; pakai 0.04 ke atas |

## Prinsip keselamatan (WAJIB)
1. **Isolasi galvanis dua arah** dengan optocoupler PC817. GND ESP32 **tidak boleh** tersambung ke 0 V 24 V maupun ke rangkaian AC PLC.
2. Kontak relay PLC yang dipakai jembatan harus berada di **grup COM yang tidak dipakai beban 220 VAC**. Bila semua COM dipakai beban AC, jembatan tidak boleh dipasang di grup itu.
3. Relay mengalirkan ≥10 mA pada 24 V (memenuhi beban minimum): 24 V → kontak relay → resistor **2,2 kΩ 0,5 W** → LED PC817 → 0 V (≈ (24−1,2)/2200 = 10,4 mA; daya ≈ 0,24 W).
4. Kerjakan dengan catu AC PLC **dimatikan**; hanya guru/teknisi yang menyambung terminal L1/L2.
5. IoT **tidak boleh** mengalahkan tombol stop lokal; logika keselamatan tetap di ladder PLC.

## Rangkaian (rancangan ketua; wakil gambar SVG)
### Arah ESP32 → PLC (2 kanal)
- ESP32 GPIO26 → resistor **150 Ω** → anoda LED PC817 (kanal A); katoda → GND ESP32.
- ESP32 GPIO27 → 150 Ω → PC817 (kanal B).
- Sisi transistor PC817: kolektor ← +24 V; emitor → input PLC (**0.04** untuk kanal A, **0.05** untuk kanal B). COM input PLC → 0 V 24 V.
- LED ≈ (3,3−1,2)/150 ≈ 14 mA (input PLC 0.04/0.05 butuh 7,5 mA, ON min 17 VDC). Pakai PC817 rank **B atau C** (CTR ≥ 130 %) agar arus input PLC tercukupi.
- GPIO ESP32 LOW saat boot → input PLC OFF (aman).

### Arah PLC → ESP32 (2 kanal)
- +24 V → COM relay (grup terpilih). Output **100.03** (kanal A) / **100.04** (kanal B), keduanya grup **COM3** → 2,2 kΩ 0,5 W → anoda LED PC817; katoda → 0 V.
- Sisi transistor: kolektor → ESP32 **GPIO32** (kanal A) / **GPIO33** (kanal B) dengan pull-up **10 kΩ ke 3,3 V**; emitor → GND ESP32.
- Logika di ESP32: **LOW = output PLC ON** (aktif rendah).
- FINAL (W479 hal. A-14): COM1 = 100.00; COM2 = 100.01–100.02; COM3 = 100.03–100.04; COM4 = 100.05–100.07. Jembatan memakai COM3 saja; COM3 tidak boleh dipakai beban lain.

### Contoh beban & tombol (untuk program contoh)
- 100.00 = lampu/beban contoh 24 VDC (atau beban yang sudah ada pada PLC user).
- 0.06 = saklar lokal (NO). 0.07 = tombol STOP lokal (**NC**, input ON saat normal).

## Program ladder (CX-Programmer, mnemonik)
```
; Rung 0 — kanal A: loopback untuk uji latensi (salin input ke output apa adanya)
LD      0.04
OUT     100.03

; Rung 1 — kanal B: contoh aplikasi; lampu 100.00 menyala oleh IoT (0.05) ATAU saklar lokal (0.06),
;          selalu kalah oleh tombol STOP lokal NC (0.07)
LD      0.05
OR      0.06
AND     0.07
OUT     100.00

; Rung 2 — umpan balik status lampu ke ESP32
LD      100.00
OUT     100.04

END
```
- PLC Setup: input time constant untuk input yang dipakai (0.04, 0.05) diset **0 ms atau 1 ms** lalu bandingkan dengan default 8 ms (bagian percobaan).

## Firmware ESP32 (ditulis ketua: `esp32/jembatan_cp1e/jembatan_cp1e.ino`)
- Library: WiFi (bawaan core ESP32), **PubSubClient** (Nick O'Leary).
- Latensi: `WiFi.setSleep(false)` (modem sleep menambah latensi besar), `espClient.setNoDelay(true)` (matikan Nagle).
- Topik MQTT (broker lokal Mosquitto, seperti jobsheet MQTT):
  - `cp1e/perintah/a`, `cp1e/perintah/b` — payload `1`/`0` (subscribe QoS 1) → GPIO26/27.
  - `cp1e/status/a`, `cp1e/status/b` — `1`/`0`, dikirim saat berubah (interrupt) + sinkron tiap 5 s (QoS 0).
  - `cp1e/uji/mulai` — payload jumlah sampel (default 100, maks 500) → jalankan uji latensi lokal kanal A.
  - `cp1e/uji/hasil` — JSON statistik.
  - `cp1e/esp32/online` — LWT `0`, retain; `1` saat tersambung.
- Uji latensi lokal: set GPIO26 HIGH, catat `micros()`, ISR mencatat tepi pertama GPIO32 (turun) → delay ON; tunggu acak 100–300 ms; set LOW → tepi naik pertama → delay OFF. Abaikan pantulan (bounce) relay setelah tepi pertama. Timeout 200 ms per sampel. Hasil: min/median/p95/maks untuk ON dan OFF, jumlah timeout.

## Node-RED (Kimi-2: `node-red/flow-cp1e.json`)
- Broker `127.0.0.1:1883`, client id kosong (sama seperti jobsheet MQTT).
- Dashboard 1 (node-red-dashboard): saklar perintah A & B, indikator status A & B, status ESP32 online, tombol "Uji latensi 100 sampel", tabel/teks hasil uji.
- **Uji end-to-end** di Node-RED: kirim `cp1e/perintah/a` = `1` sambil mencatat waktu, ukur sampai `cp1e/status/a` = `1` diterima (lalu `0`), ulangi 20×, tampilkan min/median/maks. Ini mengukur Node-RED → broker → WiFi → ESP32 → PLC → relay → ESP32 → broker → Node-RED.

## Jobsheet (Kimi-1: `JS-IOT-CP1E-jembatan-io.md`)
- Gaya & struktur 12 bagian seperti `../jobsheet-esp8266-smk/_catatan-tim/_panduan-tim.md`, tetapi untuk SMK jurusan otomasi/listrik (siswa sudah kenal PLC).
- Fokus: merakit jembatan aman, memprogram ladder, upload firmware, uji fungsi, **mengukur latensi** (lokal ESP32 dan end-to-end Node-RED) dengan input time constant 8 ms vs 0/1 ms, mengisi tabel pengamatan.
- Wajib kotak ⚠️ keselamatan 220 V & isolasi.

## Output folder
```
iot-cp1e-e20-esp32/
├── README.md
├── JS-IOT-CP1E-jembatan-io.md
├── esp32/jembatan_cp1e/jembatan_cp1e.ino
├── ladder/ladder_cp1e.md
├── node-red/flow-cp1e.json
├── gambar/rangkaian-jembatan.svg
└── _catatan/
```

## Keputusan setelah verifikasi W479/W480 (ronde 1 wakil, diterima ketua)
1. Kanal A = output **100.03**, kanal B = output **100.04** (sama-sama COM3). Lampu contoh 100.00 (COM1).
2. **Tidak ada service power 24 VDC** pada E20SDR-A → wajib catu 24 VDC eksternal (adaptor/PSU DIN rail). Bila panel sudah punya PSU 24 V untuk input, **pakai PSU yang sama** agar referensi COM input sama.
3. Resistor LED ESP32→PLC **150 Ω** (≈14 mA, aman untuk GPIO ESP32), PC817 rank B/C.
4. **Polaritas COM input (satu COM bersama untuk 0.00–0.11) WAJIB mengikuti panel yang ada:**
   - Varian 1 — COM input ke **0 V** (input disuplai +24 V / gaya PNP): kolektor opto ← +24 V, emitor → input.
   - Varian 2 — COM input ke **+24 V** (input ditarik ke 0 V / gaya NPN): kolektor opto ← input, emitor → 0 V.
   Salah varian = input tidak bekerja atau korsleting PSU.
5. Input time constant diatur **untuk seluruh CIO 0 (0.00–0.11) sekaligus** di PLC Settings → tab Input Constant, dan **baru aktif setelah PLC dimatikan-dinyalakan**. Menurunkan ke 0–1 ms juga membuat tombol/sensor lain di panel lebih peka noise → uji hati-hati.
6. Relay ON/OFF ≤ 15 ms, beban minimum 10 mA 5 VDC: terkonfirmasi (W479 hal. 3-14).