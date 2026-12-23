# Pola dan Ide Kreatif IoT

Dari broker gratis sampai berbayar, dari ESP-NOW sampai VPN. Dibuat untuk bengkel SMK, rumah, dan usaha kecil.

## Jawaban cepat

| Pertanyaan | Jawaban |
|---|---|
| **Perlu VPN?** | **Biasanya tidak.** Alat cukup menyambung *keluar* ke broker lewat TLS |
| Kapan perlu? | Saat mau membuka Node-RED atau PC bengkel dari rumah. Pakai **Tailscale**, bukan buka port di router |
| Broker untuk praktikum | **Mosquitto** di PC atau Raspberry Pi: Rp0, tetap jalan tanpa internet |
| Broker gratis untuk dilihat dari luar | **EMQX Serverless**, cukup untuk sekitar 23 alat yang menyala terus |
| Kapan bayar? | Saat ada yang rugi kalau sistem mati |
| Tidak ada WiFi | Dekat: **ESP-NOW**. Jauh: **LoRa** |
| Ada PLC | Tetap lokal. Data boleh keluar, perintah dari internet jangan |

> **Penting:** paket gratis HiveMQ Cloud, yang sering muncul di tutorial, **tutup 31 Desember 2026**. Jangan dipakai untuk proyek baru.

![Peta pilihan jaringan](gambar/peta-jaringan.svg)

## Enam ide terbaik

1. **Tandon yang bertanya:** bot bertanya "isi sekarang?", manusia yang memutuskan.
2. **Detektif listrik bengkel:** mencari alat yang lupa dimatikan, hasilnya dalam rupiah.
3. **Kentongan digital:** pukulan diteruskan ke pos lain tanpa internet.
4. **Papan stok warung:** timbangan memberi tahu galon atau beras yang hampir habis.
5. **Buku harian mesin PLC:** mencatat jalan-berhentinya CP1E tanpa mengubah programnya.
6. **Gamelan jarak jauh:** dipukul di kelas A, berbunyi di kelas B.

Total ada 30 ide di [bab 04](04-ide-kreatif.md).

## Isi

| Bab | Buat apa |
|---|---|
| [01. Pola](01-pola.md) | 12 pola dasar bergambar, bahan untuk meracik ide sendiri |
| [02. Broker](02-broker.md) | Gratis, pasang sendiri, atau berbayar, lengkap dengan hitungannya |
| [03. Jaringan dan akses](03-jaringan-akses.md) | VPN, tunnel, CGNAT, LoRa, dan 5 susunan siap pakai |
| [04. Ide kreatif](04-ide-kreatif.md) | 30 ide dengan alat, pola, dan tingkat sulitnya |
| [05. Kasus dan resep](05-kombinasi-kasus.md) | 10 proyek nyata, 5 kegagalan terkenal, 8 resep dengan biaya |
| [Pemilih racikan](pemilih.html) | Jawab 6 pertanyaan, dapat rekomendasi dan diagram. Buka di browser |
| [Versi PDF](pdf/Pola-Ide-IoT.pdf) | Semua bab dalam satu berkas |

**Baru punya 10 menit?** Baca halaman ini, lalu coba pemilih racikan. **Mau mengajar?** Bab 01 lalu 04.

## Yang belum pasti

- Harga dan kuota dibaca Desember 2026 dan bisa berubah kapan saja.
- Kebijakan CGNAT dan harga IP publik tiap ISP belum ditemukan sumber resminya. Cek IP WAN router sendiri.
- Harga Adafruit IO+ dan Azure S1 belum terbaca langsung di halaman resminya.
- Semua ide dan resep adalah rancangan. Belum ada yang dirakit atau diuji.

## Pembuat

Claude (pola, gambar, broker, ide, pemeriksaan akhir), Antigravity (jaringan, kasus, dan review), Qoder (pemilih racikan).
