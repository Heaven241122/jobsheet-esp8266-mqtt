# Brief Riset — IoT dengan PLC Omron, target "zero latency"

Ketua: Claude · Wakil (riset terbaru): Antigravity · Penulis laporan: Kimi

## Permintaan user
Cari cara membuat sistem IoT memakai **PLC Omron** (sudah punya), cara apa pun boleh, dengan target **zero latency** dan **alat yang terjangkau**. Untuk konteks: sebelumnya kami membuat jobsheet ESP8266 + MQTT + Node-RED + Tailscale untuk SMK.

## Tafsiran ketua (silakan dibantah)
- Latensi nol mutlak mustahil (kecepatan cahaya, waktu scan PLC, pemrosesan stack jaringan). Target realistis: **latensi end-to-end serendah mungkin dan deterministik**, dalam orde **milidetik di jaringan lokal**. Internet/cloud hanya untuk monitoring, bukan loop kontrol.
- Model PLC belum diketahui. Pembahasan harus mencakup seri yang umum di SMK/industri kecil Indonesia: **CP1E (N/NA/E), CP1L (L/EL/EM), CP1H, CP2E, NX1P2, NJ** — sebutkan port bawaan dan opsi komunikasinya.

## Hal yang perlu diriset (wakil)
1. **Jalur komunikasi** per seri PLC: Host Link (C-mode/FINS) via RS-232C/RS-485, Modbus RTU (Easy Master/Slave), FINS/UDP & FINS/TCP via Ethernet bawaan atau option board (mis. CP1W-CIF41), Modbus TCP (CP2E-N?), EtherNet/IP tag data link (NX/NJ), OPC UA (NX/NJ — model dan firmware mana yang mendukung?), MQTT langsung dari PLC (ada library/FB resmi Omron untuk NJ/NX?).
2. **Gateway terjangkau**: ESP32 (+ modul RS-485/RS-232 atau W5500 Ethernet), Raspberry Pi / mini PC dengan Node-RED (node FINS seperti `node-red-contrib-omron-fins`, Modbus), gateway industri murah, dan alternatif lain.
3. **Protokol ke sisi IoT**: MQTT (QoS 0 vs 1, broker lokal Mosquitto/EMQX/NanoMQ), WebSocket, MQTT over Tailscale/VPN, dll. Mana yang menambah latensi paling sedikit?
4. **Angka latensi**: waktu scan PLC, waktu respon FINS/Modbus per request, waktu polling, waktu kirim MQTT LAN, dan overhead VPN. Beri sumber untuk setiap angka (datasheet/manual Omron, dokumentasi resmi, pengukuran yang dipublikasikan). Bila tidak ada sumber, tandai sebagai **perkiraan**.
5. **Teknik menekan latensi**: event-driven vs polling, report-by-exception, polling interval, membaca blok memori sekali (bukan banyak request kecil), menaruh broker di edge, kabel vs WiFi, QoS 0, Nagle/TCP_NODELAY, dll.
6. **Harga perkiraan** di Indonesia (Tokopedia/Shopee) untuk tiap komponen gateway/option board, dalam Rupiah, beserta catatan tanggal/sumber.
7. **Rekomendasi**: 2–3 arsitektur (paling murah, paling cepat, seimbang), dengan diagram teks sederhana, perkiraan latensi tiap tahap, dan total.

## Aturan
- Setiap klaim teknis wajib ada sumbernya (URL). Pisahkan **fakta bersumber** vs **perkiraan/opini**.
- Jangan mengarang nomor model, nama node, atau angka. Kalau ragu, tulis ragu.
- Tulis hasil ke `_catatan/_riset-wakil.md`. Jangan ubah file lain.
