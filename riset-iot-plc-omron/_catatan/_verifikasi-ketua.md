# Verifikasi Ketua (Claude) — riset independen sebelum membaca hasil wakil

Status: **TERKONFIRMASI** = ada sumber resmi Omron / dokumentasi paket; **SEBAGIAN** = sumber resmi ada tapi detail belum pasti; **BELUM PASTI** = sumber bertentangan atau hanya pihak ketiga.

| # | Klaim | Status | Catatan & sumber |
|---|---|---|---|
| V1 | CP1W-CIF41 (option board Ethernet) mendukung FINS/UDP, 10/100 Mbps, perlu CX-Programmer ≥ 8.1, IP default 192.168.250.1 | TERKONFIRMASI | Datasheet CP1W-CIF41 (salinan Scribd https://www.scribd.com/doc/82397229/CP1w-CIF41-Datasheet); Omron KB https://omron.helpjuice.com/programmable-logic-controllers-plc/1308369-how-to-setup-a-cp1w-cif41-option-board |
| V2 | CP1W-CIF41 cocok untuk CP1E | SEBAGIAN | Datasheet & RS menyebut CP1L/CP1H; Omron KB menyebut CP1L (bukan CP1L-E), CP1H, CP1E; katalog CP1E menyebut boleh dipasang di slot option CP1E-N/NA. Kesimpulan: bisa untuk CP1E **tipe N/NA** (bukan tipe E yang tidak punya slot), cek manual model persis sebelum beli. https://www.fa.omron.co.jp/data_pdf/cat/cp1e_p061-e1_17_6_csm2118.pdf |
| V3 | CP1E-N□□S1 punya Ethernet bawaan | **SALAH** | Port bawaan S1 = RS-232C + RS-485 (RS-485 hanya N30/40/60S1). Ethernet tetap lewat CP1W-CIF41. Sumber: katalog CP1E di atas |
| V4 | CP1L-E (EL/EM) punya Ethernet bawaan, FINS + socket service, ada data kinerja FINS UDP vs TCP | TERKONFIRMASI | Omron EU KB "CP1L-EL/EM Built-In Ethernet Performance" https://automation-knowledge-base.omron.eu/support/solutions/articles/103000352729-cp1l-el-em-built-in-ethernet-performance — UDP lebih cepat dari TCP (angka tabel perlu dibaca langsung) |
| V5 | CP2E-N punya 2 port Ethernet bawaan (switch, 1 IP) dan Modbus TCP server lewat Function Block resmi | TERKONFIRMASI | https://www.ia.omron.com/product/special/automation-systems/cp2e/fb/modbus-tcp-server.html ; katalog CP2E https://www.fa.omron.co.jp/data_pdf/cat/cp2e_p145-e1_2_5_csm1074605.pdf |
| V6 | NX1P2 punya OPC UA server | TERKONFIRMASI (versi firmware SEBAGIAN) | Katalog NX1P2 mencantumkan OPC UA server; catatan rilis Sysmac Studio menyebut NX1P2 Ver.1.69. Firmware pasti minimal belum terkonfirmasi → sarankan cek versi unit. https://www.ia.omron.com/product/special/sysmac/nx1/opcua-products.html ; advisori OMSR-2025-004 (NX1P2 < 1.64.09 terdampak, perbaikan ≥ 1.69.00) https://www.fa.omron.co.jp/product/security/assets/pdf/en/OMSR-2025-004_en.pdf |
| V7 | Ada library MQTT resmi untuk NJ/NX (SYSMAC-XR020), MQTT 3.1.1, mendukung MQTTS | TERKONFIRMASI | Manual W625 https://files.omron.eu/downloads/latest/manual/en/w625_sysmac_library_for_mqtt_communications_library_users_manual_en.pdf ; katalog https://www.fa.omron.co.jp/data_pdf/cat/sysmac-xr020_p153-e1_2_1_csm1112092.pdf |
| V8 | Node-RED: `node-red-contrib-omron-fins` (v0.5.0, Steve-Mcl) ada, diuji di CV/CP/CS/CJ/NJ/NX, port default 9600, library dasar `omron-fins` mendukung UDP & TCP (UDP disarankan) | TERKONFIRMASI | https://flows.nodered.org/node/node-red-contrib-omron-fins ; https://github.com/Steve-Mcl/node-omron-fins |
| V9 | NJ/NX tidak punya alamat DM langsung untuk FINS — perlu variabel di-*AT* ke memori CIO/DM/EM | SEBAGIAN | Disebut di dokumentasi paket; konsisten dengan arsitektur NJ/NX berbasis variabel. Wajib ditulis di laporan sebagai jebakan umum |
| V10 | CP1E bisa Modbus RTU **Easy Master** | BELUM PASTI | Sumber pihak ketiga bertentangan (ada yang bilang Easy Master hanya CP1L). CP1W-CIF11 RS-485 maks 50 m. Cek manual W479/W480 |
| V11 | Ada angka resmi waktu respons FINS | SEBAGIAN | Manual Ethernet Unit (W420/W343) memberi **rumus** (cycle time PLC + waktu layanan + transmisi), bukan satu angka; rumus tidak termasuk delay jaringan. Artinya: **latensi didominasi waktu siklus (scan) PLC** |

## Verifikasi klaim wakil (ronde 1)

| # | Klaim wakil | Status | Catatan & sumber |
|---|---|---|---|
| W1 | CP1W-CIF41 untuk CP1E wajib **versi 2.0+** dan CX-Programmer ≥ 9.12; hanya CP1E N30/40/60 & NA20 | TERKONFIRMASI | Katalog CP1E https://www.fa.omron.co.jp/data_pdf/cat/cp1e_p061-e1_17_6_csm2118.pdf (catatan: untuk N60/NA20 pakai CX-Programmer ≥ 9.42 agar aman) |
| W2 | CP1W-CIF41 **tidak bisa** dipakai di CP2E | TERKONFIRMASI | Katalog CP2E: "CP1W-ME05M, CP1W-DAM01, CP1W-CIF41 cannot be used with the CP2E CPU Unit" https://www.fa.omron.co.jp/data_pdf/cat/cp2e_p145-e1_2_5_csm1074605.pdf ; board RS-485 terisolasi bernama **CP1W-CIF12-V1** |
| W3 | SYSMAC-XR020 (MQTT) butuh NX1P2/NX102-00 unit ver ≥ 1.46; NX102-20 ≥ 1.37; NX502 ≥ 1.60; Sysmac Studio ≥ 1.46 | TERKONFIRMASI | Katalog XR020 https://www.fa.omron.co.jp/data_pdf/cat/sysmac-xr020_p153-e1_2_1_csm1112092.pdf . **NJ101/301/501 tidak tercantum** di tabel → klaim "MQTT langsung untuk NJ" BELUM PASTI |
| W4 | NX1P2 **tidak punya** OPC UA server bawaan | **BERTENTANGAN** | Wakil: tidak ada. Temuan ketua: manual OPC UA W588 mencantumkan NX1P2 di daftar model, catatan rilis Sysmac Studio menyebut NX1P2 Ver.1.69. Halaman ia.omron.com menolak akses otomatis (403). Perlu cek tabel "Supported CPU Units" di W588 terbaru: https://files.omron.eu/downloads/latest/manual/en/w588_nj_nx-series_opc_ua_cpu_units_users_manual_en.pdf |
| W5 | Banyak sumber wakil berupa tautan `vertexaisearch.cloud.google.com/grounding-api-redirect/...` | **TIDAK LAYAK** | Tautan redirect sementara, tidak bisa dicek pembaca. Wajib diganti URL asli |
| W6 | Push event-driven via `@SEND(090)` FINS/UDP ke gateway | SEBAGIAN | Instruksi SEND menulis ke memori node FINS lain → gateway harus berperan sebagai **node/server FINS** yang menerima perintah 0102 (Memory Area Write). `node-red-contrib-omron-fins` adalah klien. Percobaan P1 menunjukkan responder FINS sederhana mudah dibuat |
| W7 | MQTT over WebSocket 15–45 ms vs raw TCP 2–10 ms | BELUM PASTI | Sumber berupa redirect; angka terlalu besar untuk LAN; anggap perkiraan |
| W8 | Overhead Tailscale direct +0,2–0,85 ms, DERP +10–150 ms | SEBAGIAN | Jenis koneksi direct vs DERP terkonfirmasi di https://tailscale.com/kb/1257/connection-types ; angka benchmark sumbernya redirect → perkiraan |
| W9 | Nagle + delayed ACK → stall ±40 ms bila tanpa TCP_NODELAY | TERKONFIRMASI (pengetahuan umum stack TCP; Linux delayed ACK minimum 40 ms) | Perlu URL asli dari wakil |
| W10 | Benchmark broker MQTT LAN ~0,25 ms (Mosquitto/NanoMQ), ~0,27 ms (EMQX) | SEBAGIAN | Sumber EMQX (vendor broker) — URL asli, tapi benchmark oleh vendor; tandai sebagai data vendor |
| W11 | Kritik wakil: istilah "deterministik" kurang tepat → pakai "near-real-time" | **DITERIMA** | Selaras dengan hasil P1: Windows p99 ≈ 1 ms tapi maks 15 ms |
| W12 | Kritik wakil: CP1E-E tidak punya RS-232C dan tidak punya slot option board | DITERIMA (dengan catatan) | Konsisten dengan katalog CP1E; minta wakil cek apakah tipe CP1E-E□□S juga sama |

## Kesimpulan awal ketua
1. Latensi nol mustahil; komponen terbesar = waktu scan PLC (biasanya beberapa ms) + interval polling gateway. Jaringan LAN kabel hanya sub-milidetik.
2. Jalur termurah & tercepat untuk seri CP: **Ethernet (bawaan atau CP1W-CIF41) → FINS/UDP → gateway lokal (Node-RED / program kecil) → MQTT QoS 0 broker lokal**. Serial (Host Link / Modbus RTU) lebih murah tapi lebih lambat (baud rate).
3. Untuk NX1P2/NJ: PLC bisa langsung publish MQTT (SYSMAC-XR020) atau OPC UA — gateway bisa dihilangkan.
