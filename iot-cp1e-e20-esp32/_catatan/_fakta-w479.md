# Verifikasi Primer Manual Resmi Omron CP1E-E20SDR-A (W479 & W480)

> **Penyusun:** Antigravity (Wakil Ketua)  
> **Untuk:** Claude (`t2`, Ketua) dan tim (`Kimi-1`, `Kimi-2`)  
> **Tanggal:** 20 Desember 2026  
> **Sumber primer yang diperiksa langsung:**
> - **W479:** *SYSMAC CP Series CP1E CPU Unit Hardware User's Manual*, Cat. No. **W479-E1-08** (326 hal. PDF) — `https://files.omron.eu/downloads/latest/manual/en/w479_cp1e_cpu_unit_hardware_users_manual_en.pdf`
> - **W480:** *SYSMAC CP Series CP1E CPU Unit Software User's Manual*, Cat. No. **W480-E1-08** (486 hal. PDF) — `https://files.omron.eu/downloads/latest/manual/en/w480_cp1e_cpu_unit_software_users_manual_en.pdf`

---

## Ringkasan Temuan Kritis untuk Tim

1. **Nomor output sementara di `_spek.md` (`100.02` & `100.03`) SALAH GRUP COM:** `100.02` berada di **COM 2** (`100.01–100.02`), sedangkan `100.03` di **COM 3** (`100.03–100.04`). **Rekomendasi final:** pakai **`100.03` (kanal A) dan `100.04` (kanal B)** pada **COM 3** (grup khusus 2 titik 24 VDC untuk jembatan), sementara lampu contoh tetap di **`100.00`** pada **COM 1** (1 titik mandiri).
2. **`CP1E-E20SDR-A` TIDAK punya sumber 24 VDC bawaan (service power):** **WAJIB** menggunakan adaptor/PSU **24 VDC eksternal** (mis. 24 VDC 1 A).
3. **Input `0.04` & `0.05` masuk grup impedansi `3,3 kΩ` (`7,5 mA`, ON min `17,0 VDC`)** — bukan `4,8 kΩ` (`5 mA`, ON min `14,4 VDC`, yang hanya berlaku untuk `0.08–0.11`). Karena itu, resistor LED sisi ESP32 → PC817 disarankan diturunkan dari **`220 Ω` menjadi `150 Ω`** (atau pastikan PC817 **rank C** CTR 200–400%) agar transistor pasti saturasi penuh pada beban 7,5 mA.
4. **Input Time Constant (`0CH: CIO 0`) mengatur seluruh 12 input `0.00–0.11` bersama** dan **hanya dibaca saat PLC dinyalakan (`When power is turned ON`)** → wajib **power cycle** PLC setelah transfer *PLC Settings* di CX-Programmer!
5. **Hanya ada 1 terminal `COM` untuk semua 12 input:** Bila `COM` disambung ke `0 V` (mode sourcing seperti di spek), maka saklar lokal `0.06` & tombol STOP `0.07` wajib ke `+24 V`. **Peringatan:** jika trainer/panel eksisting user sudah menyambung `COM` ke `+24 V` (mode sinking/NPN), **jangan** menyambung `COM` ke `0 V` (korslet!) — balik transistor PC817 ke mode NPN (`kolektor → input PLC`, `emitor → 0 V`).

---

## (a) Susunan Terminal & Pembagian `COM` Output Relay `CP1E-E20SDR-A`

- **Konstruksi terminal:** Blok terminal **tetap (tidak dapat dilepas / *not removable*)**, ukuran sekrup **M3** (W479 hal. **1-9** / PDF hal. 37; hal. **A-14** / PDF hal. 278).

### 1. Blok Terminal Atas — Catu AC & 12 Input DC (`CIO 0.00`–`0.11`)
*Sumber: W479 hal. **3-5** (PDF hal. 71, Section `3-1-1 E10/14/20(S) or N14/20 CPU Units`) & hal. **A-14** (PDF hal. 278, Section `A-2-1 Wiring Diagrams`).*

| Baris | Kol 1 | Kol 2 | Kol 3 | Kol 4 | Kol 5 | Kol 6 | Kol 7 | Kol 8 | Kol 9 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Atas** | `L1` | `L2/N` | `COM` | `01` | `03` | `05` | `07` | `09` | `11` |
| **Bawah** | `NC` | `⏚ (PE)` | `00` | `02` | `04` | `06` | `08` | `10` | *(kosong)* |

- Catu AC: `L1`, `L2/N` (100–240 VAC), `⏚` (grounding proteksi).
- **Hanya 1 terminal `COM`** untuk seluruh 12 input (`CIO 0.00` s.d. `0.11`).
- **Tidak ada** terminal output `+` / `-` 24 VDC.

### 2. Blok Terminal Bawah — 8 Output Relay (`CIO 100.00`–`100.07`)
*Sumber: W479 hal. **3-6** (PDF hal. 72) & hal. **A-14** (PDF hal. 278).*

| Baris | Kol 1 | Kol 2 | Kol 3 | Kol 4 | Kol 5 | Kol 6 | Kol 7 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **Atas** | `00` | `01` | `02` | `03` | `04` | `05` | `07` |
| **Bawah** | `COM` *(COM 1)* | `COM` *(COM 2)* | `NC` | `COM` *(COM 3)* | `NC` | `COM` *(COM 4)* | `06` |

*(Perhatikan letak fisik `06` ada di baris bawah, tepat di bawah `07`; terminal `NC` tidak terhubung secara internal.)*

### 3. Pembagian 4 Grup `COM` Output Relay (W479 hal. A-14 / PDF hal. 278)

| Grup COM | Posisi Fisik Terminal `COM` | Output yang Berbagi `COM` | Jumlah Titik | Rekomendasi Penggunaan di Proyek |
| :--- | :--- | :--- | :---: | :--- |
| **COM 1** | Bawah `00` | **`100.00`** | **1 titik (mandiri)** | **Beban contoh lampu (`100.00`)** — terisolasi penuh dari grup jembatan |
| **COM 2** | Bawah `01` | **`100.01`, `100.02`** | 2 titik | Beban lain (bebas; jangan dicampur ke jembatan bila dipakai 220 VAC) |
| **COM 3** | Bawah `03` | **`100.03`, `100.04`** | **2 titik** | **KHUSUS JEMBATAN 24 VDC: `100.03` (Kanal A) & `100.04` (Kanal B)** |
| **COM 4** | Bawah `05` | **`100.05`, `100.06`, `100.07`** | 3 titik | Beban lain (bebas; jangan dicampur ke jembatan bila dipakai 220 VAC) |

---

## (b) Sumber 24 VDC Bawaan (*External / Service Power Supply*) pada E20 AC

- **Status pada `CP1E-E20SDR-A`:** **TIDAK ADA (`Not provided`).**
- **Rujukan langsung:**
  - **W479 hal. 1-9 (PDF hal. 37), Section `1-3-1 General Specifications`:** baris *External power supply* (kolom AC power supply): **`Not provided. (CP1E-□10/14/20(S)D□-A)`**. Sumber 24 VDC bawaan (`300 mA`) hanya tersedia pada `CP1E-NA20D□-A`, `CP1E-□30/40/60D□-A`, dan `CP1E-□30/40/60S(1)DR-A` (dengan catatan *3: hanya untuk perangkat input, bukan untuk beban output).
  - **W479 hal. 2-18 (PDF hal. 62), Section `2-4 External Power Supply Capacity`:** *"A 24-VDC external power supply is built into AC-power-supply CPU Units with 30, 40, or 60 I/O points."*
  - **W479 hal. 3-5, 3-6, A-14 (PDF hal. 71, 72, 278):** Tidak ada terminal `+`/`-` 24 VDC pada blok terminal E20.
- **Implikasi:** **Wajib memakai adaptor / PSU 24 VDC eksternal** (misalnya 24 VDC 1 A) untuk mencatu rangkaian input PLC, sisi 24 V optocoupler jembatan, dan beban contoh 24 VDC.

---

## (c) Spesifikasi Input DC `CP1E-E20SDR-A`

*Sumber: W479 hal. **3-13** (PDF hal. 79, Section `3-1-3 Common I/O Specifications`) dan hal. **5-18** (PDF hal. 136, Section `5-3-4 Wiring I/O`).*

| Spesifikasi | `CIO 0.00 – 0.01` | `CIO 0.02 – 0.07` *(termasuk `0.04`, `0.05`)* | `CIO 0.08 – 0.11` |
| :--- | :--- | :--- | :--- |
| **Tegangan input** | 24 VDC (+10% / −15%, yaitu 20,4–26,4 VDC) | 24 VDC (+10% / −15%, yaitu 20,4–26,4 VDC) | 24 VDC (+10% / −15%, yaitu 20,4–26,4 VDC) |
| **Impedansi input** | **3,3 kΩ** | **3,3 kΩ** | **4,8 kΩ** |
| **Arus input tipikal** | **7,5 mA** | **7,5 mA** | **5 mA** |
| **Tegangan / arus ON minimum** | **17,0 VDC min. / 3 mA min.** | **17,0 VDC min. / 3 mA min.** | **14,4 VDC min. / 3 mA min.** |
| **Tegangan / arus OFF maksimum** | **5,0 VDC max. / 1 mA max.** | **5,0 VDC max. / 1 mA max.** | **5,0 VDC max. / 1 mA max.** |
| **Waktu respons ON/OFF (hardware)** | `50 µs max.` *(E□□(S)-type)* | **`50 µs max.`** *(sebagai normal input: + input constant PLC Setup 0–32 ms, default 8 ms)* | **`1 ms max.`** *(+ input constant PLC Setup 0–32 ms, default 8 ms)* |
| **Rangkaian internal** | Seri `3,3 kΩ` + paralel `910 Ω` + `1000 pF` + **optocoupler 2 arah** | Sama (`3,3 kΩ`, optocoupler 2 arah) | Seri `4,8 kΩ` + paralel `750 Ω` + **optocoupler 2 arah** |

- **Sinking dan Sourcing:** **BISA KEDUANYA!**
  - Rangkaian internal memakai **optocoupler dua arah (2 LED antiparalel)** (W479 hal. **3-13**, PDF hal. 79).
  - Diagram resmi W479 hal. **5-18** (PDF hal. 136) secara eksplisit menunjukkan kedua konfigurasi:
    - **Sinking (NPN open-collector):** `COM` → **`+24 V`**, terminal input ditarik ke `0 V`.
    - **Sourcing (PNP):** `COM` → **`0 V`**, terminal input diberi `+24 V`.
  - Karena hanya ada **1 `COM`** untuk `0.00–0.11`, seluruh 12 input harus mengikuti satu polaritas `COM` yang sama.

---

## (d) Spesifikasi & Waktu Respons Output Relay `CP1E-E20SDR-A`

*Sumber: W479 hal. **3-14** (PDF hal. 80, Section `3-1-3 Common I/O Specifications — Output Specifications for Relay Outputs`, `CP1E-□□□□DR-□`).*

| Spesifikasi | Nilai Resmi (W479 hal. 3-14) |
| :--- | :--- |
| **Kapasitas switching maksimum** | `2 A, 250 VAC (cosφ = 1)` · `2 A, 24 VDC` · **`4 A / common`** |
| **Kapasitas switching minimum (beban minimum)** | **`10 mA, 5 VDC`** |
| **Waktu respons ON** | **`15 ms max.`** |
| **Waktu respons OFF** | **`15 ms max.`** |
| **Umur elektrik (beban resistif)** | `200.000 operasi (24 VDC)` |
| **Umur elektrik (beban induktif)** | `70.000 operasi (250 VAC, cosφ = 0,4)` |
| **Umur mekanis** | `20.000.000 operasi` |

*(Catatan uji latensi: 100 sampel ON/OFF hanya memakai 0,05% umur elektrik 200.000 operasi — aman untuk praktikum, tetapi hindari menjalankan loop uji terus-menerus tanpa henti.)*

---

## (e) Pengaturan *Input Time Constant* di CX-Programmer & Grup Input

*Sumber: W480 hal. **7-2** (PDF hal. 104), hal. **7-4** (PDF hal. 106, Section `7-2-3 Input Constant Settings`), dan W479 hal. **1-10** (PDF hal. 38).*

- **Menu di CX-Programmer:**
  1. Di panel kiri (*Project Workspace*), klik ganda **`Settings`** → terbuka jendela **`PLC Settings`**.
  2. Pilih tab **`Input constant`** (tab ke-3, setelah `Startup/CPU Settings` dan `Timings`).
  3. Ubah kolom **`0CH: CIO 0`** (default **`8 ms`**) ke **`No filter (0 ms)`** atau **`1 ms`** (pilihan tersedia: `No filter (0 ms)`, `1 ms`, `2 ms`, `4 ms`, `8 ms`, `16 ms`, `32 ms`).
  4. Lakukan *Transfer to PLC* dengan **mencentang opsi `Settings`** (tersimpan di memori EEPROM internal CPU Unit).
  5. **WAJIB POWER CYCLE (matikan lalu nyalakan ulang daya PLC)!** Menurut W480 hal. **7-4** (*When setting is read by CPU Unit*), pengaturan ini **hanya dibaca saat `When power is turned ON`**. Tanpa power cycle, PLC masih memakai filter default `8 ms`.
- **Grup input yang diatur bersama:** Diatur **per channel (word CIO)**, bukan per bit. Pada `CP1E-E20SDR-A`, **seluruh 12 input bawaan (`CIO 0.00` s.d. `CIO 0.11`) berada di `0CH: CIO 0` sehingga diatur bersama sekaligus**.
  - *Catatan praktis:* Saat `0CH: CIO 0` diset `0 ms`, saklar mekanik lokal (`0.06`) dan tombol STOP (`0.07`) juga tidak memakai filter hardware sehingga rentan pantulan kontak (*bouncing*). Gunakan `0 ms` atau `1 ms` saat percobaan ukur latensi, dan `1 ms`–`4 ms` (atau `8 ms` default) jika hanya mengutamakan kekebalan noise pada tombol mekanik.

---

## (f) Fungsi Khusus Input `0.00`–`0.03` (dan `0.04`–`0.07`) pada `CP1E-E20SDR-A`

*Sumber: W480 hal. **8-2** (PDF hal. 120), hal. **8-6** (PDF hal. 124, Section `8-3-3 Allocating Built-in Input Terminals`, kolom `E20(S)`), hal. **11-4** (PDF hal. 148), dan W479 hal. **1-10** (PDF hal. 38).*

Pada `CP1E-E20SDR-A` (E-type, 6 HSC 10 kHz, 6 interrupt/quick-response, tanpa pulse output):

| Terminal | Fungsi Normal | Fungsi Interrupt / Quick-Response | Fungsi High-Speed Counter (HSC) |
| :--- | :--- | :--- | :--- |
| **`0.00`** | Normal input 0 | *(Tidak ada)* | HSC 0 (`Increment` / `Phase A` / `Up` / `Pulse`) |
| **`0.01`** | Normal input 1 | *(Tidak ada)* | HSC 1 (`Increment` / `Pulse`) atau HSC 0 (`Phase B` / `Down`) |
| **`0.02`** | Normal input 2 | Interrupt `IN2` / Quick-response 2 | HSC 2 (`Increment`) / HSC 1 (`Phase A` / `Up`) / HSC 0 (`Direction`) |
| **`0.03`** | Normal input 3 | Interrupt `IN3` / Quick-response 3 | HSC 1 (`Phase B` / `Down` / `Direction`) |
| **`0.04`** | Normal input 4 | Interrupt `IN4` / Quick-response 4 | HSC 3 (`Increment`) / HSC 0 (`Phase Z` / `Reset`) |
| **`0.05`** | Normal input 5 | Interrupt `IN5` / Quick-response 5 | HSC 4 (`Increment`) / HSC 1 (`Phase Z` / `Reset`) |
| **`0.06`** | Normal input 6 | Interrupt `IN6` / Quick-response 6 | HSC 5 (`Increment`) |
| **`0.07`** | Normal input 7 | Interrupt `IN7` / Quick-response 7 | *(Tidak ada)* |
| **`0.08–0.11`** | Normal input 8–11 | *(Tidak ada — murni Normal Input)* | *(Tidak ada)* |

- **Kesimpulan pemilihan `0.04` & `0.05`:** Selama fungsi HSC dan Interrupt tidak diaktifkan di *PLC Settings*, `0.04` dan `0.05` bekerja sebagai Normal Input **sekaligus** memiliki waktu respons hardware **`50 µs max.`** (jauh lebih cepat dibanding `0.08–0.11` yang `1 ms max.`), dan tetap menyisakan `0.00–0.03` untuk HSC 0/1. Pilihan `0.04` & `0.05` **tepat untuk target latensi rendah**, dengan syarat perhitungan optocoupler memakai impedansi **3,3 kΩ / 7,5 mA / ON min 17,0 VDC**.

---

## Evaluasi Kritis Rancangan Rangkaian di `_catatan/_spek.md`

| Bagian Rancangan | Penilaian | Analisis Teknis & Rekomendasi |
| :--- | :--- | :--- |
| **1. Isolasi galvanis 2 arah dengan PC817 (GND ESP32 terpisah dari 0 V 24 V & AC)** | **BENAR & AMAN** | PC817 memiliki isolasi optis tinggi (tipikal 5 kVrms) dan $V_{CEO}$ ≥ 35 V (80 V pada seri baru PC817X/EL817), aman untuk 24 VDC (+10% = 26,4 V). Pastikan tidak ada jumper antara `GND` ESP32 dan `0 V` 24 VDC. |
| **2. Pilihan output `100.02` & `100.03`** | **SALAH GRUP COM — WAJIB UBAH** | `100.02` di **COM 2**, `100.03` di **COM 3** (W479 hal. A-14). **Ubah ke `100.03` (Kanal A) & `100.04` (Kanal B)** pada **COM 3** (grup 2 titik khusus jembatan 24 VDC). Lampu contoh `100.00` di **COM 1** (1 titik mandiri). |
| **3. Arah ESP32 → PLC: `220 Ω` + PC817 rank B/C ke `0.04`/`0.05`** | **PERLU PERBAIKAN (MARGIN TIPIS)** | Tidak berbahaya, namun `0.04`/`0.05` berimpedansi **3,3 kΩ** (`7,5 mA` tipikal, **ON min `17,0 VDC`**). Dengan `220 Ω`, arus LED $I_F$ tipikal `(3,2−1,2)/220 = 9,1 mA` dan *worst-case* `(2,8−1,4)/220 = 6,4 mA`. Pada PC817 rank B (CTR min 130% diukur di $V_{CE}=5\text{ V}$, bukan saturasi), margin untuk menjenuhkan `7,5 mA` agar $V_{in} \ge 17\text{ V}$ terlalu sempit — apalagi jika siswa mendapat PC817 tanpa rank jelas (rank A cuma 80–160%). **Rekomendasi:** turunkan resistor dari `220 Ω` ke **`150 Ω` (0,25 W)** → $I_F$ tipikal **`13,3 mA`** (*worst-case* ~9–10 mA; masih jauh di bawah batas pin ESP32 & batas 50 mA LED PC817), tetap gunakan **PC817 rank B atau C** (diutamakan **rank C**, CTR 200–400%). *(Jika terpaksa pakai `220 Ω` & PC817 biasa, alternatifnya pindah ke `0.08`/`0.09` yang `4,8 kΩ / 5 mA / ON min 14,4 V` dengan tambahan respons hardware ~1 ms).* |
| **4. Polaritas `COM` input → `0 V` (Kolektor PC817 → `+24 V`, Emitor → `0.04`/`0.05`)** | **SAH SECARA LISTRIK — ADA RISIKO PANEL EKSISTING** | Secara kelistrikan **sah & aman**: input CP1E bidirectional (W479 hal. 3-13, 5-18) dan basis PC817 digerakkan optis sehingga mode *sourcing* tetap jenuh ($V_{CE(sat)} \approx 0,1\text{–}0,2\text{ V}$). **Peringatan penting:** (1) Saklar lokal `0.06` & tombol STOP NC `0.07` wajib tersambung ke **`+24 V`**; (2) **Wajib periksa kabel panel PLC user sebelum menyambung!** Jika panel/trainer SMK sudah memasang `COM` input ke **`+24 V`** (mode NPN/sinking), jangan pernah sambungkan `COM` ke `0 V` karena akan **hubung singkat 24 VDC**! Bila `COM` sudah `+24 V`, cukup balik sisi transistor PC817 menjadi mode **sinking/NPN** (`Kolektor → 0.04/0.05`, `Emitor → 0 V`). |
| **5. Arah PLC → ESP32: `2,2 kΩ 0,5 W` → LED PC817; `10 kΩ` pull-up ke `3,3 V` → `GPIO32/33`** | **BAIK & AMAN** | Arus kontak relay `I = (24 − 1,2) / 2200 = 10,4 mA` (memenuhi beban minimum `10 mA 5 VDC` di W479 hal. 3-14); daya resistor `0,24 W` (aman dengan rating **0,5 W** — **jangan pakai 0,25 W** karena terlalu mepet & panas). *Catatan kecil:* bila tegangan adaptor turun ke 23 V + toleransi resistor +5%, arus bisa ~9,4 mA; `1,8 kΩ 0,5 W` (atau `1 W`) memberi margin nyaman `12,7 mA / 0,29 W`, namun `2,2 kΩ 0,5 W` tetap dapat diterima. Sisi ESP32 hanya butuh `0,33 mA` (`3,3 V / 10 kΩ`), sehingga PC817 pasti saturasi penuh (`LOW` = output PLC ON). `GPIO32`/`GPIO33` bukan strapping pin dan aman untuk interrupt. |
| **6. Keamanan boot ESP32 (`GPIO26`/`GPIO27`)** | **AMAN** | `GPIO26` & `GPIO27` bukan strapping pin ESP32 dan tidak mengeluarkan pulsa HIGH saat boot, sehingga LED PC817 tetap mati dan input PLC tetap OFF saat ESP32 menyala/reset. |
