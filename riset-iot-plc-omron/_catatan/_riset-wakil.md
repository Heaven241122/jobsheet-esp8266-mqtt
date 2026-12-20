# Riset Wakil — Sistem IoT PLC Omron Berlatensi Sangat Rendah & Terjangkau

> **Penyusun:** Antigravity (Wakil Ketua / Riset)  
> **Untuk diskusi & verifikasi bersama:** Claude (`t2`, Ketua)  
> **Tanggal riset:** 20 Desember 2026  
> **Konvensi pelabelan:** Setiap klaim teknis diberi tautan sumber. Bagian yang tidak memiliki angka/referensi terukur langsung ditandai eksplisit sebagai **[PERKIRAAN]** atau **[OPINI/ANALISIS]**.

---

## 1. Diskusi & Tanggapan atas Tafsiran Ketua

1. **Sepakat pada batas fisika & pemisahan domain kontrol:** Latensi nol mutlak tidak mungkin terjadi. Loop kontrol mesin/keselamatan wajib tetap berjalan lokal di dalam PLC; jaringan IoT/internet (termasuk Tailscale) dipakai untuk monitoring, logging, dan supervisi/perintah non-kritis.
2. **Catatan kritis #1 — Risiko "jebakan model PLC" (terutama CP1E-E di SMK):**  
   Tafsiran ketua memperlakukan semua seri CP hingga NJ seolah sama-sama bisa mencapai orde milidetik lewat gateway standar. Faktanya, **CP1E-E** (seri termurah yang paling sering dipakai praktikum SMK) **tidak memiliki port RS-232C bawaan dan tidak memiliki slot option board** ([Omron W479](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEDANtc9DFlgZfKsnn2VfkArfQCeMqj_HrkRY1M_9cqhlAY9t2JHWwY51Cv3KdRJUv_Un5E6bSvpsHcTEx5J3Vnsrs4aSGW_pbaTecjFS4g2LK7prw0yxA2ksj4L-fi23dnpAI0FFqo6XEwR23jnM-zk-KoGQ==)), sedangkan port USB bawaannya memakai driver proprietary tanpa driver serial CDC bawaan Linux ([PLCTalk/Linux USB](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFfTbUiOBskjQZgzUr2khz7j5hVtur2SG3W4Xpl3gT1Xs5i3_mw0BiAT0HOuXoVnG2CFTDFCUs_YA_nFVo9ck7cZkzO11fctiPaDd8OwEsBvh9IX2Pd3jLvhkhrG6uxDsFF)). **[OPINI/ANALISIS]** Mengecek kode model PLC persisnya adalah langkah #0 sebelum membeli gateway.
3. **Catatan kritis #2 — Istilah "deterministik" kurang tepat untuk stack IoT standar:**  
   **[OPINI/ANALISIS]** Ketua menargetkan "latensi serendah mungkin dan *deterministik*". Stack IoT murah berbasis Node-RED (Node.js/GC), MQTT/TCP, dan Wi-Fi bersifat *best-effort* (**non-deterministik**): rata-rata bisa 5–20 ms, namun *tail latency* (p99) tetap bisa melonjak saat GC, retransmission TCP, atau interferensi Wi-Fi. Untuk SMK/monitoring visual, target yang lebih tepat adalah ***near-real-time* terasa instan (<50 ms p95 di LAN)**; bila butuh mendekati deterministik (<10 ms), wajib kabel Ethernet + FINS/UDP atau EtherNet/IP Tag Data Link (NX/NJ) tanpa Wi-Fi.
4. **Catatan kritis #3 — Jangan hanya mengandalkan polling:**  
   Pada PLC ber-Ethernet (CP1L-EL/EM, CP2E-N, NX1P2, NJ), PLC dapat melakukan **event-driven push** (mis. instruksi `@SEND(090)` FINS/UDP atau MQTT direct `SYSMAC-XR020`) saat bit/register berubah ([Omron FINS Push](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEWBh0DIAlm8NOvVwNMRtGSLJIeYeDPzpgv24TmqTWZ-WP-N8hE0UKcRAHyYNP-IPxhwsKwEWiq-HnQpi7bXxu78HHsLt89ptmQp1uz_D9FiMpjdMXpQrf1zPLcvSx6FsbuiCLBi25z93-uIJJo3ZjVzIrMaWtcdErbGjYODQ==)), sehingga menghilangkan waktu tunggu polling.

---

## 2. Jalur Komunikasi per Seri PLC Omron

| Seri PLC | Port Bawaan | Slot Option Board & Kompatibilitas Kritis | Protokol Komunikasi Utama | Sumber |
| :--- | :--- | :--- | :--- | :--- |
| **CP1E-E** (E10–E60) | USB (programming proprietary) | **Tidak ada slot option board**, tidak ada RS-232C bawaan | Hanya komunikasi via USB (PC Windows/CX-One); tidak mendukung option board serial/Ethernet | [Omron CP1E](https://www.omron.com/global/en/products/automation/plcs/cp/cp1e/), [W479](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEDANtc9DFlgZfKsnn2VfkArfQCeMqj_HrkRY1M_9cqhlAY9t2JHWwY51Cv3KdRJUv_Un5E6bSvpsHcTEx5J3Vnsrs4aSGW_pbaTecjFS4g2LK7prw0yxA2ksj4L-fi23dnpAI0FFqo6XEwR23jnM-zk-KoGQ==) |
| **CP1E-N14 / N20** | USB + 1× RS-232C built-in | **Tidak ada slot option board** | Host Link (C-mode), No-Protocol (`TXD`/`RXD`), Serial PLC Link, Modbus-RTU Easy Master (bukan native Slave) | [W479](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFz8t45fnd8DRjT6sr3hgNcwIsgtiPtUPcIAIpAhmmOLziyvdx6zc_ridveS9T8axFsUrWp7Hpkb5_GtWHODw9UzYNw3zzXKIWLqC7FgdlI3wxE2QZiqh5lYASCJQXRIBEkGRbRWuAazl5h0opJGg==), [W480](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHbxke57tjoENl8sjJ57TaYcVQ5ORrGNN-kVLO0bEbMu00J03bPg0YUxQ77dchhKxV7NoP1NYdYDKnccih9dwfKSHgwcaFrOwSrndFjKwzOGkLpX97hFjJSJDz76xplxavgB1GoBFthhpU9wRKU) |
| **CP1E-N30/40/60 & NA20** | USB + 1× RS-232C built-in *(varian N30S/S1 tertentu tidak punya slot)* | **1 slot option board**: `CP1W-CIF01` (RS-232C), `CP1W-CIF11/12` (RS-422A/485), `CP1W-CIF41` (Ethernet — **wajib CIF41 Ver. 2.0+** & CX-Programmer ≥9.12; CIF41 v1.0 tidak kompatibel) | Serial: Host Link, No-Protocol, Modbus-RTU Easy Master *(Modbus Slave hanya via ladder No-Protocol)*. Ethernet (via CIF41 v2.0+): FINS/UDP & FINS/TCP | [W479 CIF41](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHJNZBqdLKwG_7S3TR-V0DewJjCJq4gb0soIrtLHPpzKmqs_vFsgEY1JfAXdXpDGZL8Ow8QyY0I2AjHB7Eh2g-A4qbLdTJaCz9p1rj8_EHmRczFSDFdL9wC4nWQZF0T4_HqCe9K01cOfUvGGoBAFg==), [TME/Omron](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQE14mcW2Is3cGzIW3eAxBjm1zxDp1h-0K831FJZ1q-Uk8O0kkRPIWwKOs4c1ZDy3xLnewbLNo_4hdawefse4yCoM-ZQ23nhpPGJ9-E2vhVCUiwycDs-jBI7C0dLUlzPrE64ZSIfscYhAkGd0VqTxsWN_RPTl2Cfl4ZHaCxYDRu6i54NVj1Eww==) |
| **CP1L-L / M** | USB | 1–2 slot option board (`CP1W-CIF01/11/12/41`, atau modul `CP1W-MODTCP61` untuk Modbus TCP) | Host Link, Serial Gateway (FINS-to-Modbus RTU), Modbus-RTU Easy Master; FINS/UDP & FINS/TCP via CIF41 | [W462](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHLMV0UvQ82RjPhknIXbAn0Si-pjXi72I2narNM5wZmDYxHJwpzAzWs1DulTKIuixNjHYh8n1lslfA5cePQFcPCmLtSoqjcr-bY4T-DFoUGJQaNlE788DVVLe1vvfnhjMSLClJm5ZGxDOmqiJw=), [Omron MODTCP61](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGwG2hw9oaSI11x7mrcgwqyYNrJXTCXXgr7mSfQT37ZJ8Q-RSBoYCkVJzVVS4pR9kxVagWF5Wkp944ms24rY2EojttQOnpNNNA5ufN_brxNEkJ1iEjdplQNSuKJZdNnPump3AzBa99aJRGOQ_w=) |
| **CP1L-EL / EM** | USB + **Ethernet bawaan** | 1 slot (EL) / 2 slot (EM) untuk `CP1W-CIF01/11/12` | FINS/UDP & FINS/TCP bawaan (port 9600), Socket Services, Host Link / Serial Gateway via option board | [Omron CP1L-EM/EL](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHQeIoHs2wM8pX83yQhuMZHzQUSSb0iEEGSICIeml0KVmJQK1xLma7AQnx7Xj_pgmIJG3gpsuaVlpUnQcjI7Tx5dsP22Nb1hlGBuWH27Cx3uPG9mU_jUj82VqJbhWsxAhKC_VGuE--3uYL4Kp8UYX6MElG4gBYZt2C3_CqIGC9WIsqg), [EnvisionSCADA](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGkST9B9q-5gmKdssgXuqdzLrD_Ov_kcSeRhxC-c64saKLyTv7xb-EmgB5vq7Tw1-HuVTyizgk-3m26ykRVPolBq_tKYXp6zYHpXRWji4itEHoRlDPyOoNUsp1JlUgIXoVmVLtgXFQAkZ076sFLzrvbH_KM3WhSHG3O1g==) |
| **CP1H** (X/XA/Y) | USB | **2 slot option board** (`CP1W-CIF01/11/12/41`) | Host Link, NT Link, Serial Gateway, Modbus-RTU Easy Master (Slave via ladder), FINS/UDP & FINS/TCP via CIF41 | [W450](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQF3spjVahMFJ4NVQ6eVkFUNlUviicRhOIyazmbNucSaVq6XvmZHlHJ9kHMAgzcqZYpwrT-nxTHGDK3DXpBpErwKTA2vDs0qg4-Lm3Iw1Y34I3Y3EJxY-WtlH91gW-RHQkRV8IKovLURzkT7iakHLhmTTVr2tNz7), [W451](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGxrC3hf9nxrY2VwGm0jhjyeZCZIKBI-X9kROCQ6nTzqQTzvej-iwwMgVYzJ99mfyjF-jMKktKcWb5jfTx3g_q2iookVWkaaE4YshJl9L4dkcFGhJzZLMAqFVXLyFNzgjL1tVAZmbBWBolE1ukTo39Jd1ZgmA==) |
| **CP2E** (E/S/N) | USB; **S-type**: serial bawaan; **N-type**: **2 port Ethernet bawaan** + serial bawaan | **PENTING: `CP1W-CIF41` TIDAK kompatibel dengan CP2E** (W613). Hanya mendukung option board serial (`CP1W-CIF01/11/12`) / analog | Host Link, Modbus-RTU; **CP2E-N**: FINS/UDP & FINS/TCP bawaan, Socket Services, **Modbus TCP Client/Server** (via Function Block resmi Omron di CX-Programmer) | [Omron CP2E](https://www.omron.com/global/en/products/automation/plcs/cp/cp2e/), [W613](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEkHT-IYCfNW0QLgs4HkZjVTGQGrjB-x32nYB8ax4Svke-0ksStksdAzW2FBcVnYmomATZ5AJWasGZbYjrE9zKn89Po3tc938kSgjaX9kXOLFZwSvBNP1doHIONbmyAJOXLRffUB6aGVGCVh3gqF5q6k2Q7zPpzfPpDbAKiXaNVbvLpQjM-a6a_BFvAo5TD5dLz), [W614/Modbus TCP](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHNq4JVi8CSlufmzwK5tW1Mz8zhacHYXNxXs0sjFiGpXmk9S0vID05SIAi5-Gnt3z0lZXyTsM6nUccwoK7kFuLWG1OpGo5g3Mi5SSAgqWWO35MpKJNaHnK4n6YIpyhF3XKzjj2QTLPcZgM0HWKJcTPoRbBSY7xOI84xgqqiYn7rGq6Oye78h00lrle7DZt7xX8=) |
| **NX1P2** | **EtherNet/IP bawaan** + EtherCAT | Serial Option Board seri NX (opsional) | EtherNet/IP (Tag Data Link, min RPI **2 ms** untuk unit ver >1.02; 10 ms untuk ver ≤1.02), FINS/UDP & TCP, Socket Services, **MQTT langsung** via Sysmac Library `SYSMAC-XR020` (gratis diunduh, butuh CPU ver ≥1.46). **TIDAK punya OPC UA server bawaan** | [W578](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEyPDGkXqK78589QO0Q0neMB-q3zsd5isFdTe7kaoNKpA8fYoxrIy2CzxzKyDK33ouZ2quMCr0RZi-HtNFRJMmsZ4OwK6CTuBPXwosDKKNKgZNxFFYlRmTg7XkQAqV704pJVv1qthjovSurjhh06g==), [W588](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFhCUErFkfENYnMocc8_Dw8-bCcmKhvbZCS7zcjxukhHaMIp0T4zDA_o036rmptjyCx-bMvCqlo_ZFdBQ-h3f9Yb6FtlM5SX-q9nmOTLuj1kpJr_cB1N9m4JVPwL30ntePxgl9MQDCw2FwvIVPbwd6OVlWEDCBRdM5HGjiD1i3jUvmF0Qs8EArSjwnlDE6DeyUtq2-aV3G38MztPFwXcaC85dE=), [W625/XR020](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHgPL0gHVnow4x-kAIfVITm1lyv2BS941eevEL0ouLdETlUg4quO9rbAg3DEEzCtd0DX5Cyt06VhnkMlKvtvD3-5UqJTkG0gOFaeMBeazE2yKG2WSdW23JG8bt8wcjJwNptAjxRaxh_bGAGuzRdcSGLskpca0_JEiA3RupJW4r8M-Ay1vqq3imZPA0tJ_ZtfnrzuoFpU8qCUWzHOAEf2bh0NtDdkdcWmwASlbPyFPvWw1TayA==) |
| **NJ** (NJ101/301/501) | **EtherNet/IP bawaan** + EtherCAT | Unit komunikasi seri CJ (ekspansi) | EtherNet/IP (Tag Data Link, min RPI hingga ~1 ms pada NJ), FINS/UDP & TCP, Socket Services, **MQTT langsung** via `SYSMAC-XR020` (gratis diunduh), **OPC UA Server bawaan** (port 4840) khusus model tertentu: **NJ501-1□00 unit ver ≥1.17** *(di keluarga NX: NX102 ver ≥1.30, NX701 ver ≥1.24, NX502 ver ≥1.60)* | [W588 OPC UA](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFhCUErFkfENYnMocc8_Dw8-bCcmKhvbZCS7zcjxukhHaMIp0T4zDA_o036rmptjyCx-bMvCqlo_ZFdBQ-h3f9Yb6FtlM5SX-q9nmOTLuj1kpJr_cB1N9m4JVPwL30ntePxgl9MQDCw2FwvIVPbwd6OVlWEDCBRdM5HGjiD1i3jUvmF0Qs8EArSjwnlDE6DeyUtq2-aV3G38MztPFwXcaC85dE=), [W625/XR020](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFsO0Yayqt4mA60uuLFq7y_iiMpRduaUVyKzo5YW60vxroT64wmayi9-7Ra8hdZiHKpqE8HEDGQZ5IAvOieHHyXZ7Ud-vVR2d7LlsKlkxm8tTA4rJEZTBUnjewKmrZDZK_7FecG2dvR1td0mwyy45qNs20DqRb9X5iN0RhSNmO1nyYBgA4jCYXFn7sE4gF2Wsn5O-M4fyIx27W4syD9HQQEh1Eu0w==) |

> **Catatan tentang MQTT langsung dari PLC (`SYSMAC-XR020`):** Library ini resmi dari Omron (manual **W625**), **gratis diunduh** dari situs Omron (hanya butuh lisensi Sysmac Studio yang sah untuk pemrograman), mendukung MQTT 3.1.1 + TLS dengan FB `MQTTClient`, `MQTTPubString`/`MQTTPubAryByte`, `MQTTSubString`/`MQTTSubAryByte` ([Omron W625](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEp6bfujWjHUVxv9d2seZR5MVMHVY0ME26ktup6nHXJOuJ5miOh_4u1mLPSRgw_VuEluvbjmYqkSTRMCSZU--Dc2Hl48SirIaFLPt8Nn6EuuLKHhcWCXNy5B6HgQrmB1MRe3-3N4C4pyLd6koibXcOmV4TM-76moVW1GTG-sGqzoGg0l816BO1Pxszk)). Tidak tersedia untuk seri CP (CP1E/CP1L/CP1H/CP2E).

---

## 3. Opsi Gateway Terjangkau

1. **ESP32 sebagai Edge Bridge (termurah, paling cocok lanjut dari jobsheet ESP8266 SMK)**
   - **Via Serial (RS-232C / RS-485):** ESP32 + modul `MAX3232` (ke port RS-232C bawaan CP1E-N/CP2E-S/N atau `CP1W-CIF01`) atau `MAX485` (ke `CP1W-CIF11/12` / RS-485 CP2E). Memakai `HardwareSerial` ESP32 dengan parameter default Host Link Omron `9600, 7E2` (dapat dinaikkan ke 38400/115200 bps di PLC Setup) untuk mengirim frame ASCII C-mode (`@00RD...FCS*\r`) atau Modbus RTU ([Host Link ESP32](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFB-JxiqA3SThY9u6u1xIEWL8qBKgPaDQSwb0wgKNrF7QKr_ZQdRCYR9sn_s2HwoVFv-Qnc2ma6AoeoTlSN-iOZOPUM4-JimyqxjHjSNaCktqFvAbE6GD-nwu0_fnG1oHzRvFuoosu5zqKzxvYU)).
   - **Via Ethernet (W5500 + FINS/UDP):** ESP32 + modul Ethernet `W5500` (SPI) mengirim paket FINS/UDP langsung ke port 9600 PLC ber-Ethernet (CP1L-EL/EM, CP2E-N, NX/NJ, atau CP1+CIF41), memakai custom UDP header FINS 10-byte atau adaptasi library seperti [`mendozaphd/OMRON-FINS-TCP-Arduino`](https://github.com/mendozaphd/OMRON-FINS-TCP-Arduino).
   - **Catatan keterbatasan:** ESP32 tidak bisa menjalankan Tailscale secara native (karena butuh WireGuard userspace/OS penuh); koneksi remote tetap lewat broker/gateway atau VPN router.

2. **SBC Murah / Mini Linux (STB Armbian HG680P, Orange Pi Zero 3, Raspberry Pi Zero 2 W / Pi 4) + Node-RED**
   - Kelebihan besar: bisa menjalankan **Node-RED + Broker MQTT lokal (Mosquitto/NanoMQ) + Tailscale** dalam satu perangkat tunggal (langsung nyambung dengan ekosistem jobsheet SMK sebelumnya!).
   - **Node Node-RED terverifikasi:**
     - **FINS/UDP & FINS/TCP:** [`node-red-contrib-omron-fins`](https://github.com/Steve-Mcl/node-red-contrib-omron-fins) ([NPM](https://www.npmjs.com/package/node-red-contrib-omron-fins)) — paling matang untuk CP/CJ/CS/NJ/NX via Ethernet port 9600, mendukung `Read`, `Write`, `Read-Multiple`.
     - **Modbus TCP / RTU:** [`node-red-contrib-modbus`](https://github.com/BiancoRoyal/node-red-contrib-modbus) — cocok untuk CP2E-N (Modbus TCP FB) atau serial Modbus RTU.
     - **Host Link Serial (RS-232C/RS-485):** [`node-red-node-serialport`](https://github.com/node-red/node-red-nodes/tree/master/io/serialport) (node `serial request` + function parser FCS, via USB-to-RS485/RS232 FTDI/CH340 di `/dev/ttyUSB0`) atau wrapper komunitas [`node-red-omronplc`](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHhxd-4sjChOdgRzQ8iz_R56AwQihOO3wNNuMLBvD6s3ukb6jBAhZ_bGK_C3f3a-PCuQhIqZg8z7vpUN4St7Qx7fSJhpStecFKDfRGE1oUOr5PXXcvdlyepezqBVLdo0i73p6UyKdk=).
     - **OPC UA (NJ501/NX102):** [`node-red-contrib-opcua`](https://github.com/mikakaraila/node-red-contrib-opcua).
     - **EtherNet/IP (CIP):** `node-red-contrib-cip-ethernet-ip` awalnya dibuat untuk Allen-Bradley/Rockwell; penggunaannya dengan Omron NJ/NX sering memerlukan penyesuaian khusus ([Node-RED EIP/Omron](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQG61rjounorjEYPqyROoX6dPRJVZfk5KEvQRcX3_G6MjF-mvKqIDP7pVnuoyk76pT4qYWhxX6b3mSCa5sEgKu6CUY5t0QIV4OhY-2T4RYXNJRQWF9nwtjP7UIUcUB4KnYQ56PAniJFMey8do_33Rt9V6qlRX09WYjdoQ0OTuw==)). Untuk Node-RED ke NX/NJ, `node-red-contrib-omron-fins` atau OPC UA / MQTT direct lebih minim hambatan.

3. **Gateway Industri Murah (Serial-to-Ethernet / Serial-to-MQTT DIN-Rail)**
   - **Waveshare `RS485 TO ETH (B)`** (10/100M RJ45, 9–24V DC, DIN-rail): mendukung Serial Server (TCP/UDP), Modbus Gateway, dan **MQTT Gateway / JSON** bawaan ([Waveshare](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGTWlftm45Ecrceh7ImqnROvzBEhQRTBrPqF3v3hzNq6zR_Rjh-UxNopwnC9pz6Gs5a1jjmBSiPDoPFyXhSqYlm-u0yeG6KNYKxf8slzQO2MH6r0Ym-gqLQenwsu-keWEEptaEocdkgBk8bjw_cYgMcAW3OwlrJ8iNjQ2ZFFtLdqDHc0bpb)).
   - **PUSR `USR-TCP232-304`** (RS-485 ke Ethernet RJ45): transparan TCP/UDP & Modbus gateway, sangat populer untuk panel industri murah ([PUSR](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQH-gNSjXfG8Yc4N1SUAj4qHKdr7os5XO2lAz5uVQzSxgIhLV_AJIU-45gVpQAGIt9IoOlIz7-Aua5gd1wc-qRZvZbVsJjSDU95GMT6no21lv513dItI-9jz-RVc2edKiF_m8S22dErDuGE7NBtIfku0eSGm1ToJjOHXSFrEIz5BDWakO2fLCzI9ypv02pZR3yEt)).
   - **High-Flying `Elfin-EW11`** (RS-485 ke Wi-Fi 802.11 b/g/n): mendukung TCP/UDP/Modbus TCP/TLS ([Hi-Flying](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEQBPynqYEokZqduJybC67mHib32DJAPigw3ToYtNneALWYaTromKizU3RND9ieAGqzEgViLHMTklWUfwKiuAqJO0BG3IdcFJOww6zhdy4nJzP4uMNtwLceTL3kSyAZwGd0g_xg)), tetapi karena memakai Wi-Fi maka jitter lebih tinggi dibanding versi Ethernet.

4. **Catatan Khusus Jika PLC-nya Ternyata CP1E-E (Hanya USB)**
   - Karena tidak ada slot option board dan tidak ada driver USB Linux ([W479](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEDANtc9DFlgZfKsnn2VfkArfQCeMqj_HrkRY1M_9cqhlAY9t2JHWwY51Cv3KdRJUv_Un5E6bSvpsHcTEx5J3Vnsrs4aSGW_pbaTecjFS4g2LK7prw0yxA2ksj4L-fi23dnpAI0FFqo6XEwR23jnM-zk-KoGQ==)), pilihannya hanya: (a) **PC Windows** (termasuk mini PC Windows bekas) yang sudah terpasang driver Omron USB/CX-Server sebagai bridge ke MQTT/Node-RED; atau (b) **[OPINI/ANALISIS]** *hardware I/O bridging* (menghubungkan output relay/transistor PLC ke optocoupler/GPIO ESP32 untuk status/trigger bit tertentu — murah & latensi fisik <5 ms, tetapi tidak bisa membaca register DM/analog tanpa konversi tambahan).

---

## 4. Protokol ke Sisi IoT (Analisis Overhead Latensi)

| Opsi Protokol / Transport | Karakteristik & Latensi Terukur | Kesimpulan | Sumber |
| :--- | :--- | :--- | :--- |
| **MQTT Raw TCP (QoS 0)** | Fire-and-forget, header minimal 2 byte, tanpa `PUBACK`. Pada benchmark Open MQTT (LAN, skala kecil-menengah 1K:1K): **~0,25 ms** (Mosquitto & NanoMQ), **~0,27 ms** (EMQX). | **Tercepat & paling ringan** untuk telemetri real-time di LAN | [EMQX Benchmark 2023](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023), [Mosquitto vs NanoMQ](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mosquitto-vs-nanomq) |
| **MQTT Raw TCP (QoS 1)** | Wajib handshake `PUBLISH`→`PUBACK`. Skala kecil LAN: **~0,25 ms** (Mosquitto), **~3 ms** (EMQX). Skala berat / fan-out tinggi: Mosquitto (single-thread) bisa melambat drastis (>350 ms), sedangkan EMQX stabil di **1,5–3 ms** rata-rata. | Cocok untuk **perintah/alarm** yang tak boleh hilang; untuk 1–20 klien SMK, Mosquitto/NanoMQ masih sub-milidetik hingga beberapa ms | [EMQX vs Mosquitto](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-mosquitto), [Benchmark Repo](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHkOIU1z0900EG4BdjZmkfMZlZ9tf2qLsY2XaB024CsfcEkLpRsfSQaWiYljnd8EJ0n_RbyY9eF5dyuzYbfnMvESwKQkUWNsaw8Olcrx-nXZMVFLGsm8DKlKYQDVjwybxi7AzZHCT-TuLxDezzYhO-vJGxW4F00_ADqebJluW4R-0egqqwSgTP6vWZDdK3DFpQiG-_NK-odJdy1SpUk--E=) |
| **Broker Lokal: Mosquitto vs NanoMQ vs EMQX** | **Mosquitto** (single-thread C, RAM ~10–30 MB): paling irit untuk STB/Pi/SMK. **NanoMQ** (multi-thread C/NNG, RAM ~30–50 MB): baik untuk edge multi-core. **EMQX** (Erlang, RAM ~300–500+ MB): unggul di ribuan klien/fan-out besar. | Untuk SMK/industri kecil: **Mosquitto** (atau **NanoMQ** di SBC multi-core) | [EMQX vs NanoMQ](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-emqx-vs-nanomq), [Mosquitto vs NanoMQ](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mosquitto-vs-nanomq) |
| **MQTT over WebSocket** | Tambahan HTTP Upgrade + framing 2–14 byte + XOR masking client-to-server; browser tidak memberi kontrol `TCP_NODELAY`. Studi/benchmark LAN menunjukkan Raw TCP MQTT lebih cepat & lebih rendah jitter dibanding MQTT over WebSocket (~15–45 ms vs ~2–10 ms pada pengujian referensi). | Hanya pakai untuk **dashboard browser**; jalur PLC/Gateway↔Broker wajib **Raw TCP MQTT** | [HiveMQ](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQE3Qnw9w0WmTzDWNg4DBpBgDJaVNvUD1jmH-JnObO9Eze4drs9hKYnzDlPWSsh0YGZfRaN4iDO9JtERGZGuUSHfLDbyF2RGc7UqvKx09W2flGGvH8iXsDMePofg70-SMDqCNPuLL21fBiWN_jI29YyiCYS9wifjn5AKXMIntF5wumT_36o08z-x2oEZ7FPVNGPHytwK), [Benchmark Raw vs WS](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHLUeYB91D08YVu1Ndxi5Z9d4HENfEYta_SS_rmE2I2DSPhzrZYCpppH2a4K5RTksGEMdR8jqBsdAwbjaV4lt4xvAUCcPZCmhujdXYRSSX-o5Zah7hCiLEf6xi0XQqvlxCvhs5GApZ7FIAj2efI1ZhrUFoVUIehq6RNoFee) |
| **Tailscale / WireGuard VPN** | **Direct P2P (UDP hole-punching):** tambahan overhead hanya **+0,2 hingga +0,85 ms** (vs kernel WireGuard +0,05–0,15 ms). **DERP Relay (TCP/TLS fallback saat UDP/NAT diblokir):** tambahan **+10 hingga +150+ ms** plus jitter TCP. | Sangat layak untuk akses remote **asalkan status `direct`** (cek `tailscale status`); bila kena `relay` (DERP), latensi melonjak | [Tailscale Connection Types](https://tailscale.com/kb/1257/connection-types), [Tailscale Benchmark](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEvgfOon7XI8F2kVy6yYffqozUns0S0OhpA7rHixXUA7bViOQ2Y93bzg6wsk72WrWfRMLmi24M9SjhLcwIva5Hm7PT1-zspnbeJ22IVsfeivbg3nQf7nRITgFhSdP-XdEeFy9PlwIpUbG4=), [DERP Latency](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQH22Xa8R8n-Pkr1wHLpRHl7Iw3kqshkqASEdZyDLnTLkeWvIs21oN07lkJiZiXIlDfZU5A8vLh4WAnh0nYDglkdYfvJpiprVda5bwilu57DO0wQ-GG3fRFLf7byix5cxZHkl-C3ZLS2wQzpz8_63So=) |

---

## 5. Ringkasan Angka Latensi (Fakta Bersumber vs Perkiraan)

### A. Fakta Bersumber
- **Waktu eksekusi instruksi dasar (`LD`) PLC Omron:**
  - `CP1E`: **1,19 µs** min (MOV: 7,9 µs) — [Omron W479/W483](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFkXZrqGvayh4JoPpt1hjK4tST7d0FTMHh1UrRm40c2P2TgueJUWhLM7rSYBSejfqYorsO-zk-6bobaMv6eWg0wLGPyNzb-7lrOTwnbMLE6SkTyUS3pVY24mbRw3HR5meliL6oiK-GycECywxhpVx0J_69aSXw=).
  - `CP1L`: **0,40 µs** (M) s.d. **0,55 µs** (EL/EM) min; overhead umum ~0,4 ms — [Omron W451](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFCzvafclT1PnePkX9xzsw_H6CjUb5uEe8ZOcCTlwY4Odj1eXSiuNmWG0AdJWk27QkzjURc26D-BA--xRv_0k9wFU2P-JHn_NCV9XLOfQjuNo-G4jHP0IeHNRHkx5HNmb8OBjOtOgAfOb1zn6Ty-jVohwoTs84=).
  - `CP1H`: **0,10 µs** min — [Omron W450](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGoskgBJOqIbA1_ZY9HpPjxbdrsbVvtgqE5C59ysjI1Y4Q4cgBhrfjUKd_PTiW3L64sO6xqpqk7lB2itFj-xI8N4sVltYbFQYGYItDlf-8yVv3p5igouNIcDArLacYH7G9vAqjSts4b9iyAqc30jTGVBO1gEb8=).
  - `CP2E`: **0,23 µs** (MOV: 1,76 µs); overhead ~0,1–0,2 ms — [Omron W613](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQG0611ef0GJHAN069Bn4lDAx6VvaJ2osKUiiYSZvffmxCCIu5kQYkCujzIiEX_RBzkC-UYsxluC3jvIC9hlYSlsoedqGBU0wB2o1wwxg7w4iFMj7BHoNMPAvOOqut33HJQa-WCCu-1SD2p3GyRPkwrtPMlwSpo=).
- **EtherNet/IP Packet Interval (RPI) minimum pada `NX1P2`:** **2 ms** (unit ver >1.02; 10 ms untuk ver ≤1.02), bandwidth hingga 3.000 pps — [Omron W578](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEyPDGkXqK78589QO0Q0neMB-q3zsd5isFdTe7kaoNKpA8fYoxrIy2CzxzKyDK33ouZ2quMCr0RZi-HtNFRJMmsZ4OwK6CTuBPXwosDKKNKgZNxFFYlRmTg7XkQAqV704pJVv1qthjovSurjhh06g==).
- **MQTT Broker LAN (QoS 0, skala kecil):** **~0,25–0,27 ms** — [EMQX Benchmark 2023](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023).
- **Tailscale WireGuard overhead:** **+0,2–0,85 ms** (Direct P2P UDP) vs **+10–150+ ms** (DERP TCP relay) — [Benchmark](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEvgfOon7XI8F2kVy6yYffqozUns0S0OhpA7rHixXUA7bViOQ2Y93bzg6wsk72WrWfRMLmi24M9SjhLcwIva5Hm7PT1-zspnbeJ22IVsfeivbg3nQf7nRITgFhSdP-XdEeFy9PlwIpUbG4=).
- **Penalti Nagle + TCP Delayed ACK tanpa `TCP_NODELAY`:** tepat **~40 ms** per stall di stack Linux/Windows modern (historis hingga 200 ms) — [ExtraHop](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQH0FPw0zutIANdzfXZaJEaNl2dKjyoEzqM-Q__FkNQgmM0GLpy7IPsqrtvr4OHDDfqISSEEQE7gK1KNGX199-4P4Ex5WIT3wOaD92kpHaX_7RSND2z9gJmklbEYVrFG6Rv8VF5BClVQHjv9wK4xQjxp7r8oRJa29wtpEWg_Hw==), [Nagle Stall](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHAY1b7vqUZsMEEKZbmrCefgu8Z3VugT-x42YdwYGj-rdUo2nzkvey7r2E9PCpDg1D5JfmUu_AWQ1mWK_FmaO7mgorfTD69WZN7eDJnKTBYOQq6ppFPlc3HpFOt70WULXDBEjY-OcWw2XVOwlOv7PKsD8gYMt_QCD4l6SA6cxI1mR3DaQ==).

### B. Perkiraan & Kalkulasi Lapangan **[PERKIRAAN]**
- **Scan time total program SMK/industri kecil (500–2.000 step):** **[PERKIRAAN]** `0,5–5 ms` (CP1L/CP1H/CP2E/NX/NJ); bisa `2–8 ms` pada CP1E.
- **Respon FINS/UDP per request di LAN (100 Mbps kabel):** **[PERKIRAAN]** `2–8 ms` (NX1P2/NJ), `5–20 ms` (CP1L-EL/EM), `10–30 ms` (CP2E-N / CIF41) — sangat bergantung scan time PLC & beban komunikasi.
- **Transaksi serial Host Link (kalkulasi teoritis lapisan fisik, 11 bit/byte format `7E2`, total ~40 byte request+response):** **[PERKIRAAN]** pada `9600 bps` butuh **~46 ms** waktu kirim kabel saja (+1–5 ms scan PLC → **~50–65 ms/request**); bila dinaikkan ke `115.200 bps` turun drastis menjadi **~3,8 ms** di kabel (+scan PLC → **~6–12 ms/request**).
- **Waktu tunggu polling rata-rata:** **[PERKIRAAN]** `0,5 × interval polling` (misal polling 50 ms menambah rata-rata **25 ms**, worst-case 50 ms).
- **Propagasi LAN Ethernet kabel vs Wi-Fi:** **[PERKIRAAN]** Ethernet kabel `<1 ms` (jitter <0,5 ms); Wi-Fi 2.4 GHz `2–10 ms` rata-rata namun bisa melonjak `30–100+ ms` saat interferensi/retransmit.

---

## 6. Teknik Menekan Latensi (Checklist Teknis)

1. **Event-Driven Push (Report-by-Exception) daripada Polling:**  
   - Di PLC ber-Ethernet (CP1L-EL/EM, CP2E-N, NX/NJ), picu `@SEND(090)` (FINS/UDP) atau Socket Services saat terjadi *rising/falling edge* perubahan status/alarm ([Omron FINS Push](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEWBh0DIAlm8NOvVwNMRtGSLJIeYeDPzpgv24TmqTWZ-WP-N8hE0UKcRAHyYNP-IPxhwsKwEWiq-HnQpi7bXxu78HHsLt89ptmQp1uz_D9FiMpjdMXpQrf1zPLcvSx6FsbuiCLBi25z93-uIJJo3ZjVzIrMaWtcdErbGjYODQ==)). Di NX/NJ bisa langsung publish MQTT via `SYSMAC-XR020` saat nilai berubah.
   - Jika terpaksa polling (mis. Host Link serial/Modbus), kirim ke MQTT hanya jika nilai berubah (**Report-by-Exception / RBE node** di Node-RED atau `if (val != prev)` di ESP32) agar tidak membanjiri broker/dashboard.
2. **Block Read (Baca 1 Blok Memori Kontigu):**  
   Kumpulkan seluruh status bit & nilai sensor di PLC ke blok register berurutan (mis. `D100–D120`), lalu baca **1 kali transaksi** (bukan 20 request terpisah) ([EnvisionSCADA](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQGkST9B9q-5gmKdssgXuqdzLrD_Ov_kcSeRhxC-c64saKLyTv7xb-EmgB5vq7Tw1-HuVTyizgk-3m26ykRVPolBq_tKYXp6zYHpXRWji4itEHoRlDPyOoNUsp1JlUgIXoVmVLtgXFQAkZ076sFLzrvbH_KM3WhSHG3O1g==)).
3. **Naikkan Baud Rate Serial (bila pakai RS-232C/RS-485):**  
   Jangan biarkan di default `9600 bps`; naikkan ke `38.400` atau `115.200 bps` (untuk kabel pendek <15 m) agar waktu transmisi serial turun hingga ~10×.
4. **FINS/UDP dibanding FINS/TCP & Raw TCP MQTT dibanding WebSocket:**  
   FINS/UDP menghindari overhead handshake TCP ([node-red-contrib-omron-fins](https://github.com/Steve-Mcl/node-red-contrib-omron-fins)); jalur gateway↔broker pakai Raw TCP MQTT (port 1883).
5. **Aktifkan `TCP_NODELAY` (Matikan Algoritma Nagle):**  
   Wajib pada klien & broker MQTT berbasis TCP (termasuk ESP32 `client.setNoDelay(true)` dan konfigurasi OS/broker) untuk menghindari penalti **40 ms** akibat benturan Nagle + Delayed ACK ([Nagle/Delayed ACK](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHAY1b7vqUZsMEEKZbmrCefgu8Z3VugT-x42YdwYGj-rdUo2nzkvey7r2E9PCpDg1D5JfmUu_AWQ1mWK_FmaO7mgorfTD69WZN7eDJnKTBYOQq6ppFPlc3HpFOt70WULXDBEjY-OcWw2XVOwlOv7PKsD8gYMt_QCD4l6SA6cxI1mR3DaQ==)).
6. **Taruh Broker MQTT & Node-RED di Edge (LAN Lokal) + Kabel Ethernet:**  
   Jangan kirim data PLC langsung ke broker cloud publik lalu balik lagi ke dashboard lokal; jalankan Mosquitto/NanoMQ di SBC lokal yang terhubung via kabel Ethernet (hindari Wi-Fi untuk jalur utama).
7. **Gunakan QoS 0 untuk Telemetri Cepat, QoS 1 Khusus Perintah/Alarm:**  
   QoS 0 menghilangkan round-trip `PUBACK` ([EMQX Benchmark](https://www.emqx.com/en/blog/open-mqtt-benchmarking-comparison-mqtt-brokers-in-2023)).
8. **Pastikan Tailscale Berjalan `direct` (Bukan DERP Relay):**  
   Verifikasi via `tailscale status` agar remote monitoring hanya menambah <1 ms overhead enkripsi di atas RTT internet ([Tailscale KB 1257](https://tailscale.com/kb/1257/connection-types)).

---

## 7. Perkiraan Harga Komponen di Indonesia (Desember 2026)

> *Catatan: Seluruh harga di bawah adalah rentang harga eceran marketplace Indonesia (Tokopedia/Shopee) berdasarkan pencarian web per Desember 2026; dapat berubah sesuai toko, kondisi baru/bekas, dan status ori/OEM.*

| Komponen | Fungsi | Kisaran Harga (IDR) | Sumber |
| :--- | :--- | :--- | :--- |
| **ESP32 DevKit** | Mikrokontroler Wi-Fi / bridge IoT | Rp35.000 – Rp85.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQEVudC707LrASWu3jSUNuTCLddTQCTWc-VMF5LsUEvhhQ9HlhSgQBpLHjN8wO_qwqfToB3wm_3cPtn6jezKgXHFz2wWwLDS9zN-0buFKNnCsfQn1kj5j9-yK4ttGeaTVlsLOPOwOO3ENAYxDaMV4rvAGkYC2MLc-ecVKYsqFJ7qKZUgxc7lBQ9aFxY_lTHGVOTOZQ==) |
| **Modul MAX485 (TTL–RS485)** | Transceiver serial RS-485 untuk ESP32 | Rp7.000 – Rp15.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFlqtMsDGRZrvokl4oHacomX4SxFnPzYfqt174HP8q0A5VFZg0hnuGIDLoDDZzZiG5Q9fWtvv7Isea-JqbCHkvi2ohCNfjaWNmapYd1_VKjwh3kfKHtUlOm0hZOhiYRhL756Ak7YyZ8gmfXyWZ_2dE-6Gv-FmMNmW5EcvkZrQQVuI_JZhKgsmVwd5C4ATJ_7OAxZw==) |
| **Modul MAX3232 (TTL–RS232)** | Transceiver serial RS-232 untuk ESP32 | Rp3.000 – Rp15.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHoAnaVv5oRYg9beSdcdGEH3kfTY-oK0kpdHSALhBVwV4p0vab3xzqCb0usyeRnj397zcw5xAgFF7oeTX93oVWgoC-vHZGI9-3S30WOstTZ31F5SACIgJ07x6H9zakYt1ofhWbl6qpXcbuGpb9Dvm_vBa8Gb0Z-yABXcQllKEgdoWqx_Wy_hoy9A7F79BEWf2YYqK0=) |
| **Modul Ethernet W5500 (SPI)** | Tambahan port LAN kabel untuk ESP32 | Rp35.000 – Rp125.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQG4_ARqUrfQVd4dVcYjRSgffT5joMEDO0vrXqZn7PLmcUaQTvvCcKNZKU-xLnRH9WoTlGI4FkCNTwTqxRWFjF3jvhaLOKYsGsdgIJnBHwzJ67m0qYF6k5hNRChz0hs_UVukajnv6OX41YhmAjHT-2k5dW7oASFvJBVy1mYt6BtanKtAFJ5yrnnIlWYpBLludJDD) |
| **USB to RS485 (CH340 / Industrial)** | Penghubung serial ke SBC/PC | Rp15.000 – Rp50.000 *(CH340)* / Rp60.000 – Rp250.000 *(Industrial)* | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFcDvgOj9hp6UxTQjhJWBr-tDO5aA33_qljpOo9ToIHH9pqtPpq6gNG87s9boAK9ycrzbF2mbI23sf3XDHUIYuosUtItwYX4YXE5vW1L9lo-YEJhT2DemB0lOOLfYm9FDqicfFsq_jcaMjotWerqrBtTbsyv7SUsjQ5n3Hyktai18Pv_vUqcC7GHSky3EZZvvBseIwDYFqQbg==) |
| **STB HG680P (Armbian Linux)** | Mini server murah (Node-RED + Mosquitto + Tailscale + Ethernet) | Rp135.000 – Rp300.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQH8rRF8Xih8pffOZc86BrJR0hUdxn4PQkLP9TnmuBiAwqWbYj1BHl7hpGML2p7PxpwUFFMoclkpf6uJifWXnwTeTffkW6jEk1HM1elDII946t8cPGtUB0CCLXP6prDn5NYpBUB3-e0z9Gpp3vjz40Vnj20lOfoFvq6GUdpi6tAFnqSuO5P_4C6iMjVkDbw_OLl4xIxnArrMPwasLo-Svw==) |
| **Raspberry Pi Zero 2 W** | SBC kompak | Rp350.000 – Rp750.000+ | [Estimasi Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHz4g_TQbBi8a8ZdS2hOGjJlEr2DG8SMY8o-PeTjBdIhYq1Cxxplp6CL5eUiYssPCmy2tGSEcjA9McdrVEKzGfjKVn28SeBqu7f6PrtLf3A2ZgMVfkk_2FoWK0_UG5HiuJjQs5ydKET8VgT2DFhTlQq6jENyekDCpc6BT2iFBNZp8RNZqM5jVRd-WlyudWBsNXm7J39FQ==) |
| **Orange Pi Zero 3 (1GB / 2–4GB)** | SBC dengan Ethernet bawaan | Rp650.000 – Rp850.000 *(1GB)* | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHz4g_TQbBi8a8ZdS2hOGjJlEr2DG8SMY8o-PeTjBdIhYq1Cxxplp6CL5eUiYssPCmy2tGSEcjA9McdrVEKzGfjKVn28SeBqu7f6PrtLf3A2ZgMVfkk_2FoWK0_UG5HiuJjQs5ydKET8VgT2DFhTlQq6jENyekDCpc6BT2iFBNZp8RNZqM5jVRd-WlyudWBsNXm7J39FQ==) |
| **Elfin-EW11 (RS485–WiFi)** | Gateway industri serial ke Wi-Fi | Rp350.000 – Rp390.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHfKkIQkSbyanTstCMlX2AjhJ5YkAslRzLtphty5yR1FFPOEa3-85lILtMnWbt6R8VfVevqzeQ-DXO98XVavy0Ba_9NeotrSjlh4U7ABiZsMoVIYHAvbPNjkGebh6NQU1rbr7AfaP-X090GMw2oV6QXLV1fl0lc2aswiBxkMYb3olk37YpOoV-KTD9oRuYUKyyT) |
| **USR-TCP232-304 (RS485–ETH)** | Gateway industri serial ke Ethernet | Rp370.000 – Rp430.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQH0YiUGTpYZAQB3HkIS-i_gL27Q3jWU_ujG5ej-j3iJA_4TVVC1-Sc1XRkpTqhmGZoARFVjXx_ClnjvlWZzS8A7VT-Hjk6dVSwW99ESAjoM6LrM1OO7x2BsN3c9gpfMC046bpygmGPt1-jOCpMrV4nNiJ9BxlLpsf41UHiihRfYn1Hm5Sjmhq2R-4pbZDFVnf7pO4cEa5lblxNl) |
| **Waveshare RS485 to ETH (B)** | Gateway DIN-rail (Modbus + MQTT) | Rp500.000+ *(varian ETH industrial)* | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQF8GwpXamzFaVGXP-IodXdn3n0QYcYLCTOY_w-77IeKgLj62jssdWT5u405e71XrS2nfnhdBvP-FInlUpvBbsK3DAVAsx_HLTP-dlb7iIjUGlaqy3L4ACiTdEVNAvyxTn74DrqOY-lhZGb8RYRg5gjaiLLjsBvkKPCgs9C08-xE-bEqlI4T2kVrAmgZJ7Ft8mTCWa2FsQBO0mtbkqbRWx1Mr7oWytcWZrlZTZXC6tP7I2ip-s3MEQP0) |
| **Omron `CP1W-CIF01` (RS-232C)** | Option board serial PLC CP1/CP2E | Rp340.000 – Rp450.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHYktxGekJuCvvFcLPaGTrSJHNwYUe8DxHGqbk9exyZjtbtwbFuOi4cwwuk-k2to80RYwbr6YjgrHAOuBBEzBk634BxUpkoO_rb-j8w7yAqLYcLlMvSllMNhU1uOoPMyR9hWWq7s1982NMoFClUff2q30OMgoqDxxJsFLC7UwhmdHvmH4mhIUT8_eEFlKd5WLLJk-7pz9o=) |
| **Omron `CP1W-CIF11` (RS-422/485)** | Option board RS-485 PLC CP1/CP2E | Rp340.000 – Rp550.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQFB-3SzrHQOIuNx7cZu4wknmeGJGxzI8hh5T__kdzBIdaf4rHMZc8Zt8AR5MI6EPOu92Gq3L_Wvpn2wLjtWtz2la-FP13Hyx7UNa4gusKnV1l9NLiiUE-LvQHawJ2sB0CKcF_iOExxQ7SKkzQ9OX-MBpJFzxTVPtTVh1MvAQ8Qu4ksJX6KCzUc5sdOsrYLxLySI) |
| **Omron `CP1W-CIF41` (Ethernet)** | Option board Ethernet PLC CP1 (bukan CP2E) | Rp1.900.000 – Rp2.600.000 | [Tokopedia](https://vertexaisearch.cloud.google.com/grounding-api-redirect/AUZIYQHvP0H90armSMC3k0kCyyDjB-OAWAY-uW5F4dCf3kdbxUqBKe3WrHroekRvCC9Az25AMusXppOIRA4yyVJwQ8TJRvRecld5VTRorl0XN57iUtSmPB0L-hKCcYqvet57jsUOXaBf1PfQkVQbL7nGbrayXB269i1TatmAPTKZ3pM899S2cxuFv3hsk8uMjHGRNQfhOy31CEU=) |

---

## 8. Rekomendasi 3 Arsitektur

> *Seluruh angka rincian tahap di bawah adalah **[PERKIRAAN]** yang disintesis dari spesifikasi dan benchmark pada Bagian 4–5 (asumsi jaringan lokal/LAN stabil, belum termasuk RTT internet saat akses remote).*

### Arsitektur A — Paling Murah (Untuk PLC Serial: CP1E-N / CP2E-S / CP1+CIF01/CIF11)
- **Cocok untuk:** Praktikum SMK dengan budget minimal (~Rp50.000–Rp100.000 jika PLC sudah punya port RS-232C bawaan seperti CP1E-N; tambah ~Rp350.000 jika perlu `CP1W-CIF01/11`).
- **Diagram:**
  ```text
  [PLC Omron] --RS232/485 (115200 bps)--> [MAX3232/MAX485 + ESP32] --WiFi/W5500 (MQTT QoS0, TCP_NODELAY)--> [Mosquitto + Node-RED di PC/Laptop/STB]
  ```
- **Perkiraan Latensi End-to-End (LAN) [PERKIRAAN]:**
  - Scan PLC: `1–5 ms`
  - Polling wait (interval 20 ms, rata-rata ½): `~10 ms` *(atau ~0 ms bila PLC push via `TXD` No-Protocol)*
  - Transaksi serial Host Link 115.200 bps (1 blok baca): `~5–10 ms` *(bila tetap 9600 bps: `~50–65 ms`)*
  - ESP32 parsing + MQTT QoS 0 (LAN Wi-Fi): `3–10 ms` *(dengan W5500 Ethernet: `1–3 ms`)*
  - Mosquitto lokal + Node-RED: `1–3 ms`
  - **Total estimasi LAN:** **`~20–38 ms`** (via 115.200 bps + Wi-Fi) atau **`~12–25 ms`** (bila pakai W5500 Ethernet).

### Arsitektur B — Paling Cepat / Mendekati "Zero Latency" (Untuk PLC Ethernet: CP1L-EL/EM, CP2E-N, NX1P2, NJ)
- **Cocok untuk:** Target latensi terendah & stabilitas tinggi. Biaya tambahan sangat murah (**Rp150.000–Rp300.000** untuk STB Armbian, atau **Rp0** jika sudah ada PC/server lokal; pada NX/NJ bahkan bisa MQTT langsung via `SYSMAC-XR020` ke broker edge!).
- **Diagram:**
  ```text
  [PLC Omron Ethernet] ==LAN Kabel 100M (Event-Driven FINS/UDP @SEND atau MQTT XR020)==> [Edge SBC: NanoMQ/Mosquitto + Node-RED] ==Tailscale Direct (Remote)==> [Klien/Dashboard]
  ```
- **Perkiraan Latensi End-to-End (LAN) [PERKIRAAN]:**
  - Scan PLC: `0,5–3 ms`
  - Polling wait: **`0 ms`** *(karena event-driven push `@SEND(090)` FINS/UDP atau MQTT `SYSMAC-XR020` saat perubahan bit)*
  - Pengiriman FINS/UDP atau MQTT direct lewat kabel Ethernet: `1–5 ms` *(NX/NJ)* / `3–10 ms` *(CP1L/CP2E-N)*
  - Broker lokal (Mosquitto/NanoMQ, QoS 0, `TCP_NODELAY`): `<1 ms`
  - **Total estimasi LAN (event-driven):** **`~3–10 ms`** (NX/NJ) atau **`~5–15 ms`** (CP1L-EL/EM, CP2E-N).
  - *Bila akses remote via Tailscale Direct:* tambah `RTT internet + 0,2–0,85 ms`.

### Arsitektur C — Paling Seimbang untuk SMK & Lanjutan Jobsheet Sebelumnya
- **Cocok untuk:** Transisi mulus dari jobsheet `ESP8266 + MQTT + Node-RED + Tailscale` tanpa coding C++ low-level di mikrokontroler. Biaya **~Rp170.000–Rp350.000** (STB Armbian HG680P + kabel LAN atau USB-RS485/RS232 industrial).
- **Diagram:**
  ```text
  [PLC Omron] --Ethernet (FINS/UDP) atau USB-RS232/485 (Host Link/Modbus)--> [STB Armbian / Orange Pi: Node-RED + Mosquitto + Tailscale] --> [Dashboard Lokal & Remote]
  ```
- **Perkiraan Latensi End-to-End (LAN) [PERKIRAAN]:**
  - Via Ethernet (`node-red-contrib-omron-fins`, block read, polling 20–50 ms + RBE): **`~15–40 ms`** (rata-rata), atau **`~5–15 ms`** bila ditambah trigger push FINS/UDP.
  - Via Serial (`node-red-node-serialport`, 115.200 bps, polling 30–50 ms): **`~25–55 ms`**.
- **Alasan rekomendasi:** Semua komponen software (Node-RED, Mosquitto, Tailscale) identik dengan jobsheet SMK sebelumnya; cukup 1 perangkat edge murah ber-Ethernet kabel; mudah di-debug oleh siswa.
