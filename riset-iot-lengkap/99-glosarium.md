# 99 · Glosarium IoT

Istilah disusun alfabetis. Angka pada kolom "Bab" menunjuk bab tempat istilah dibahas lebih dalam.

| Istilah | Arti singkat | Bab |
|---|---|---|
| 5G RedCap | *Reduced Capability*: varian 5G (3GPP Rel-17) untuk perangkat menengah seperti wearable dan kamera industri; lebih murah dan hemat daya daripada 5G penuh. | 03 |
| Aktuator | Komponen yang mengubah sinyal listrik menjadi aksi fisik: relay, motor, solenoid, katup. | 02 |
| AMQP | *Advanced Message Queuing Protocol*: protokol antrean pesan andal, umum di sisi server/enterprise. | 04 |
| AS923 / AS923-2 | Rencana kanal LoRaWAN kawasan Asia. Indonesia memakai profil **AS923-2** (920–923 MHz, kanal bawaan 921,4 & 921,6 MHz). | 03, 06 |
| BLE | *Bluetooth Low Energy*: Bluetooth hemat daya untuk jarak pendek (tipikal 10–50 m). | 03 |
| BOM | *Bill of Materials*: daftar komponen beserta harga untuk satu unit perangkat. | 09 |
| Broker | Server perantara pada pola *publish/subscribe* (mis. Mosquitto, EMQX) yang meneruskan pesan dari *publisher* ke *subscriber*. | 04, 05 |
| CAPEX / OPEX | Belanja awal (perangkat, pemasangan) vs biaya berulang (kuota, cloud, baterai, perawatan). | 09 |
| CBOR | *Concise Binary Object Representation*: format data biner mirip JSON tapi lebih ringkas. | 04 |
| CoAP | *Constrained Application Protocol*: protokol mirip HTTP di atas UDP untuk perangkat sangat terbatas. | 04 |
| Dashboard | Tampilan visual data sensor dan kontrol perangkat (Node-RED Dashboard, Grafana, ThingsBoard). | 05 |
| Decommissioning | Penarikan perangkat dari layanan: cabut akses, hapus data/kredensial, buang sesuai aturan limbah elektronik. | 09 |
| Deep sleep | Mode tidur MCU dengan konsumsi arus sangat kecil (chip ESP32: orde µA) untuk perangkat bertenaga baterai. | 02, 08 |
| Device management | Pengelolaan perangkat di lapangan: registrasi, konfigurasi, pemantauan, OTA. | 05, 09 |
| Digital twin | Model digital yang mencerminkan keadaan objek fisik secara (hampir) waktu nyata. | 01, 07 |
| Edge computing | Pemrosesan data di dekat sumbernya (di perangkat/gateway) agar latensi dan beban jaringan berkurang. | 01, 05 |
| ESP32 / ESP8266 | Keluarga SoC nirkabel buatan Espressif. Sebagian besar ber-Wi-Fi; banyak varian ESP32 menambah BLE (ESP32-S2 tidak). Varian RISC-V: C3/C6 (Wi-Fi + BLE), H2 (BLE + 802.15.4, tanpa Wi-Fi). | 02, 08 |
| ETSI EN 303 645 | Standar Eropa baseline keamanan perangkat IoT konsumen (mis. larangan password default universal). | 06 |
| Fog computing | Lapisan pemrosesan di antara edge dan cloud (mis. server lokal pabrik). | 01 |
| FreeRTOS | Sistem operasi waktu nyata ringan; dasar ESP-IDF dan Arduino-ESP32. | 08 |
| Gateway | Perangkat penghubung jaringan lokal (Zigbee, LoRa, RS-485) dengan internet/cloud. | 01, 03 |
| Grafana | Aplikasi visualisasi dan dashboard untuk data deret waktu. | 05 |
| IEC 62443 | Seri standar keamanan sistem otomasi dan kendali industri (IACS). | 06 |
| IIoT | *Industrial IoT*: IoT di lingkungan industri (pabrik, energi, utilitas), terhubung dengan PLC/SCADA. | 01, 07 |
| InfluxDB | Basis data *time-series* yang populer untuk data sensor. | 05 |
| LoRa / LoRaWAN | LoRa = modulasi radio jarak jauh berdaya rendah; LoRaWAN = protokol jaringan di atasnya (perangkat → gateway → network server). | 03 |
| LTE-M | Teknologi seluler LPWAN (3GPP) dengan mobilitas dan suara terbatas, lebih cepat dari NB-IoT. | 03 |
| LWT | *Last Will and Testament*: pesan MQTT yang dikirim broker bila klien putus tidak wajar. | 04 |
| LwM2M | *Lightweight M2M*: protokol manajemen perangkat dari OMA, biasanya di atas CoAP. | 04 |
| M2M | *Machine-to-Machine*: komunikasi antarmesin; cikal bakal IoT. | 01 |
| Matter | Standar aplikasi rumah pintar (CSA) yang menyatukan ekosistem Apple, Google, Amazon, dsb.; berjalan di atas IP (Wi-Fi, Thread, Ethernet). | 04, 07 |
| MCU | *Microcontroller Unit*: chip berisi CPU, memori, dan periferal dalam satu kemasan. | 02 |
| Modbus | Protokol industri klasik (RTU di RS-485, TCP di Ethernet) untuk membaca/menulis register. | 04 |
| MQTT | Protokol *publish/subscribe* ringan di atas TCP; QoS 0/1/2, *retain*, LWT; versi terbaru 5.0. | 04 |
| mTLS | *Mutual TLS*: server dan klien sama-sama membuktikan identitas dengan sertifikat. | 06 |
| NB-IoT | *Narrowband IoT*: LPWAN seluler untuk data kecil, jangkauan dalam gedung bagus, sangat hemat daya. | 03 |
| Node-RED | Alat pemrograman berbasis *flow* (drag-and-drop) untuk menghubungkan perangkat, API, dan dashboard. | 05 |
| NVS | *Non-Volatile Storage*: penyimpanan kunci-nilai di flash ESP32 untuk konfigurasi. | 08 |
| OPC UA | Standar komunikasi industri yang aman dan berorientasi model informasi. | 04 |
| OTA | *Over-the-Air update*: pembaruan firmware lewat jaringan. | 05, 06, 08 |
| OWASP IoT Top 10 | Daftar sepuluh risiko keamanan IoT paling umum dari OWASP. | 06 |
| PLC | *Programmable Logic Controller*: pengendali industri (mis. Omron CP1E). | 07 |
| Provisioning | Proses memberi perangkat kredensial Wi-Fi, identitas, dan sertifikat agar bisa bergabung ke sistem. | 08, 09 |
| QoS | *Quality of Service* MQTT: 0 = paling banyak sekali, 1 = minimal sekali, 2 = tepat sekali. | 04 |
| Retained message | Pesan MQTT terakhir yang disimpan broker untuk subscriber baru. | 04 |
| ROI | *Return on Investment*: manfaat bersih dibagi biaya; sebutkan penyebutnya (CAPEX atau TCO). | 09 |
| SCADA | *Supervisory Control and Data Acquisition*: sistem pemantauan dan kendali industri skala besar. | 07 |
| Secure boot | Mekanisme agar perangkat hanya menjalankan firmware yang tanda tangannya sah. | 06 |
| Sensor | Komponen yang mengubah besaran fisik (suhu, cahaya, gerak) menjadi sinyal listrik. | 02 |
| Sensor drift | Pergeseran pembacaan sensor seiring waktu; diatasi dengan kalibrasi berkala. | 09 |
| Sparkplug B | Spesifikasi di atas MQTT untuk IIoT: struktur topik, payload Protobuf, status perangkat. | 04 |
| Store-and-forward | Menyimpan data di perangkat/gateway saat koneksi putus, lalu mengirimnya setelah tersambung. | 05, 09 |
| TCO | *Total Cost of Ownership*: total biaya memiliki dan mengoperasikan sistem selama masa pakainya. | 09 |
| Thread | Protokol jaringan mesh IPv6 berdaya rendah (802.15.4); fondasi banyak perangkat Matter. | 03 |
| TinyML | Menjalankan model *machine learning* kecil langsung di mikrokontroler. | 05 |
| TLS | *Transport Layer Security*: enkripsi koneksi (mis. MQTT port 8883, HTTPS). | 06 |
| UU PDP | Undang-Undang No. 27 Tahun 2022 tentang Pelindungan Data Pribadi (Indonesia). | 06 |
| Watchdog timer | Penghitung perangkat keras yang me-reset MCU bila program macet. | 08 |
| Wi-Fi HaLow | Wi-Fi 802.11ah di pita sub-GHz: jangkauan jauh, daya rendah. | 03 |
| Zigbee | Protokol mesh 802.15.4 berdaya rendah untuk rumah pintar dan otomasi gedung. | 03 |
