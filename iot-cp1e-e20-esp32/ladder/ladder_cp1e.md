# Program Ladder CP1E-E20SDR-A — Jembatan I/O ESP32

Dokumen ini memakai alokasi final hasil verifikasi W479/W480. Program terdiri atas loopback kanal A untuk uji latensi, kontrol lampu kanal B dengan prioritas STOP lokal, dan umpan balik status lampu ke ESP32.

## 1. Alokasi I/O final

| Jenis | Alamat | Fungsi | Grup COM | Keterangan |
|---|---|---|---|---|
| Input | **0.04** | Jembatan A: perintah dari ESP32 untuk loopback uji latensi | COM input bersama untuk CIO 0 (`0.00–0.11`) | Normal input; jangan aktifkan fungsi HSC/Interrupt pada input ini |
| Input | **0.05** | Perintah IoT B dari ESP32 | COM input bersama untuk CIO 0 (`0.00–0.11`) | Normal input; jangan aktifkan fungsi HSC/Interrupt pada input ini |
| Input | **0.06** | Saklar lokal NO untuk menyalakan lampu | COM input bersama untuk CIO 0 (`0.00–0.11`) | Kontak NO memberi input ON saat saklar ditutup |
| Input | **0.07** | Tombol STOP lokal NC | COM input bersama untuk CIO 0 (`0.00–0.11`) | Input ON saat kondisi normal; menjadi OFF saat STOP ditekan atau rangkaian NC terbuka |
| Output relay | **100.00** | Lampu/beban contoh 24 VDC | **COM1** | Satu titik mandiri; terpisah dari grup jembatan |
| Output relay | **100.03** | Umpan balik A ke ESP32 | **COM3** | Loopback langsung dari `0.04` |
| Output relay | **100.04** | Umpan balik B ke ESP32 | **COM3** | Mengikuti keadaan output lampu `100.00` setelah logika STOP |

Pembagian output relay menurut W479 hal. A-14:

- **COM1:** `100.00`.
- **COM2:** `100.01–100.02`.
- **COM3:** `100.03–100.04`, khusus jembatan 24 VDC.
- **COM4:** `100.05–100.07`.

## 2. Mnemonik CX-Programmer

```text
; Rung 0 — Kanal A: loopback untuk uji latensi
LD      0.04
OUT     100.03

; Rung 1 — Kanal B: IoT ATAU saklar lokal, dengan STOP NC seri
LD      0.05
OR      0.06
AND     0.07
OUT     100.00

; Rung 2 — Umpan balik status lampu ke ESP32
LD      100.00
OUT     100.04

END
```

## 3. Gambar ladder ASCII dan penjelasan rung

Kontak `┤ ├` adalah kontak NO terhadap keadaan bit PLC. Pada `0.07`, kontak NO ini membaca input dari perangkat STOP berkontak NC; karena itu input tetap ON saat kondisi normal.

### Rung 0 — Loopback kanal A

```text
|      0.04                              100.03
|───────┤ ├───────────────────────────────( )────|
```

**Penjelasan:** keadaan input `0.04` disalin langsung ke output `100.03`. Saat ESP32 memberi perintah A, kontak relay `100.03` mengubah umpan balik ke ESP32 melalui COM3. Rung ini dipakai untuk mengukur perjalanan sinyal melewati PLC dan relay tanpa logika aplikasi tambahan.

### Rung 1 — Kontrol lampu B dengan prioritas STOP

```text
|       0.05
|   ┌───┤ ├────┐         0.07             100.00
|───┤   0.06   ├──────────┤ ├──────────────( )───|
|   └───┤ ├────┘
```

**Penjelasan:** cabang paralel `0.05 OR 0.06` memungkinkan lampu dinyalakan oleh perintah IoT B atau saklar lokal. Kontak `0.07` dipasang seri setelah kedua cabang sehingga lampu `100.00` hanya dapat ON bila rangkaian STOP NC masih memberi input ON. Menekan STOP membuat `0.07` OFF dan mematikan `100.00` walaupun `0.05` atau `0.06` masih ON.

### Rung 2 — Umpan balik kanal B

```text
|     100.00                             100.04
|───────┤ ├───────────────────────────────( )────|
```

**Penjelasan:** output `100.04` mengikuti bit output lampu `100.00`. Dengan demikian, umpan balik ke ESP32 juga menjadi OFF ketika STOP lokal mematikan lampu, meskipun perintah IoT B atau saklar lokal masih ON.

Instruksi `END` menandai akhir program.

## 4. Membuat proyek di CX-Programmer

1. Sambungkan port USB peripheral CP1E ke komputer dengan kabel USB.
2. Buka **CX-Programmer**, lalu pilih **File → New Project**.
3. Pada pengaturan perangkat, pilih:
   - **Device Type:** `CP1E`.
   - **CPU Type:** `E20`. Pada CX-Programmer versi baru dapat tertulis `E20S`; pilih yang sesuai label/model **CP1E-E20SDR-A**.
   - **Network Type:** `USB`.
4. Buat tiga rung pada editor ladder sesuai gambar ASCII, atau buka tampilan mnemonik dan masukkan instruksi pada bagian 2. Pastikan instruksi `END` tersedia di akhir program.
5. Periksa kembali seluruh alamat, khususnya `100.03` untuk kanal A dan `100.04` untuk kanal B. Simpan proyek.
6. Pastikan pemasangan I/O telah diperiksa dan kondisi mesin aman untuk diprogram. Hubungkan CX-Programmer ke PLC melalui USB dengan **Work Online**.
7. Pindahkan PLC ke mode **PROGRAM** sebelum transfer program. Mode **PROGRAM** juga wajib sebelum transfer **PLC Settings** pada bagian 5. Gunakan **Transfer to PLC** untuk mengirim program, lalu ikuti konfirmasi CX-Programmer sampai transfer selesai.
8. Setelah pemeriksaan fungsi dan keselamatan selesai, pindahkan PLC ke mode **MONITOR** atau **RUN** saat uji. Uji satu rung pada satu waktu:
   - ubah `0.04` dan amati `100.03`;
   - aktifkan `0.05` atau `0.06` dan amati `100.00` serta `100.04`;
   - tekan STOP dan pastikan `100.00` serta `100.04` OFF walaupun perintah lain masih aktif.

## 5. PLC Settings — Input Constant

Pengaturan ini berlaku per channel, bukan per bit. Pada CP1E-E20SDR-A, baris **`0CH: CIO 0`** mengatur **seluruh input `0.00–0.11` sekaligus**, termasuk jembatan, saklar lokal, dan STOP.

1. Di **Project Workspace** sebelah kiri, klik ganda **Settings** untuk membuka **PLC Settings**.
2. Pilih tab **Input Constant**.
3. Temukan baris **`0CH: CIO 0`**. Nilai default adalah **`8 ms`**.
4. Untuk percobaan latensi, pilih **`No filter (0 ms)`** atau **`1 ms`**. Pilihan yang tersedia adalah `0`, `1`, `2`, `4`, `8`, `16`, dan `32 ms`.
5. Pastikan PLC berada dalam mode **PROGRAM**, lalu lakukan **Transfer to PLC** dengan mencentang **Settings**. Pengaturan disimpan dalam memori EEPROM internal CPU Unit.
6. **PERINGATAN KERAS: TUNGGU LED `BKUP` PADAM SEBELUM MEMATIKAN CATU PLC.** Setelah transfer program atau PLC Settings, LED `BKUP` menyala selama penulisan ke EEPROM. Mematikan catu saat LED ini masih menyala dapat menyebabkan **memory error** saat PLC dinyalakan kembali (W480 hal. 2-4).
7. Setelah LED `BKUP` padam, **wajib matikan lalu nyalakan kembali PLC (power cycle).** Pengaturan Input Constant hanya dibaca saat daya PLC dinyalakan; transfer saja tidak mengaktifkan nilai baru. Pindahkan ke **MONITOR** atau **RUN** untuk pengujian setelah PLC menyala.

Menurunkan filter ke `0–1 ms` juga membuat saklar mekanik dan input lain pada CIO 0 lebih peka terhadap noise dan pantulan kontak. Gunakan `0 ms` atau `1 ms` saat percobaan latensi; bila kekebalan noise tombol mekanik lebih diutamakan, gunakan `1–4 ms` atau nilai default `8 ms`. Bandingkan hasil pengukuran pada nilai default `8 ms` dengan `0 ms` atau `1 ms`.

Rujukan pengaturan: W480 hal. 2-4, 3-4, 7-2, dan 7-4 serta W479 hal. 1-10.

## 6. Catatan keselamatan

- **STOP NC menang atas IoT.** Jangan mengubah susunan `AND 0.07` pada rung lampu. Selama perintah IoT atau saklar lokal aktif, terbukanya kontak STOP NC harus tetap mematikan `100.00` dan umpan balik `100.04`.
- Kerjakan penyambungan dengan catu AC PLC **dimatikan**. Hanya guru/teknisi yang menyambung terminal `L1/L2`.
- Pertahankan isolasi galvanis dua arah dengan PC817. **GND ESP32 tidak boleh disambungkan ke 0 V 24 VDC maupun rangkaian AC PLC.**
- **COM3 hanya untuk jembatan 24 VDC.** Jangan memakai COM3 untuk beban 220 VAC atau beban lain. Lampu contoh menggunakan COM1 yang terpisah.
- CP1E-E20SDR-A tidak menyediakan service power 24 VDC. Gunakan PSU 24 VDC eksternal; bila panel sudah mempunyai PSU 24 V untuk input, gunakan PSU yang sama agar referensi COM input konsisten.
- Periksa polaritas COM input panel sebelum menyambung. Satu COM dipakai bersama oleh `0.00–0.11`:
  - COM ke **0 V**: input diberi **+24 V**; saklar lokal dan STOP NC juga dihubungkan sesuai mode ini.
  - COM ke **+24 V**: input ditarik ke **0 V**; jangan menyambung COM tersebut ke 0 V karena dapat menyebabkan hubung singkat PSU. Balik susunan transistor PC817 sesuai mode panel.
- Setelah mengubah Input Constant, tunggu LED `BKUP` padam sebelum power cycle, lalu uji kembali fungsi STOP lokal sebelum menjalankan pengujian latensi berulang.
