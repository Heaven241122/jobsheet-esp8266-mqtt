# Log Percobaan Nyata (tanpa PLC fisik)

Dijalankan oleh ketua (Claude) di laptop user, 20 Desember 2026. PLC Omron **tidak** tersambung ke laptop ini, jadi percobaan hanya mengukur bagian yang bisa diukur tanpa PLC.

## P1 — Simulasi FINS/UDP di loopback (127.0.0.1)
- **Tujuan:** mengukur berapa besar overhead stack jaringan + perangkat lunak gateway untuk satu siklus tanya-jawab FINS, tanpa waktu scan PLC.
- **Cara:** PowerShell (.NET `UdpClient`). Klien mengirim frame FINS asli perintah **0101 Memory Area Read** (area DM `0x82`, alamat 0, 10 word, header 10 byte, ICF `0x80`, SID berubah tiap request). "PLC tiruan" di port 19600 langsung membalas frame respons (ICF `0xC0`, end code `0000`, 20 byte data). 2000 kali, 100 pertama dibuang (pemanasan).
- **Hasil (n = 1900):** min **0,149 ms**, median **0,177 ms**, p99 **0,972 ms**, maks **15,261 ms**.
- **Arti:** overhead perangkat lunak + stack UDP di PC sekitar 0,2 ms. Lonjakan sesekali (maks 15 ms) berasal dari penjadwalan Windows / garbage collector .NET — bukti bahwa **gateway di Windows biasa tidak deterministik**; untuk latensi stabil pakai Linux (Raspberry Pi / mini PC) atau mikrokontroler, dan ukur p99, bukan rata-rata.
- **Batasan:** tidak ada kabel fisik dan tidak ada waktu scan PLC. PLC asli menambah waktu siklus (umumnya beberapa ms) + waktu layanan komunikasi.

## P2 — Ping ke router LAN
- **Antarmuka laptop:** Ethernet kabel 1 Gbps.
- **Hasil (n = 30, resolusi ping Windows 1 ms):** min **1 ms**, median **3 ms**, maks **6 ms**.
- **Arti:** router rumahan membalas ICMP dengan prioritas rendah, jadi angka ini batas atas kasar untuk 1 hop LAN. Di jaringan kabel khusus (switch, tanpa router) 1 hop biasanya < 1 ms. Ping ini **bukan** latensi PLC.

## P3 — Polling vs push event-driven (simulasi FINS/UDP loopback)
- **Tujuan:** mengukur berapa lama perubahan bit di PLC baru diketahui gateway, untuk polling dengan berbagai interval vs PLC yang langsung mengirim (push, meniru `SEND(090)` = FINS 0102 Memory Area Write ke gateway).
- **Cara:** "PLC tiruan" dan "gateway" di satu laptop (127.0.0.1). Perubahan bit terjadi pada waktu acak (20–220 ms). Polling: gateway tidur `Thread.Sleep(interval)` lalu mengirim FINS 0101 baca 1 word; latensi = waktu terdeteksi − waktu perubahan. Push: begitu bit berubah, PLC tiruan langsung mengirim frame FINS 0102 ke gateway. 60 kejadian per skenario.

| Skenario | min | median | p95 | maks |
|---|---:|---:|---:|---:|
| Polling 50 ms | 1,39 | 28,44 | 60,17 | 63,74 ms |
| Polling 10 ms | 0,21 | 8,37 | 15,24 | 16,53 ms |
| Polling 1 ms | 0,19 | 8,12 | 14,78 | 40,15 ms |
| **Push event (FINS 0102)** | **0,09** | **0,15** | **0,30** | **0,54 ms** |

- **Arti:**
  1. Polling menambah latensi rata-rata ≈ ½ interval dan terburuk ≈ 1 interval (50 ms → median 28 ms, maks 64 ms).
  2. **Polling "1 ms" di Windows ternyata sama lambatnya dengan 10 ms** — `Sleep(1)` tidur ±15,6 ms karena resolusi timer Windows. Mempercepat polling di Windows tidak menolong; perlu OS lain atau cara push.
  3. Push event-driven 100× lebih cepat (median 0,15 ms) dan stabil — inilah cara paling mendekati "zero latency" di sisi gateway. Pada PLC asli tetap ditambah waktu scan PLC (instruksi SEND dieksekusi saat scan) + waktu layanan komunikasi unit Ethernet.
- **Batasan:** loopback, tanpa kabel dan tanpa PLC asli; angka absolut berbeda di perangkat nyata, tetapi perbandingan polling vs push berlaku umum.

## Yang belum bisa dicoba
- Pengukuran dengan PLC Omron asli (perlu model PLC, kabel LAN, dan IP PLC).
- Broker MQTT lokal (Mosquitto/Node-RED belum terpasang di laptop ini).
- Overhead VPN Tailscale ke perangkat jarak jauh.
