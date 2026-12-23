# 03 · Jaringan dan Akses Jarak Jauh: Perlu VPN atau Ada yang Lain?

Dokumen ini membantu Anda **memilih jalur jaringan** untuk proyek IoT di bengkel SMK, rumah, maupun lahan jauh—tanpa mengulang teori radio dan protokol. Untuk teori konektivitas, protokol, platform, dan keamanan, lihat [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md), [`04-protokol.md`](../riset-iot-lengkap/04-protokol.md), [`05-platform-data-analitik.md`](../riset-iot-lengkap/05-platform-data-analitik.md), dan [`06-keamanan-standar-regulasi.md`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md).

## Intinya

1. **Sebagian besar proyek IoT TIDAK perlu VPN.** Kalau semua perangkat cukup dipantau di bengkel (LAN saja), atau ESP8266/ESP32 cukup mengirim data **keluar** (*outbound*) ke broker cloud lewat TLS, VPN tidak diperlukan.
2. **VPN atau tunnel baru diperlukan** saat Anda ingin membuka layanan yang tinggal di PC/Raspberry Pi lokal (seperti Node-RED, Mosquitto lokal, Grafana, atau SSH) dari luar bengkel tanpa membuka port di router.
3. **Banyak sambungan rumahan dan seluler berada di belakang CGNAT** (satu IP publik dipakai bersama). Di sambungan seperti itu *port forwarding* tidak akan tembus, dan kalaupun tembus tetap berbahaya. Cek dulu punyamu, caranya di bagian 3.1.
4. **ESP8266 dan ESP32 bukan tempat memasang Tailscale atau `cloudflared`.** Pasang agen VPN/tunnel di PC, Raspberry Pi, atau router bengkel; biarkan ESP berbicara ke jaringan lokal atau keluar langsung lewat MQTTS.
5. **Jangan pernah membuka PLC ke internet.** Untuk PLC Omron CP1E-E20SDR-A (USB saja, lewat jembatan I/O optocoupler + ESP32), isolasi di jaringan lokal bengkel, batasi akses luar hanya baca-saja bila benar-benar perlu, dan pastikan tombol **STOP lokal (NC/*Normally Closed*)** selalu menang.

---

![Peta pilihan jaringan](gambar/peta-jaringan.svg)

## 1. Jawaban Tegas: Kapan TIDAK Perlu VPN dan Kapan Perlu?

Banyak pemula langsung memasang VPN padahal sebenarnya cukup koneksi biasa, atau sebaliknya membuka *port forwarding* padahal justru butuh VPN/tunnel. Patokannya sederhana: **siapa yang memulai koneksi?**

### Anda TIDAK perlu VPN jika:
- **Semua dipakai di satu tempat (LAN saja):** ESP8266/ESP32, Mosquitto, Node-RED, dan HP/laptop pengakses sama-sama berada di WiFi bengkel atau rumah. Tidak butuh internet, biaya Rp0, dan paling kebal serangan luar.
- **Perangkat hanya membuat koneksi keluar (*outbound*) ke broker cloud lewat TLS (MQTTS):** ESP8266/ESP32 menghubungi broker cloud (port 8883), lalu HP/browser Anda juga menghubungi broker atau dasbor cloud yang sama. Karena semua koneksi bersifat **keluar**, ini otomatis menembus CGNAT dan firewall rumahan tanpa VPN. (Rincian pilihan broker cloud gratis/berbayar lihat [`02-broker.md`](02-broker.md).)
- **Mosquitto lokal memakai MQTT Bridge keluar ke cloud:** ESP cukup berbicara lokal ke Mosquitto bengkel, lalu Mosquitto meneruskan topik pilihan lewat satu koneksi TLS keluar ke cloud. Anda tetap tidak perlu VPN.

### Anda PERLU VPN (atau Tunnel) jika:
- **Server lokal (Node-RED, Grafana, InfluxDB, Mosquitto lokal) ingin dibuka dari rumah/HP** tanpa memindahkan data ke platform cloud pihak ketiga.
- **Anda perlu merawat Raspberry Pi/PC bengkel dari jauh** (SSH, unggah flow Node-RED, cek log) saat berada di luar sekolah.
- **Ada beberapa bengkel/lokasi yang perlu saling terhubung secara privat** seperti satu LAN, misalnya mengirim data antar-server lokal di belakang CGNAT.

> **Catatan cepat istilah:** **VPN** (*Virtual Private Network*) membuat jaringan privat terenkripsi di atas internet. **Tunnel** (*terowongan*) meneruskan satu layanan tertentu (misalnya web Node-RED) keluar ke internet lewat agen perantara. **TLS** (*Transport Layer Security*) adalah enkripsi jalur komunikasi seperti gembok HTTPS di browser.

---

## 2. Perbandingan 9 Cara Menghubungkan Jaringan IoT

Harga dan batas gratis pada tabel berikut dicek di halaman resmi pada **Desember 2026** (lihat daftar URL di bagian Sumber). Untuk rincian biaya dan kuota broker cloud, rujuk [`02-broker.md`](02-broker.md).

| Opsi Jaringan | Butuh IP Publik? | Tembus CGNAT? | Bisa Langsung dari ESP8266/ESP32? | Biaya (dicek 2026-12) | Tingkat Sulit | Risiko Utama | Cocok Untuk |
|---|---|---|---|---|---|---|---|
| **1. LAN saja** | Tidak | Tidak relevan | **Ya** (MQTT/HTTP lokal) | Rp0 | Sangat mudah | Tidak bisa diakses dari luar lokasi | Praktikum kelas, bengkel SMK, sistem lokal 24 jam, PLC lokal |
| **2. Broker cloud (outbound TLS)** | Tidak | **Ya** | **Ya** (ESP32 nyaman TLS; ESP8266 RAM mepet untuk TLS penuh) | Gratis s.d. berbayar (lihat [`02-broker.md`](02-broker.md)) | Mudah | Bergantung internet & batas kuota penyedia; kredensial bocor jika tanpa ACL (*Access Control List* / batas izin topik) | Pantau & kendali ringan dari luar tanpa server lokal |
| **3. Tailscale** | Tidak | **Ya** (NAT traversal + relay terenkripsi DERP port 443) | **Tidak resmi** (pasang di PC/Raspberry Pi; ESP tetap di LAN) | **Gratis** paket Personal non-komersial (maks. 6 pengguna, perangkat pengguna tak terbatas, 50 *tagged resources*) | Mudah | Perlu pasang aplikasi Tailscale di HP/laptop pengakses; batas lisensi non-komersial | Guru mengakses Node-RED/SSH bengkel dari rumah atau HP |
| **4. WireGuard sendiri** | **Ya** (minimal di 1 sisi/VPS) | **Tidak** jika kedua sisi CGNAT (butuh VPS ber-IP publik) | **Eksperimental di ESP32** (1 peer, wajib NTP, makan RAM); **hindari di ESP8266** | Software Rp0; jika butuh VPS mulai **$4/bln** (DigitalOcean) atau **Rp50.000/bln** (Biznet GIO NEO Lite) | Menengah–sulit | Salah atur kunci/firewall membuka akses LAN; UDP 51820 bisa diblokir jaringan ketat | Kendali penuh tanpa bergantung server koordinasi pihak ketiga |
| **5. ZeroTier** | Tidak | **Ya** | **Tidak** (pasang di PC/Raspberry Pi/router) | **Gratis** paket Personal non-komersial (maks. **10 perangkat**, 1 jaringan); komersial Essential mulai **$18/bln** | Mudah–menengah | Batas paket gratis kini ketat (10 perangkat); perlu aplikasi di klien | Jaringan virtual kecil (Layer 2) antar beberapa PC/Raspberry Pi |
| **6. Cloudflare Tunnel + Access** | Tidak | **Ya** (koneksi keluar `cloudflared`) | **Tidak** (`cloudflared` di PC/RPi; MQTT TCP mentah tidak langsung lewat tunnel publik tanpa agen klien) | **Gratis** s.d. **50 pengguna** Cloudflare Access & 1.000 tunnel; butuh **domain sendiri** untuk URL tetap (uji sementara `trycloudflare.com` gratis tapi URL berubah) | Menengah | Tanpa Cloudflare Access, dasbor Node-RED terbuka ke seluruh dunia; bergantung Cloudflare | Membuka dasbor web (Node-RED/Grafana) ke banyak orang lewat browser tanpa instal VPN |
| **7. Reverse SSH / `frp` ke VPS** | **Ya** (di VPS) | **Ya** (agen lokal konek keluar ke VPS) | **Tidak** (pasang `frpc`/SSH di PC/Raspberry Pi) | Software Rp0 (Apache-2.0 / OpenSSH) + VPS mulai **$4/bln** atau **Rp50.000/bln** | Menengah–sulit | Wajib mengamankan VPS sendiri (update OS, firewall, TLS, fail2ban) | Tim yang butuh URL/TCP kustom (termasuk MQTT TCP) dan paham Linux |
| **8. Port forwarding di router** | **Ya** (IP publik, bukan CGNAT) | **Tidak** | Tidak relevan (membuka server/ESP di LAN langsung ke internet) | Rp0 jika sudah punya IP publik; jika sewa paket bisnis/add-on ISP: *tarif belum terverifikasi* | Mudah secara teknis, **sulit diamankan** | **Sangat tinggi:** langsung dipindai bot internet (Mirai, brute force, celah Node-RED) | **Hampir tidak disarankan untuk IoT SMK**; hindari untuk broker/Node-RED/PLC |
| **9. MQTT Bridge (Mosquitto lokal → cloud)** | Tidak | **Ya** (1 koneksi keluar TLS dari Mosquitto) | **Ya secara tidak langsung** (ESP konek LAN ke Mosquitto lokal; Mosquitto urus TLS ke cloud) | Mosquitto Rp0 + paket broker cloud (lihat [`02-broker.md`](02-broker.md)) | Menengah | Salah pola topik bisa menyebabkan *loop* pesan; tetap butuh ACL ketat | Bengkel punya banyak ESP8266 + tetap ingin jalan lokal saat internet putus |

> **Catatan teknis penting soal ESP8266/ESP32:**
> - **Tailscale & Cloudflare Tunnel** dipasang di PC/Raspberry Pi bengkel, bukan di ESP. Untuk contoh lengkap ESP8266 + Mosquitto + Node-RED + Tailscale, lihat [`../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`](../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md).
> - **MQTT Bridge Mosquitto** sangat membantu kelas SMK: 30 ESP8266 cukup mengirim MQTT biasa di LAN lokal, lalu Mosquitto lokal mengirimnya keluar lewat **1 koneksi TLS** ke broker cloud—hemat kuota koneksi cloud dan ESP8266 tidak kehabisan RAM akibat TLS.

---

## 3. Kondisi Nyata Jaringan di Indonesia

### 3.1 CGNAT di ISP Indonesia
**CGNAT** (*Carrier-Grade Network Address Translation*) berarti satu alamat IP publik dibagi ke banyak pelanggan sekaligus. Kemungkinan besar kamu kena CGNAT kalau memakai:
- Paket internet rumahan. Kebijakan IndiHome, Biznet Home, dan MyRepublic **belum terverifikasi** di halaman resmi, dan bisa berbeda per wilayah. Jadi cek sendiri, jangan menebak.
- Internet seluler 4G/5G. Umumnya CGNAT; per operator belum terverifikasi.
- **Starlink paket Residential dan Roam** (menggunakan rentang CGNAT `100.64.0.0/10`; opsi IP publik IPv4 dinamik hanya tersedia di paket Priority/bisnis, dicek 2026-12).

**Cara cepat mengecek apakah bengkel Anda di belakang CGNAT:**
1. Buka halaman status router/modem (bagian *WAN IP*).
2. Buka situs pengecek IP di browser.
3. Jika *WAN IP* di router berupa `100.64.x.x`–`100.127.x.x`, `10.x.x.x`, atau `192.168.x.x` dan **berbeda** dari IP yang tampil di browser, jaringan Anda di belakang CGNAT/NAT berlapis.

**Dampaknya:** *Port forwarding* tidak akan tembus. Tidak perlu memaksa naik ke paket bisnis demi IP publik statis (*tarif add-on/paket IP publik per ISP berbeda per wilayah dan belum terverifikasi*). Pilih pola **koneksi keluar** (broker cloud TLS, MQTT Bridge, Tailscale, atau Cloudflare Tunnel).

### 3.2 Jebakan Jaringan Sekolah (SMK)
Jaringan WiFi sekolah dibuat untuk keamanan siswa dan admin, sehingga sering membuat proyek IoT gagal tersambung:

| Masalah di WiFi Sekolah | Gejala di Bengkel | Solusi Praktis |
|---|---|---|
| ***Client isolation*** (isolasi antar-klien) | ESP dan PC sama-sama dapat WiFi, tetapi tidak bisa saling `ping` dan ESP gagal konek ke Mosquitto lokal | Pasang **1 router/AP khusus bengkel** sendiri sehingga semua perangkat praktikum berada di LAN yang Anda kendalikan |
| ***Captive portal*** (halaman login browser) | HP bisa internetan setelah klik login, tetapi ESP8266/ESP32 selalu gagal akses cloud | Minta tim IT sekolah memasukkan *MAC address* ESP ke **whitelist**, atau pakai jaringan bengkel tanpa *captive portal* |
| **VLAN & pemblokiran port keluar** | Browser jalan lancar (port 80/443), tetapi MQTT (1883/8883) dan WireGuard (UDP 51820) mati | Minta IT membuka port **8883 keluar**, atau pakai **MQTT over WebSockets (port 443)**, atau pakai **Tailscale** (bisa lewat relay DERP port 443) / **Cloudflare Tunnel** |
| **DHCP berubah-ubah** | IP PC server Mosquitto berubah tiap pagi sehingga semua kode ESP gagal konek | Setel **DHCP reservation** (IP statis berbasis MAC) di router bengkel untuk PC/Raspberry Pi server |

### 3.3 WiFi 2,4 GHz di Bengkel
- **ESP8266 dan mayoritas ESP32 hanya mendukung WiFi 2,4 GHz** (bukan 5 GHz). Detail teknis WiFi ada di [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md) dan [`../ensiklopedia-esp8266/06-wifi-protokol-ota.md`](../ensiklopedia-esp8266/06-wifi-protokol-ota.md).
- **Matikan *band steering*** (gabungan nama SSID 2,4 GHz + 5 GHz) pada AP praktikum; buat SSID khusus 2,4 GHz (misalnya `BENGKEL-IOT-24`).
- **Pilih kanal 1, 6, atau 11** (hindari kanal 12/13 yang kadang gagal dipindai sebagian firmware ESP).
- **Satu kelas 36 siswa:** router rumahan murah sering mulai tersendat kalau klien WiFi-nya puluhan (perkiraan praktis, bukan angka resmi). Untuk 36 siswa, bagi ke **2 AP berbeda** pada kanal tak bertumpuk (mis. kanal 1 dan 11) atau pakai satu AP kelas bisnis/MikroTik, dan atur rentang DHCP cukup luas (mis. `/24`).

### 3.4 Cadangan Seluler (4G/LTE)
Saat bengkel atau lokasi proyek tidak punya internet kabel—atau butuh jalur cadangan jika WiFi sekolah putus:
- **Gunakan 1 router/MiFi 4G untuk banyak ESP:** jauh lebih murah dan gampang dirawat dibanding membeli modul seluler + paket SIM untuk tiap ESP.
- **Ingat CGNAT seluler:** anggap koneksi kartu SIM berada di belakang CGNAT, kecuali terbukti lain. Gunakan pola **outbound** (MQTTS ke cloud, Tailscale, atau Cloudflare Tunnel).
- **Jika benar-benar butuh modul seluler langsung** (hanya 1 titik terpencil): hindari modul 2G lama (seperti SIM800L) karena cakupan 2G makin terbatas dan 3G sudah dimatikan di Indonesia; pilih modul 4G LTE Cat-1/Cat-M1/NB-IoT yang sesuai pita operator setempat (lihat [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md#4-iot-seluler)).

### 3.5 LoRa dan LoRaWAN untuk Lahan Jauh
Untuk kebun sekolah, tambak, kandang, atau pintu air berjarak ratusan meter hingga beberapa kilometer tanpa WiFi (teori & regulasi lihat [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md#31-lora-dan-lorawan) dan [`06-keamanan-standar-regulasi.md`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md#63-frekuensi-radio-dan-lora-as923-2)):
- **Wajib pita Indonesia 920–923 MHz (AS923-2).** Jangan membeli modul 868 MHz atau menyetel di 915 MHz (bertabrakan dengan pita seluler 900 MHz).
- **Pilih LoRa *point-to-point* (P2P)** jika hanya ada 1–10 titik sensor di kebun/tambak sekolah: tiap titik memakai ESP32 + modul SX1276/SX1262 mengirim langsung ke 1 ESP32 penerima di bangunan yang ada WiFi/MiFi 4G, lalu diteruskan ke Mosquitto/Node-RED. Biaya jauh lebih murah daripada membeli gateway LoRaWAN multi-kanal.
- **Pilih LoRaWAN** jika titik sensor banyak dan butuh manajemen kunci baku: bisa memasang *network server* lokal (mis. ChirpStack) atau memakai **The Things Stack Sandbox** gratis—dengan syarat patuh *Fair Use Policy* rata-rata maks. **30 detik *airtime* uplink/hari** dan **10 pesan downlink/hari** per perangkat (dicek 2026-12), jadi tidak cocok untuk kendali bolak-balik setiap detik.

### 3.6 ESP-NOW (Antar-ESP Tanpa Router)
**ESP-NOW** adalah protokol radio langsung antar-ESP di pita 2,4 GHz tanpa router WiFi dan tanpa alamat IP (cocok untuk proyek kuis cepat-tepat #15 atau jaringan sensor rumah #40 di [`../ensiklopedia-esp8266/13-ide-proyek.md`](../ensiklopedia-esp8266/13-ide-proyek.md), lengkap dengan kode contoh `K09_espnow_kirim` dan `K10_espnow_terima`):
- **Batas teknis (dicek 2026-12):** muatan maks. **250 byte** pada v1.0 (ESP8266 & ESP32 standar; ESP32 tertentu mendukung v2.0 hingga 1.470 byte, tetapi tidak bisa dibaca ESP8266). Maks. **20 *peer* terdaftar** per perangkat (bisa lebih banyak lewat alamat *broadcast*).
- **Keunggulan utama:** bangun dari *deep sleep*, kirim data dalam hitungan milidetik, lalu tidur lagi—jauh lebih hemat baterai daripada menunggu sambungan WiFi + DHCP.
- **Jebakan jembatan ESP-NOW → WiFi:** jika satu ESP32 menerima ESP-NOW sekaligus terhubung ke router WiFi, **kanal ESP-NOW harus sama persis dengan kanal WiFi router**. Jika router sering berganti kanal otomatis, cara paling antirepot adalah memakai **2 papan ESP** terhubung kabel serial (UART): ESP pertama khusus terima ESP-NOW, ESP kedua khusus kirim WiFi/MQTT.

---

## 4. Pohon Keputusan: Pilih Jalur yang Mana?

```mermaid
flowchart TD
    Q1["1. Apakah ada PLC atau mesin industri?"]
    Q1 -->|Ya| PLC["Isolasi di LAN/VLAN bengkel + jembatan I/O optocoupler ESP32 - JANGAN buka PLC ke internet - STOP lokal selalu menang"]
    PLC --> QPLC["Perlu pantau dari luar?"]
    QPLC -->|Tidak| R_LAN["LAN saja: Mosquitto + Node-RED lokal"]
    QPLC -->|Ya, baca-saja| R_PLC_OUT["MQTT Bridge 1 arah out ke cloud, ATAU dasbor baca-saja via Tailscale / Cloudflare Access"]

    Q1 -->|Tidak| Q2["2. Apakah titik sensor terjangkau WiFi?"]
    Q2 -->|Tidak, di bawah 200 m antar-ESP| R_ESPNOW["ESP-NOW ke 1 node jembatan WiFi/4G"]
    Q2 -->|Tidak, lahan luas ratusan m - km| R_LORA["LoRa 920-923 MHz AS923-2 P2P atau LoRaWAN ke gateway WiFi/MiFi 4G"]
    Q2 -->|Ya| Q3["3. Cukup diakses di satu lokasi?"]

    Q3 -->|Ya| R_LAN2["LAN saja: Rp0, tanpa VPN"]
    Q3 -->|Tidak, perlu dari luar| Q4["4. Pilih broker cloud atau buka server lokal Node-RED/RPi?"]

    Q4 -->|Broker cloud| Q5["Banyak ESP8266 atau harus tetap jalan saat internet putus?"]
    Q5 -->|Tidak, ESP32 langsung| R_CLOUD["Broker Cloud outbound TLS - tanpa VPN"]
    Q5 -->|Ya| R_BRIDGE["Mosquitto Lokal + MQTT Bridge TLS ke Cloud - tanpa VPN"]

    Q4 -->|Buka server lokal| Q6["Siapa yang mengakses dari luar?"]
    Q6 -->|1-6 guru/teknisi, boleh instal app| R_TS["Tailscale di PC/RPi - tembus CGNAT, gratis Personal"]
    Q6 -->|Banyak orang via browser, punya domain| R_CF["Cloudflare Tunnel + Cloudflare Access di PC/RPi"]
    Q6 -->|Butuh kendali penuh atau TCP kustom| R_VPS["VPS publik + WireGuard / frp / Reverse SSH"]
```

---

## 5. Lima Resep Topologi Siap Pakai

### Resep 1 · Praktikum Kelas 1 Bengkel (Rp0, Tanpa Internet, Tanpa VPN)
- **Kapan dipakai:** praktikum harian 15–36 siswa di lab SMK, internet sekolah sering bermasalah atau ber-*captive portal*.
- **Susunan:** `ESP8266/ESP32 siswa` → *(WiFi 2,4 GHz AP khusus bengkel, 2 AP jika >25 siswa)* → `PC Guru (Mosquitto lokal + Node-RED)`.
- **Aturan penting:** beri IP statis (*DHCP reservation*) pada PC guru, aktifkan username/password + ACL per kelompok di Mosquitto, matikan *client isolation* di AP bengkel.

### Resep 2 · Pantau & Kendali dari Luar Tanpa VPN (Outbound TLS / MQTT Bridge)
- **Kapan dipakai:** proyek tugas akhir, kandang, hidroponik, atau kulkas yang ingin dipantau dari HP di luar kota tanpa menyewa VPS dan tanpa menginstal aplikasi VPN.
- **Susunan (ESP32 langsung):** `ESP32` → *(WiFi/MiFi 4G, MQTTS port 8883 keluar)* → `Broker Cloud (TLS)` ← `HP / Dasbor`.
- **Varian banyak ESP8266 (lebih tangguh):** `NodeMCU ESP8266` → *(LAN lokal)* → `Mosquitto di Raspberry Pi/PC` → *(MQTT Bridge 1 koneksi TLS keluar)* → `Broker Cloud`.
- **Aturan penting:** wajib TLS + autentikasi per perangkat (lihat [`02-broker.md`](02-broker.md) untuk pilihan broker gratis/berbayar dan [`../riset-iot-lengkap/06-keamanan-standar-regulasi.md`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md)).

### Resep 3 · Dasbor Bengkel Lokal Bisa Dibuka dari Rumah (Tailscale atau Cloudflare Tunnel)
- **Kapan dipakai:** semua data dan logika Node-RED/InfluxDB ingin tetap tinggal di PC/Raspberry Pi bengkel (tidak ingin bergantung kuota pesan broker cloud), tetapi guru ingin mengecek dari rumah.
- **Susunan:** `ESP8266/ESP32` → *(LAN lokal)* → `PC/Raspberry Pi (Mosquitto + Node-RED + agen Tailscale atau cloudflared)` → *(koneksi keluar menembus CGNAT)* → `HP/Laptop Guru`.
- **Pilih yang mana:**
  - Pakai **Tailscale** (lihat panduan langkah di [`../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`](../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md)) bila pengakses sedikit (maks. 6 pengguna Personal) dan boleh memasang aplikasi Tailscale. Tidak butuh domain.
  - Pakai **Cloudflare Tunnel + Cloudflare Access** bila banyak guru/pimpinan ingin membuka dasbor langsung di browser tanpa aplikasi tambahan, dan sekolah punya domain. **Wajib aktifkan Cloudflare Access** (login OTP email/Google) dan `adminAuth` Node-RED agar dasbor tidak terbuka bebas ke publik.

### Resep 4 · Lahan Jauh Tanpa WiFi (Kebun / Tambak / Kandang)
- **Kapan dipakai:** lokasi sensor jauh dari router, tidak ada listrik PLN (memakai baterai + panel surya).
- **Susunan jarak < 200 m:** `Node sensor baterai (ESP8266/ESP32, deep sleep)` → *(ESP-NOW)* → `Node jembatan (2 papan ESP via UART)` → *(WiFi/MiFi 4G)* → `Mosquitto / Broker Cloud TLS`.
- **Susunan jarak ratusan m–km:** `Node sensor baterai (ESP32 + LoRa SX1262/SX1276, 920–923 MHz AS923-2)` → *(LoRa P2P atau LoRaWAN)* → `Gateway di pos berlistrik + MiFi 4G` → `Mosquitto / Node-RED / Broker Cloud`.
- **Aturan penting:** simpan data sementara di memori lokal saat sinyal seluler putus, kirim ringkas (JSON kecil atau biner), dan jaga fungsi keselamatan (mis. batas waktu pompa) tetap di sisi perangkat lapangan.

### Resep 5 · Integrasi PLC Omron CP1E-E20SDR-A di Bengkel Mekatronika (Anti-Buka-ke-Internet)
- **Konteks perangkat:** Omron CP1E-E20SDR-A hanya punya port USB pemrograman (tanpa Ethernet/RS-232C), sehingga dihubungkan ke IoT lewat **jembatan I/O optocoupler PC817 + ESP32** (detail rangkaian, ladder, dan keselamatan ada di [`../iot-cp1e-e20-esp32/README.md`](../iot-cp1e-e20-esp32/README.md)).
- **Susunan aman:**
  `PLC CP1E-E20SDR-A (24 VDC, COM3 khusus jembatan)` ⇄ `Optocoupler PC817 (isolasi GND)` ⇄ `ESP32` ⇄ *(VLAN/AP lokal bengkel, tanpa internet langsung)* ⇄ `PC/Raspberry Pi (Mosquitto + Node-RED lokal)`.
- **Jika wajib dipantau dari luar bengkel:**
  - Opsi paling aman: **MQTT Bridge satu arah keluar (`topic plc/status/# out`)** dari Mosquitto lokal ke broker cloud, sehingga tidak ada jalur perintah masuk dari internet.
  - Alternatif: buka **halaman dasbor baca-saja** di Node-RED lewat **Tailscale** atau **Cloudflare Tunnel + Access** (tanpa tombol kendali mesin).
- **Aturan keselamatan mutlak:**
  1. **Jangan pernah membuka PLC, port broker, atau kontrol aktuator mesin ke internet publik.**
  2. **Tombol STOP lokal (NC) yang terhubung keras ke input PLC (mis. `0.07`) harus selalu menang atas perintah IoT.**
  3. **GND ESP32 tidak boleh terhubung ke 0 V panel PLC** (pertahankan isolasi optocoupler).
  4. **IoT hanya untuk pemantauan dan perintah non-kritis**; interlock keselamatan tetap berjalan di program ladder PLC atau rangkaian keras.

> Ingin memilih racikan jaringan, broker, dan pola proyek secara interaktif? Gunakan alat bantu [`pemilih.html`](pemilih.html), lalu lihat ide proyek di [`04-ide-kreatif.md`](04-ide-kreatif.md) dan contoh kasus nyata di [`05-kombinasi-kasus.md`](05-kombinasi-kasus.md).

---

## Sumber

### Rujukan resmi eksternal (semua dicek 2026-12)
- **Tailscale Pricing (Personal plan: 6 users, unlimited user devices, 50 tagged resources):** https://tailscale.com/pricing — *dicek 2026-12*
- **Tailscale Knowledge Base (NAT Traversal, DERP, Subnet Routers):** https://tailscale.com/kb/ — *dicek 2026-12*
- **ZeroTier Pricing (Personal plan: 10 devices, 1 network; Essential: $18/bln):** https://www.zerotier.com/pricing/ — *dicek 2026-12*
- **Cloudflare Zero Trust Plans (Free hingga 50 users, Pay-as-you-go $7/user/bln):** https://www.cloudflare.com/plans/zero-trust-services/ — *dicek 2026-12*
- **Cloudflare Tunnel Documentation (`cloudflared`, Quick Tunnels, syarat domain, TCP ingress):** https://developers.cloudflare.com/cloudflare-one/connections/connect-networks/ — *dicek 2026-12*
- **WireGuard Official Website (protokol UDP, lisensi GPLv2):** https://www.wireguard.com/ — *dicek 2026-12*
- **frp — Fast Reverse Proxy (Apache-2.0):** https://github.com/fatedier/frp — *dicek 2026-12*
- **Eclipse Mosquitto `mosquitto.conf` Manual (konfigurasi Bridge & TLS):** https://mosquitto.org/man/mosquitto-conf-5.html — *dicek 2026-12*
- **DigitalOcean Droplets Pricing (mulai $4/bln):** https://www.digitalocean.com/pricing/droplets — *dicek 2026-12*
- **Biznet GIO NEO Lite (mulai Rp50.000/bln, XS 1.1):** https://biznetgio.com/pricelist — *dicek 2026-12*
- **Starlink Support (CGNAT Residential & IP Policy Priority):** https://www.starlink.com — *dicek 2026-12*
- **Espressif ESP-IDF ESP-NOW Documentation (payload 250 B v1.0 / 1.470 B v2.0, maks. 20 peer):** https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html — *dicek 2026-12*
- **The Things Network — LoRaWAN Limitations & Fair Use Policy (30 dtk uplink/hari, 10 downlink/hari):** https://www.thethingsnetwork.org/docs/lorawan/limitations/ — *dicek 2026-12*

### Belum terverifikasi
- **Tarif resmi add-on IP publik / paket bisnis tiap ISP lokal Indonesia** (IndiHome/Indibiz, Biznet, MyRepublic) berbeda menurut wilayah dan paket promo — *belum terverifikasi*, cek langsung ke layanan pelanggan ISP setempat sebelum berlangganan.

### Tautan dokumen internal terkait
- Teori konektivitas & frekuensi Indonesia: [`../riset-iot-lengkap/03-konektivitas.md`](../riset-iot-lengkap/03-konektivitas.md)
- Teori protokol & MQTT: [`../riset-iot-lengkap/04-protokol.md`](../riset-iot-lengkap/04-protokol.md)
- Teori platform & edge: [`../riset-iot-lengkap/05-platform-data-analitik.md`](../riset-iot-lengkap/05-platform-data-analitik.md)
- Teori keamanan, TLS, VLAN, & regulasi Indonesia: [`../riset-iot-lengkap/06-keamanan-standar-regulasi.md`](../riset-iot-lengkap/06-keamanan-standar-regulasi.md)
- 40 ide proyek & contoh ESP-NOW: [`../ensiklopedia-esp8266/13-ide-proyek.md`](../ensiklopedia-esp8266/13-ide-proyek.md)
- Praktikum ESP8266 + Mosquitto + Node-RED + Tailscale: [`../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`](../Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md)
- Jembatan I/O PLC Omron CP1E-E20SDR-A + ESP32: [`../iot-cp1e-e20-esp32/README.md`](../iot-cp1e-e20-esp32/README.md)
- Perbandingan broker gratis & berbayar: [`02-broker.md`](02-broker.md)
- Pemilih racikan IoT interaktif: [`pemilih.html`](pemilih.html)
