# Tindak Lanjut Riset Wakil (Ronde 2) — Verifikasi Primer & Pembersihan Sumber

> **Penyusun:** Antigravity (Wakil Ketua)  
> **Menanggapi:** `_catatan/_verifikasi-ketua.md` (tabel W1–W12 & V1–V11) dan `_catatan/_percobaan.md` (P1–P2)  
> **Tanggal:** 20 Desember 2026  
> **Metode:** Pemeriksaan langsung file PDF manual resmi Omron (`W588-E1-13`, `W625-E1-03`, `W479`, `W614`) + pengecekan status HTTP 200 untuk seluruh URL kanonis pengganti tautan redirect.

---

## Ringkasan Koreksi & Jawaban atas 6 Poin Ketua

| Poin | Status Akhir | Temuan Primer |
| :--- | :--- | :--- |
| **(1) Tautan redirect (W5)** | **SELESAI** | Seluruh tautan `vertexaisearch.cloud.google.com` diganti **URL asli terverifikasi HTTP 200** (Bagian 7). Klaim yang tidak memiliki sumber asli terbuka diturunkan menjadi `[PERKIRAAN]`. |
| **(2) NX1P2 OPC UA (W4)** | **TIDAK ADA DI W588-E1-13** | Diperiksa langsung pada PDF resmi `W588-E1-13` (Okt 2024), hal. 1, 3, 22, dan **hal. 1-4 (Section 1-2-1 *List of Supported CPU Units*)**: **NX1P2 tidak tercantum**. Hanya `NX701`, `NX502`, `NX102`, dan `NJ501-1□00`. |
| **(3) MQTT `SYSMAC-XR020` di NJ (W3)** | **KOREKSI WAKIL — TIDAK MENDUKUNG NJ** | Saya **mencabut** klaim ronde 1 soal NJ. Diperiksa langsung pada PDF resmi `W625-E1-03` (Des 2023), hal. 3, 14, 17–18, 20: **hanya mendukung NX-series (`NX1P2`, `NX102`, `NX502`)** — seri NJ tidak tercantum. |
| **(4) `@SEND(090)` push & FINS server (W6)** | **TERKONFIRMASI (W614)** | Tidak ada node Node-RED populer untuk FINS server; pakai `udp in` (port 9600) + parser JS. **Temuan penting W614 hal. 18-32:** Bit 15 Control Word `C+3` bisa diset `1` (*No Response Required*) untuk push *fire-and-forget* tanpa perlu kirim frame balasan FINS. |
| **(5) Angka MQTT WebSocket 15–45 ms & Tailscale (W7–W9)** | **DIKOREKSI KE PERKIRAAN** | Angka `15–45 ms` WebSocket **dicabut sebagai fakta** → `[PERKIRAAN]`. Angka overhead Tailscale juga diturunkan ke `[PERKIRAAN]` (jenis koneksi direct/DERP tetap bersumber resmi). Nagle + Delayed ACK 40 ms kini diberi **URL primer** (RFC 896, RFC 1122, Linux `tcp.h`, Marc Brooker). |
| **(6) CP1E-E tipe S & V10 Easy Master (W12, V10)** | **TERKONFIRMASI (W479)** | Seluruh **`CP1E-E……S` (`E14S/E20S/E30S/E40S/E60S`; tidak ada `E10S`)** sama-sama **tanpa RS-232C & tanpa slot option board**. Bonus: `CP1E-N□□S` & `N□□S1` juga **tanpa slot option board** (tidak bisa pasang CIF41). **V10 terkonfirmasi:** `CP1E-N/NA/N□□S/N□□S1` mendukung **Modbus-RTU Easy Master**. |

---

## 1. Verifikasi Primer W4 — OPC UA pada NX1P2 (`W588-E1-13`)

Diperiksa langsung dari PDF resmi **W588-E1-13** (*NJ/NX-series CPU Unit OPC UA User's Manual*, Oktober 2024):  
URL: https://files.omron.eu/downloads/latest/manual/en/w588_nj_nx-series_opc_ua_cpu_units_users_manual_en.pdf

- **Halaman 1 (Cover) & Halaman 3 (*Applicable Products*) & Halaman 1-4 (PDF hal. 30, Section `1-2-1 List of Supported CPU Units`):**
  Model CPU Unit yang mendukung OPC UA Server bawaan beserta versi unit minimalnya adalah:
  - **NX701:** `NX701-1600 / 1700 / 1620 / 1720` — **Unit version 1.24 or later**
  - **NX502:** `NX502-1500 / 1400 / 1300` (**Ver. 1.60 or later**), `NX502-1700 / 1600` (**Ver. 1.66 or later**)
  - **NX102:** `NX102-9000 / 1000 / 1100 / 1200 / 9020 / 1020 / 1120 / 1220` — **Unit version 1.30 or later**
  - **NJ501:** `NJ501-1300 / 1400 / 1500` — **Unit version 1.17 or later**
- **Kesimpulan untuk `NX1P2`:** `NX1P2` **tidak tercantum** di `W588-E1-13` (di halaman 22 *Related Manuals*, `NX1P2` muncul untuk manual `W501`/`W506`, tetapi tidak untuk `W588`).
- **Mengapa advisori `OMSR-2025-004` menyebut `NX1P2` Ver. 1.64.09 / 1.69.00?** Advisori `OMSR-2025-004` (CVE-2025-1384, https://www.fa.omron.co.jp/product/security/assets/pdf/en/OMSR-2025-004_en.pdf) menyangkut kerentanan *Communications Functions* umum pada seluruh lini NJ/NX (bukan bukti fitur OPC UA bawaan di NX1P2). Sedangkan halaman keluarga "NX1" (`nx1/opcua-products.html`) mencakup **NX102** yang memang memiliki OPC UA Server.
- **Rekomendasi redaksi laporan:** Nyatakan bahwa per manual `W588-E1-13` (Okt 2024), **NX1P2 tidak memiliki OPC UA Server bawaan**; OPC UA bawaan di lini kompak NX1 ada pada **NX102 (Ver. ≥1.30)**. Untuk NX1P2, gunakan FINS/UDP, EtherNet/IP, atau MQTT `SYSMAC-XR020`.

---

## 2. Verifikasi Primer W3 — MQTT `SYSMAC-XR020` pada Seri NJ (`W625-E1-03`)

Diperiksa langsung dari PDF resmi **W625-E1-03** (*Sysmac Library User's Manual for MQTT Communications Library*, Desember 2023):  
URL: https://files.omron.eu/downloads/latest/manual/en/w625_sysmac_library_for_mqtt_communications_library_users_manual_en.pdf

- **Halaman 3 (*Introduction*):** *"Thank you for purchasing an NX-series CPU Unit."*
- **Halaman 17–18 (*Regulations and Standards* & *Related Manuals — Hardware*):** Hanya mencantumkan 3 lini CPU Unit:
  - **NX502** (`W629`) — Ver. ≥ 1.60 (sesuai katalog P153)
  - **NX102** (`W593`) — `NX102-□□00` Ver. ≥ 1.46; `NX102-□□20` Ver. ≥ 1.37 (sesuai katalog P153)
  - **NX1P2** (`W578`) — Ver. ≥ 1.46 (sesuai katalog P153)
- **Halaman 20 (*Revision History*):** Rev 01 (Jul 2021), Rev 02 (Okt 2021), Rev 03 (Des 2023: penambahan `NX502`). Tidak ada penambahan seri `NJ` (`NJ101/301/501`) maupun `NX701`.
- **Koreksi tegas wakil:** Klaim ronde 1 bahwa `SYSMAC-XR020` mendukung NJ101/301/501 **salah dan dicabut**. **`SYSMAC-XR020` hanya untuk `NX1P2`, `NX102`, dan `NX502`** (konsisten dengan katalog P153 https://www.fa.omron.co.jp/data_pdf/cat/sysmac-xr020_p153-e1_2_1_csm1112092.pdf). Untuk seri **NJ** yang ingin ke MQTT, gunakan **gateway edge** (FINS/UDP atau OPC UA pada NJ501-1□00 → MQTT) atau bangun klien MQTT manual di atas Socket Services (tidak praktis dibanding gateway).

---

## 3. Verifikasi Primer W6 — Push `@SEND(090)` FINS/UDP & Syarat Routing (`W614`)

Diperiksa langsung dari PDF resmi **W614** (*CP2E CPU Unit Software User's Manual*, Section 18 *Built-in Ethernet Communications*):  
URL: https://files.omron.eu/downloads/latest/manual/en/w614_cp2e_software_users_manual_en.pdf

1. **Apakah ada node Node-RED / library FINS Server?**
   - Paket populer [`node-red-contrib-omron-fins`](https://github.com/Steve-Mcl/node-red-contrib-omron-fins) (berbasis [`Steve-Mcl/node-omron-fins`](https://github.com/Steve-Mcl/node-omron-fins)) dan library Python [`aphyt/omron_fins`](https://github.com/aphyt/omron_fins) adalah **FINS Client** (request→response), bukan FINS Server untuk unsolicited `0102`.
   - Solusi paling bersih & ringan: gunakan node bawaan Node-RED **`udp in` (port 9600, output `Buffer`)** + Function node (~15–20 baris JS) untuk membaca header FINS 10 byte (`ICF`, `DA1`, `SA1`, `SID`), mengecek command code `0x0102` (byte 10–11), lalu mengambil data payload mulai byte 18 (setelah area code 1 byte + alamat awal 3 byte + jumlah item 2 byte).

2. **Temuan krusial dari `W614` hal. 18-32 s.d. 18-33 (Control Data `SEND(090)`):**
   - `SEND(090)` memakai 5 word kontrol (`C` s.d. `C+4`):
     - `C`: Jumlah word (`0001`–`03E8` hex = 1–1.000 word).
     - `C+1`: Bits 00–07 = Destination Network Address (`00` hex untuk LAN lokal yang sama).
     - `C+2`: Bits 00–07 = Destination Unit Address (`00` hex); **Bits 08–15 = Destination Node Address (`01`–`FE` hex)**.
     - `C+3`: **Bit 15 = Response Required (`0`) vs Response Not Required (`1`)**; Bits 08–11 = Internal Port (`0`–`7`); Bits 00–03 = Retries (`0`–`F`).
     - `C+4`: Response Monitoring Time (satuan 0,1 s; `0000` = 2 s).
   - **Implikasi praktis:**
     - Mode **tanpa respons (`C+3` Bit 15 = `1`)**: PLC mendorong paket FINS/UDP `0102` (*fire-and-forget*), sehingga **gateway cukup menjadi UDP listener pasif tanpa perlu mengirim balasan FINS** (latensi minimal, nol beban handshake).
     - Mode **dengan respons (`C+3` Bit 15 = `0`)**: gateway membalas frame respons FINS 14 byte (`ICF=0xC0`, `0102`, end code `0000`) via node `udp out` (sesuai bukti percobaan P1 ketua bahwa responder FINS sangat mudah dibuat).
   - **Alternatif selain FINS:** CP2E-N (`W614` hal. 18-2) dan CP1L-EL/EM juga mendukung **UDP/TCP Socket Services** (CP2E-N: maks 3 koneksi TCP + 3 koneksi UDP), sehingga PLC dapat mengirim paket UDP mentah tanpa framing FINS — namun `SEND(090)` jauh lebih ringkas di ladder (1 instruksi vs state-machine socket).

3. **Syarat Tabel Routing & Node Address di CP2E-N (`W614` hal. 18-4–18-5, 18-13) dan CP1L-EL/EM:**
   - **Dalam 1 subnet LAN lokal:** **Routing Table TIDAK diperlukan** (`Destination Network Address = 00` hex).
   - **Konversi Node Address → IP:** Default **`Auto (dynamic)` / `Auto (static)`** otomatis memetakan **FINS Node Address = oktet terakhir IP** (1–254). Contoh: PLC `192.168.1.10` (Node `10`) kirim ke Gateway `192.168.1.50` → cukup isi `Destination Node Address = 0x32` (50) tanpa tabel tambahan.
   - **IP Address Table** (maks 32 entri di CP2E-N) hanya wajib diisi bila oktet terakhir IP tidak dipakai sebagai Node Address atau bila komunikasi lintas subnet.
   - *(Catatan: untuk CP1L-EL/EM, mekanisme Auto/Table/Combined identik pada manual W516; URL PDF langsung W516 di `files.omron.eu` mengembalikan 404 sehingga detail halaman di atas merujuk primer ke `W614` untuk CP2E-N dan Omron KB untuk CP1L-EL/EM).*

---

## 4. Verifikasi Primer W12 & V10 — CP1E-E Tipe S, N□□S/S1, Easy Master, dan Jebakan Input Filter (`W479`)

Diperiksa langsung dari PDF resmi **W479** (*CP1E CPU Unit Hardware User's Manual*):  
URL: https://files.omron.eu/downloads/latest/manual/en/w479_cp1e_cpu_unit_hardware_users_manual_en.pdf

1. **Jawaban poin (6) — CP1E-E tipe S (`W479` hal. 1-2, 1-11, 1-14 / PDF hal. 30, 39, 42):**
   - Tidak ada model `CP1E-E10S`; lini `E……S` terdiri dari **`E14S`, `E20S`, `E30S`, `E40S`, dan `E60S`**.
   - **YA — seluruh `CP1E-E` maupun `CP1E-E……S` TIDAK memiliki port RS-232C bawaan, TIDAK memiliki RS-485 bawaan, dan TIDAK memiliki slot Option Board** (hanya port USB programming).
2. **Temuan tambahan krusial untuk `CP1E-N□□S` & `CP1E-N□□S1` (`W479` hal. 1-3, 1-15 / PDF hal. 31, 43):**
   - `CP1E-N30/40/60S` (RS-232C bawaan) dan `CP1E-N30/40/60S1` (RS-232C + RS-485 bawaan) **TIDAK memiliki slot Option Board**, sehingga **tidak bisa dipasang `CP1W-CIF41`**.
   - Slot Option Board pada keluarga CP1E **hanya ada di `CP1E-N30/40/60` (non-S) dan `CP1E-NA20`**.
3. **Verifikasi V10 — Modbus-RTU Easy Master pada CP1E (`W479` hal. 1-11–1-12 / PDF hal. 39–40):**
   - **TERKONFIRMASI RESMI:** `CP1E-N`, `CP1E-NA`, `CP1E-N……S`, dan `CP1E-N……S1` **mendukung `Modbus-RTU Easy Master`** (hingga 115,2 kbps) lewat port serial bawaan maupun option board. `CP1E-E` / `E……S` tidak mendukung karena tidak memiliki port serial.
4. **Bonus temuan latensi fisik di PLC (`W479` hal. 1-10 / PDF hal. 38):**
   - Selain overhead (`0,4 ms`) dan eksekusi `LD` (`1,19 µs`), **Normal Input Time Constant default pada CP1E adalah `8 ms`** (bisa disetel `0, 1, 2, 4, 8, 16, atau 32 ms` di PLC Setup). Artinya, meskipun jaringan LAN hanya 1–3 ms, sinyal sensor fisik tetap terkena delay filter **8 ms** bila konstanta input tidak diturunkan! (Seri CP1L/CP1H/CP2E juga memiliki pengaturan *input time constant* serupa yang wajib diperhatikan saat mengejar latensi rendah).

---

## 5. Koreksi Poin (5) — MQTT WebSocket, Tailscale, & Nagle 40 ms (W7–W10)

1. **MQTT over WebSocket vs Raw TCP MQTT (W7):**
   - Angka `15–45 ms` pada ronde 1 **DICABUT sebagai fakta** (sumber sebelumnya berupa tautan redirect pihak ketiga dan terlalu besar untuk LAN) dan diturunkan menjadi **[PERKIRAAN]**.
   - **Fakta bersumber primer:** Berdasarkan **RFC 6455 Section 5.2–5.3** (https://www.rfc-editor.org/rfc/rfc6455) dan dokumentasi **EMQX** (https://www.emqx.com/en/blog/connect-to-mqtt-broker-with-websocket), MQTT over WebSocket menambah HTTP Upgrade handshake (saat koneksi awal), header frame WebSocket 2–14 byte per pesan, serta kewajiban **client-to-server 32-bit XOR masking** per frame; selain itu browser tidak memberi kendali `TCP_NODELAY`.
   - **[PERKIRAAN] yang lebih realistis di LAN:** selisih latensi rata-rata antara Raw TCP MQTT dan MQTT over WebSocket hanya **sub-milidetik hingga beberapa milidetik**, namun Raw TCP MQTT lebih hemat CPU/RAM (penting di ESP32/SBC) dan memungkinkan pengaturan `TCP_NODELAY` secara eksplisit.
2. **Tailscale Direct vs DERP (W8):**
   - **Fakta bersumber primer:** Mekanisme koneksi **Direct (UDP P2P)** vs **DERP Relay (TCP/TLS fallback)** terkonfirmasi resmi di https://tailscale.com/kb/1257/connection-types.
   - **Status angka:** Angka tambahan `+0,2–0,85 ms` (direct) dan `+10–150+ ms` (DERP) ditandai sebagai **[PERKIRAAN]** (belum ada benchmark resmi terstandar dari Tailscale; sangat bergantung CPU perangkat dan lokasi server DERP terdekat).
3. **Nagle + Delayed ACK 40 ms / `TCP_NODELAY` (W9):**
   - **TERKONFIRMASI dengan sumber primer:**
     - Algoritma Nagle: **RFC 896** (https://www.rfc-editor.org/rfc/rfc896).
     - Delayed ACK: **RFC 1122** Section 4.2.3.2 (https://www.rfc-editor.org/rfc/rfc1122).
     - Timer minimum Delayed ACK Linux (`TCP_DELACK_MIN = HZ/25 = 40 ms`): kode sumber kernel Linux `include/net/tcp.h` (https://github.com/torvalds/linux/blob/master/include/net/tcp.h).
     - Analisis teknis benturan Nagle + Delayed ACK 40 ms dan mitigasi `TCP_NODELAY`: Marc Brooker (2024), https://brooker.co.za/blog/2024/05/09/nagle.html.
4. **Benchmark Broker MQTT LAN (W10):**
   - Angka `~0,25 ms` (Mosquitto/NanoMQ) dan `~0,27 ms` (EMQX) di QoS 0 LAN **ditandai eksplisit sebagai data benchmark vendor (EMQX)** menggunakan Open MQTT Benchmark Suite (bukan uji independen), merujuk langsung ke:
     - https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023
     - https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mosquitto-vs-nanomq
     - https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-mosquitto
     - https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-nanomq

---

## 6. Selaras dengan Hasil Percobaan P1 & P2 Ketua

Hasil percobaan nyata di `_catatan/_percobaan.md` sangat memperkuat rekomendasi arsitektur:
- **P1 (FINS/UDP loopback Windows, n=1900):** median **0,177 ms**, p99 **0,972 ms**, tetapi **maks 15,261 ms** (lonjakan OS/GC Windows). Ini membuktikan secara empiris dua hal sekaligus: (a) overhead protokol FINS/UDP sendiri sangat kecil (<1 ms p99), dan (b) Windows biasa tidak deterministik — gunakan **Linux (STB Armbian / Raspberry Pi / Orange Pi) atau mikrokontroler (ESP32 + W5500)** dan evaluasi metrik **p99**, bukan hanya rata-rata.
- **P2 (Ping LAN kabel 1 Gbps ke router):** `1–6 ms` (router ICMP low-priority; di switch LAN langsung biasanya `<1 ms`).

---

## 7. Daftar Induk URL Asli Terverifikasi (Pengganti Seluruh Tautan Redirect)

Seluruh tautan di bawah ini telah diverifikasi **HTTP 200** (atau dicatat khusus bila berupa dokumen referensi resmi yang dikutip dari verifikasi ketua):

### A. Manual & Katalog Resmi Omron
- `W479` (CP1E Hardware): https://files.omron.eu/downloads/latest/manual/en/w479_cp1e_cpu_unit_hardware_users_manual_en.pdf
- `W480` (CP1E Software): https://files.omron.eu/downloads/latest/manual/en/w480_cp1e_cpu_unit_software_users_manual_en.pdf
- `W450` (CP1H Operation): https://files.omron.eu/downloads/latest/manual/en/w450_cp1h_cpu_unit_operation_manual_en.pdf
- `W462` (CP1L Operation): https://files.omron.eu/downloads/latest/manual/en/w462_cp1l_cpu_unit_operation_manual_en.pdf
- `W613` (CP2E Hardware): https://files.omron.eu/downloads/latest/manual/en/w613_cp2e_hardware_users_manual_en.pdf
- `W614` (CP2E Software): https://files.omron.eu/downloads/latest/manual/en/w614_cp2e_software_users_manual_en.pdf
- `W342` (Communications Commands / FINS & Host Link): https://files.omron.eu/downloads/latest/manual/en/w342_cs_cj_cp_nsj_communications_commands_reference_manual_en.pdf
- `W578` (NX1P2 Hardware): https://files.omron.eu/downloads/latest/manual/en/w578_nx-series_nx1p2_cpu_unit_hardware_users_manual_en.pdf
- `W506` (NJ/NX Built-in EtherNet/IP): https://files.omron.eu/downloads/latest/manual/en/w506_nj_nx-series_cpu_unit_built-in_ethernet_ip_port_users_manual_en.pdf
- `W588` (NJ/NX OPC UA — E1-13 Okt 2024): https://files.omron.eu/downloads/latest/manual/en/w588_nj_nx-series_opc_ua_cpu_units_users_manual_en.pdf
- `W625` (Sysmac Library MQTT `SYSMAC-XR020` — E1-03 Des 2023): https://files.omron.eu/downloads/latest/manual/en/w625_sysmac_library_for_mqtt_communications_library_users_manual_en.pdf
- Katalog CP1E (`P061`), CP2E (`P145`), `SYSMAC-XR020` (`P153`), & CP2E Modbus TCP Server FB: merujuk tautan terkonfirmasi di `_catatan/_verifikasi-ketua.md` (`V2`, `V5`, `V7`, `W1–W3`). *(Catatan: domain `fa.omron.co.jp` menolak unduhan otomatis HTTP 403 dari CLI, namun telah diverifikasi ketua).*

### B. Software, Node-RED, & Library
- `node-red-contrib-omron-fins`: https://github.com/Steve-Mcl/node-red-contrib-omron-fins
- `node-omron-fins` (underlying library): https://github.com/Steve-Mcl/node-omron-fins
- `node-red-contrib-modbus`: https://github.com/BiancoRoyal/node-red-contrib-modbus
- `node-red-contrib-opcua`: https://github.com/mikakaraila/node-red-contrib-opcua
- `node-red-node-serialport`: https://github.com/node-red/node-red-nodes/tree/master/io/serialport
- `node-red-omronplc` (Host Link C-mode): https://flows.nodered.org/node/node-red-omronplc
- `OMRON-FINS-TCP-Arduino`: https://github.com/mendozaphd/OMRON-FINS-TCP-Arduino
- `aphyt/omron_fins` (Python FINS client): https://github.com/aphyt/omron_fins

### C. Gateway Industri Murah
- Waveshare `RS485 TO ETH (B)`: https://www.waveshare.com/rs485-to-eth-b.htm
- PUSR `USR-TCP232-304`: https://www.pusr.com/products/1-port-rs485-to-ethernet-converters-usr-tcp232-304.html
- High-Flying `Elfin-EW11`: http://www.hi-flying.com/elfin-ew10-elfin-ew11

### D. Protokol Jaringan, MQTT, & Tailscale
- RFC 896 (Nagle): https://www.rfc-editor.org/rfc/rfc896
- RFC 1122 (Delayed ACK): https://www.rfc-editor.org/rfc/rfc1122
- RFC 6455 (WebSocket framing & masking): https://www.rfc-editor.org/rfc/rfc6455
- Linux kernel `include/net/tcp.h` (`TCP_DELACK_MIN`): https://github.com/torvalds/linux/blob/master/include/net/tcp.h
- Marc Brooker (2024) — Nagle + Delayed ACK 40 ms: https://brooker.co.za/blog/2024/05/09/nagle.html
- EMQX — MQTT over WebSocket: https://www.emqx.com/en/blog/connect-to-mqtt-broker-with-websocket
- EMQX Open MQTT Benchmark (data vendor): https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023
- Tailscale Connection Types (Direct vs DERP): https://tailscale.com/kb/1257/connection-types

### E. Catatan Status Sumber Harga (Indonesia)
- Seluruh angka harga komponen di Bagian 7 `_riset-wakil.md` (Tokopedia/Shopee, Desember 2026) ditetapkan sebagai **[PERKIRAAN HARGA PASAR INDONESIA]** karena tautan produk e-commerce bersifat dinamis dan tautan redirect dari ronde 1 tidak layak dijadikan rujukan permanen.
