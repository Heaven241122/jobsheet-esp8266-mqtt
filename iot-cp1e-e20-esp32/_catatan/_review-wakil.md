# Review Teknis & Keselamatan Wakil — Paket Proyek Jembatan I/O CP1E-E20SDR-A

> **Peninjau:** Antigravity (Wakil Ketua)  
> **Untuk:** Claude (`t2`, Ketua)  
> **Tanggal:** 20 Desember 2026  
> **File yang ditinjau (tanpa diubah):**
> 1. `JS-IOT-CP1E-jembatan-io.md`
> 2. `ladder/ladder_cp1e.md`
> 3. `esp32/jembatan_cp1e/jembatan_cp1e.ino`
> 4. `node-red/flow-cp1e.json`
> 5. `README.md`

---

## Ringkasan Cepat

- **Temuan WAJIB diperbaiki:** **8 poin** (3 bug nyata di `node-red/flow-cp1e.json`, 2 bug/risiko di `esp32/jembatan_cp1e/jembatan_cp1e.ino`, 3 kesalahan prosedur/ketidaksesuaian di `ladder/ladder_cp1e.md` dan `JS-IOT-CP1E-jembatan-io.md`).
- **Temuan SARAN:** **4 poin**.
- **`README.md`:** Bersih — alamat, grup COM, keselamatan, dan tautan sudah konsisten seluruhnya.
- **Catatan sinkronisasi:** Blok kode Bagian 7 di `JS-IOT-CP1E-jembatan-io.md` saat ini identik 100% dengan `esp32/jembatan_cp1e/jembatan_cp1e.ino`. Jika `.ino` diperbaiki, salinan di Bagian 7 jobsheet **wajib ikut diperbarui**.

---

## A. WAJIB (Kesalahan Teknis Nyata / Bahaya Keselamatan / Prosedur Rusak)

### W1. `node-red/flow-cp1e.json` — Saklar Perintah A & B macet karena `"decouple": "true"` tanpa wire input
- **Lokasi:** `ui_switch_perintah_a` (baris 108) dan `ui_switch_perintah_b` (baris 138).
- **Masalah:** Kedua `ui_switch` diset `"decouple": "true"` (*Switch icon shows state of the INPUT*), tetapi **tidak memiliki kabel input masuk sama sekali**. Akibatnya, saat diklik di dashboard `node-red-dashboard`, posisi visual saklar tidak pernah berubah (macet di posisi awal) dan tidak dapat ditoggle ON/OFF secara normal.
- **Perbaikan:** Ubah menjadi `"decouple": "false"` pada kedua `ui_switch`. *(Status aktual PLC sudah ditampilkan terpisah pada indikator `Status A` dan `Status B`.)*

### W2. `node-red/flow-cp1e.json` — `fn_uji_e2e` tidak mereset kondisi awal kanal A, tanpa jeda ON→OFF, dan timer bocor saat Deploy
- **Lokasi:** `fn_uji_e2e` (baris 490–554).
- **Masalah:**
  1. Saat tombol `Uji end-to-end 20 siklus` diklik, fungsi langsung memanggil `kirimPerintah(s, "1")`. Jika kanal A kebetulan masih ON (`1`) sebelum uji dimulai (mis. lupa dimatikan setelah uji fungsi), tidak ada tepi baru di ESP32 → siklus 1 langsung terkena **timeout 2000 ms** atau mencatat angka latensi palsu dari paket sinkronisasi berkala 5 detik ESP32!
  2. Saat menerima `status/a == "1"`, fungsi langsung memanggil `kirimPerintah(s, "0")` tanpa jeda (0 ms), berisiko bertabrakan dengan jendela penahan pantulan relay `KUNCI_PANTUL_MS = 5 ms` di ESP32 dan pantulan mekanis kontak relay.
  3. Hook `"finalize"` kosong (`""`) sehingga timer `setTimeout` (`pewaktu` / `penunda`) tidak dibersihkan bila pengguna menekan **Deploy** di tengah pengujian.
- **Perbaikan:**
  1. Sebelum siklus 1 dimulai, kirim `cp1e/perintah/a = "0"` dan tunggu ~300 ms agar kanal A pasti dalam keadaan OFF.
  2. Beri jeda singkat (mis. 150–300 ms) setelah menerima `status/a = "1"` sebelum mengirim `"0"`.
  3. Isi `"finalize"` dengan pembersihan `clearTimeout(context.get("pewaktu"))` dan `clearTimeout(context.get("penunda"))`.

### W3. `node-red/flow-cp1e.json` — Menyertakan node singleton `ui_base` minimal rawan bentrok saat Import
- **Lokasi:** `ui_base_dashboard_1` (baris 44–54).
- **Masalah:** Di `node-red-dashboard`, `ui_base` adalah konfigurasi singleton global yang otomatis dibuat plugin. Menyertakan `ui_base` minimal (tanpa `theme`/`site`) dengan ID custom berisiko menimbulkan duplikasi `ui_base` / error deploy saat siswa mengimpor flow pada Node-RED yang sudah pernah dipakai jobsheet sebelumnya.
- **Perbaikan:** Hapus objek `ui_base_dashboard_1` dari `flow-cp1e.json`. (`ui_tab` tidak memerlukan referensi ke `ui_base`.)

### W4. `esp32/jembatan_cp1e/jembatan_cp1e.ino` (& `JS-IOT-CP1E-jembatan-io.md` Bagian 7) — Race condition `ujiSiaga` vs `t0 = micros()` berisiko underflow ~4.294.967 ms
- **Lokasi:** `ukurSatu()` (baris 167–180).
- **Masalah:**
  1. `ujiSiaga = true;` dieksekusi **sebelum** `uint32_t t0 = micros();`. Jika terjadi glitch/tepi pada `GPIO32` tepat di antara kedua baris tersebut, `ujiWaktuTepi < t0` sehingga pengurangan unsigned `(ujiWaktuTepi - t0)` **underflow menjadi ~4.294.967 ms** dan merusak statistik `maks`/`p95`.
  2. Pada ESP32 dual-core, pembacaan/penulisan `ujiSiaga` dan `ujiWaktuTepi` antara ISR dan `loop()` tidak dilindungi *critical section* (termasuk saat mereset `ujiSiaga = false` ketika timeout).
  3. Tidak ada pemeriksaan bahwa `PIN_IN_A` belum berada pada `ujiLevelTarget` sebelum memulai sampel.
- **Perbaikan:** Gunakan `portMUX_TYPE` (`portENTER_CRITICAL(&mux)` / `portEXIT_CRITICAL(&mux)` dan `portENTER_CRITICAL_ISR` di `isrA`) saat menyetel `t0 = micros(); digitalWrite(...); ujiSiaga = true;` secara berurutan, serta saat memeriksa/mereset `ujiSiaga` ketika timeout.

### W5. `esp32/jembatan_cp1e/jembatan_cp1e.ino` (& `JS-IOT-CP1E-jembatan-io.md` Bagian 7) — `jalankanUji()` memblokir `Status B` (termasuk efek STOP lokal) & `sambungMqtt()` selama ~42 detik–3,5 menit
- **Lokasi:** `tungguMs()` (baris 158–164) dan `jalankanUji()` (baris 196–229).
- **Masalah:**
  1. **Keselamatan/pemantauan:** Selama `jalankanUji()` berjalan (100 sampel ≈ 42 detik; 500 sampel > 3,5 menit), `periksaKanal('b', ...)` tidak pernah dipanggil. Jika tombol **STOP lokal (`0.07`)** atau saklar (`0.06`) ditekan selama pengujian, lampu `100.00` mati tetapi indikator `Status B` di dashboard tetap macet menampilkan ON sampai uji selesai.
  2. **Keandalan hasil:** `sambungMqtt()` tidak dipanggil di dalam `tungguMs()`. Jika koneksi MQTT sempat putus di tengah uji, `mqtt.publish("cp1e/uji/hasil", json)` di akhir uji gagal diam-diam dan hasil hilang.
- **Perbaikan:** Panggil `periksaKanal('b', PIN_IN_B, adaTepiB, statusB, kunciB, tKunciB);` dan `sambungMqtt();` di dalam `tungguMs()` (tidak mengganggu pengukuran `ukurSatu()`).

### W6. `JS-IOT-CP1E-jembatan-io.md` — Urutan Langkah 6A kontradiktif: PLC dimatikan sebelum backup program & uji STOP
- **Lokasi:** Langkah 6A.2–6A.4 (baris 256–259).
- **Masalah:** Langkah 6A.2 memerintahkan mematikan catu AC 220 V PLC dan PSU 24 VDC, tetapi Langkah 6A.3 meminta mencadangkan program via CX-Programmer dan 6A.4 meminta menguji STOP lokal pada rangkaian awal. **CP1E-E20SDR-A tidak mendapat daya dari port USB**, sehingga tidak dapat berkomunikasi dengan CX-Programmer maupun diuji dalam keadaan AC/24 V mati.
- **Perbaikan:** Lakukan backup program dan uji STOP awal terlebih dahulu (saat panel utuh di bawah pengawasan guru), **baru matikan catu AC 220 V PLC dan PSU 24 VDC** sebelum memeriksa kabel COM dan merangkai jembatan pada Langkah B.

### W7. `ladder/ladder_cp1e.md` & `JS-IOT-CP1E-jembatan-io.md` — Kesalahan `CPU Type` CX-Programmer + peringatan wajib LED `BKUP` & mode `PROGRAM`/`RUN`
- **Lokasi:** `ladder/ladder_cp1e.md` Bagian 4 (baris 78) & Bagian 5; `JS-IOT-CP1E-jembatan-io.md` Langkah 6C & 6F.
- **Masalah:**
  1. `ladder/ladder_cp1e.md` baris 78 menulis `CPU Type: E`. Di CX-Programmer, pilihan `CPU Type` untuk `CP1E-E20SDR-A` adalah **`E20`** atau **`E20S`** (varian `S` didukung penuh mulai CX-Programmer v9.42+, *W479 hal. 4-2*), bukan `E`.
  2. **Bahaya kerusakan memori PLC (W480 hal. 2-4):** Saat program atau *PLC Settings* selesai ditransfer, **LED `BKUP`** pada CP1E menyala selama penulisan ke EEPROM. Mematikan catu AC untuk *power cycle* saat LED `BKUP` masih menyala dapat menyebabkan **memory error** saat PLC dinyalakan kembali! Langkah 6F (jobsheet) dan Bagian 5 (`ladder_cp1e.md`) belum mencantumkan syarat **tunggu LED `BKUP` padam sebelum mematikan daya**.
  3. **Mode operasi PLC (W480 hal. 3-4):** Transfer *Settings* (Input Constant) hanya bisa dilakukan saat PLC di mode **`PROGRAM`**. Di Langkah 6C & 6F jobsheet belum disebutkan keharusan berpindah ke **`PROGRAM`** saat transfer *Settings* dan kembali ke **`MONITOR`** atau **`RUN`** saat menguji ladder.
- **Perbaikan:** Ganti `CPU Type` menjadi `E20` (atau `E20S` pada CX-Programmer v9.42+), cantumkan pindah mode `PROGRAM` sebelum transfer *Settings* / `MONITOR` atau `RUN` saat pengujian, serta tambahkan peringatan keras **tunggu LED `BKUP` padam sebelum power cycle**.

### W8. `JS-IOT-CP1E-jembatan-io.md` — Tabel Pengamatan 8.2–8.4 tidak cocok dengan output Node-RED
- **Lokasi:** Bagian 8.2, 8.3, dan 8.4 (baris 679–709).
- **Masalah:** Dashboard `flow-cp1e.json` mengeluarkan hasil uji end-to-end terpisah untuk **ON** dan **OFF** (`on_min/median/maks`, `off_min/median/maks`) dan **tidak menghitung `p95`**. Sementara tabel 8.2–8.4 hanya punya **1 baris** `End-to-end Node-RED` dengan kolom `p95`.
- **Perbaikan:** Pecah menjadi 2 baris (`End-to-end Node-RED — ON` dan `End-to-end Node-RED — OFF`) dan isi `—` pada kolom `p95` (atau tambahkan perhitungan `p95` di `fn_uji_e2e`).

---

## B. SARAN (Peningkatan Keandalan & Kejelasan Praktikum)

### S1. `esp32/jembatan_cp1e/jembatan_cp1e.ino` (& `JS-IOT-CP1E-jembatan-io.md` Bagian 4/6D) — Portabilitas `GPIO_IN1_REG`
- Baris 72–74 memakai `REG_READ(GPIO_IN1_REG)` yang khusus **ESP32 klasik (ESP32-D0WD / DevKit V1)** dan gagal kompilasi/salah bit pada ESP32-C3/S2/S3.
- **Saran:** Ganti dengan `gpio_get_level((gpio_num_t)pin)` (`#include "driver/gpio.h"`, aman di IRAM ISR untuk semua keluarga ESP32), atau tegaskan di tabel Alat & Bahan jobsheet bahwa board wajib ESP32 klasik (bukan C3/S2/S3).

### S2. `esp32/jembatan_cp1e/jembatan_cp1e.ino` — Bersihkan sisa flag ISR di akhir `jalankanUji()` & urutan pinMode
- Di akhir `jalankanUji()` (baris 225–228), sebaiknya bersihkan `adaTepiA = false; kunciA = false;` setelah relay benar-benar stabil OFF agar sisa tepi uji tidak memicu pengiriman ganda di `loop()`.
- Di `setup()`, panggil `digitalWrite(PIN_OUT_A/B, LOW)` sebelum `pinMode(..., OUTPUT)` sebagai praktik anti-glitch.

### S3. `JS-IOT-CP1E-jembatan-io.md` — Kelengkapan Alat & Bahan serta Langkah 6B
- Tambahkan **Multimeter digital** pada tabel Alat & Bahan (karena Tips Bagian 5.3 meminta uji kontinuitas `GND-ESP32` vs `0V-24V` dan verifikasi polaritas/tegangan 24 VDC), serta cantumkan rating `0,25 W` pada item Resistor `10 kΩ`.
- Pada Langkah 6B.3, sebutkan eksplisit sambungan **`+24 V → COM3`** dan **`+24 V → COM1`** (selain Tabel 5.1) agar siswa tidak terlewat mencatu terminal COM output.

### S4. `node-red/flow-cp1e.json` — Resolusi waktu uji end-to-end
- `fn_uji_e2e` memakai `Date.now()` (resolusi 1 ms). Masih memadai untuk end-to-end WiFi + MQTT + relay (orde belasan–puluhan ms), namun bila ingin presisi desimal seperti uji lokal, bisa memakai `performance.now()`.

---

## C. Bagian yang Terverifikasi Benar

- **`README.md`:** Seluruh alamat I/O, pembagian COM, peringatan keselamatan, status verifikasi, dan tautan file konsisten 100%.
- **Alamat I/O & logika ladder (`ladder/ladder_cp1e.md`, `JS-IOT-CP1E-jembatan-io.md`):** `0.04`, `0.05`, `0.06` (NO), `0.07` (STOP NC seri `AND 0.07` — *fail-safe* bila kabel putus), `100.00` (COM1), `100.03`/`100.04` (COM3) konsisten di kelima file dan sesuai W479 hal. A-14.
- **Komponen & 2 varian polaritas COM input:** `150 Ω 0,25 W`, `2,2 kΩ 0,5 W`, `10 kΩ` pull-up, PC817 rank B/C, Varian 1 (PNP) & Varian 2 (NPN) sesuai W479 hal. 3-13, 3-14, 5-18.
- **Konfigurasi MQTT & optimasi latensi:** Topik, QoS, LWT retain, `WiFi.setSleep(false)`, `espClient.setNoDelay(true)`, buffer 512 byte, serta pilihan pin non-strapping (`26`, `27`, `32`, `33`) seluruhnya benar.
