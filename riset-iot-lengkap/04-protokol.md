# 04 · Protokol IoT dan Format Data

## Ringkasan

Protokol IoT mengatur cara perangkat, gerbang, server, dan aplikasi bertukar pesan, sedangkan format data menentukan cara informasi dikemas. Pola *publish-subscribe* pada MQTT berbeda dari pola *request-response* pada CoAP dan HTTP/REST, sehingga pemilihannya harus mengikuti kebutuhan sistem. Perangkat terbatas, rumah pintar, dan industri juga memiliki kebutuhan khusus yang dijawab oleh LwM2M, Matter, OPC UA, dan Modbus. Pemahaman tentang kualitas pengiriman, keamanan, serta format JSON, CBOR, dan Protobuf membantu membangun sistem yang andal dan mudah diintegrasikan.

## 1. Peran dan lapisan protokol

Wi-Fi, Ethernet, BLE, Thread, atau LoRa menyediakan jalur komunikasi, tetapi jalur tersebut belum menentukan makna pesan dan cara aplikasi bekerja sama. Protokol aplikasi mengisi bagian itu: siapa boleh mengirim kepada siapa, apakah pesan perlu diakui, bagaimana perangkat ditemukan, dan bagaimana data dibaca. Satu sistem dapat memakai beberapa protokol sekaligus melalui *gateway* (gerbang), misalnya sensor Modbus RTU yang datanya diteruskan ke MQTT.

```text
Sensor/aktuator       Gerbang/broker/server             Aplikasi
Modbus RTU  ------->  pembaca register
CoAP        ------->  server CoAP                     -> REST/API
MQTT        ------->  broker MQTT  ------------------> Node-RED
                      |                              -> basis data
                      -> konversi format dan semantik
```

Saat memilih protokol, perhatikan pola komunikasi, kemampuan memori dan prosesor, keterbatasan jaringan, kebutuhan pengiriman ulang, model data, keamanan, serta dukungan pustaka. Jangan hanya membandingkan ukuran pesan. Protokol yang sangat ringkas belum tentu paling hemat jika aplikasinya harus sering melakukan *polling* (pemanggilan berkala).

## 2. MQTT

*Message Queuing Telemetry Transport* (MQTT) adalah protokol ringan berbasis topik dengan model publish-subscribe. Klien penerbit mengirim pesan ke *broker*, lalu broker meneruskannya kepada klien yang berlangganan topik tersebut. Penerbit dan pelanggan tidak perlu saling mengetahui alamat atau aktif pada waktu yang sama. MQTT umumnya berjalan di atas TCP dan dapat dilindungi TLS.

Topik sebaiknya terstruktur, misalnya `smk/lab1/esp32-01/suhu` untuk telemetri dan `smk/lab1/esp32-01/perintah` untuk kendali. Tanda `+` mewakili satu tingkat topik, sedangkan `#` mewakili sisa tingkat; keduanya dipakai saat berlangganan, bukan saat menerbitkan. Hak akses perlu dibatasi agar satu perangkat tidak dapat menerbitkan atau membaca topik perangkat lain tanpa izin.

### 2.1 QoS, retain, dan sesi

*Quality of Service* (QoS) menentukan jaminan pengiriman pada satu hubungan antara klien dan broker.

| QoS | Makna | Konsekuensi dan penggunaan |
|---|---|---|
| 0 | Paling banyak satu kali | Tidak ada pengakuan; pesan dapat hilang. Cocok untuk pembacaan berkala yang nilai berikutnya segera menggantikan nilai lama. |
| 1 | Sedikitnya satu kali | Ada pengakuan PUBACK; duplikasi mungkin terjadi sehingga penerima perlu menoleransi pesan berulang. |
| 2 | Tepat satu kali | Proses pengakuan empat langkah mencegah duplikasi pada alur pengiriman tersebut, dengan *overhead* dan latensi lebih besar. |

QoS end-to-end bergantung pada sisi penerbit dan pelanggan. Pesan yang diterbitkan dengan QoS 1 tidak otomatis diterima pelanggan dengan QoS 1; kualitas efektif juga dipengaruhi QoS langganan. QoS tidak menggantikan penyimpanan data, pemulihan aplikasi, atau identitas unik pesan.

Pesan dengan bendera *retain* disimpan broker sebagai satu pesan terakhir untuk suatu topik dan langsung diberikan kepada pelanggan baru. Fitur ini cocok untuk status terakhir, bukan untuk menyimpan seluruh riwayat. Pesan kosong dengan retain aktif menghapus pesan tersimpan pada topik itu.

*Last Will and Testament* (LWT) adalah pesan yang disiapkan saat klien terhubung dan diterbitkan broker ketika koneksi berakhir tanpa penutupan normal, misalnya akibat listrik padam atau jaringan terputus. Topik `status` dapat berisi `online` dengan retain saat perangkat siap, sedangkan LWT berisi `offline`. Sesi persisten dapat mempertahankan langganan dan pesan QoS tertentu selama klien luring, sesuai versi protokol, pengaturan sesi, dan kapasitas broker.

### 2.2 MQTT 5 dan Sparkplug B

MQTT 5 menambahkan *reason code* yang lebih kaya, *user property*, *message expiry interval*, *session expiry interval*, *topic alias*, *shared subscription*, *flow control*, dan *enhanced authentication*. Fitur tersebut membantu diagnosis, pembatasan umur pesan, pembagian beban konsumen, serta efisiensi. Klien dan broker harus mendukung versi serta fitur yang dipilih; banyak pustaka mikrokontroler masih memakai MQTT 3.1.1.

*Sparkplug B* adalah spesifikasi di atas MQTT untuk interoperabilitas industri. Spesifikasi ini menetapkan ruang nama topik, muatan berbasis Protobuf, definisi metrik, serta pesan kelahiran dan kematian untuk node maupun perangkat. Pesan *birth certificate* mengumumkan definisi dan keadaan awal, sedangkan *death certificate* menandai berakhirnya sesi. Dengan demikian, penerima tidak perlu menebak arti setiap topik. Sparkplug B berguna pada pertukaran data industri yang memerlukan model dan status perangkat seragam, tetapi menambah aturan yang harus dipatuhi semua pihak.

## 3. CoAP

*Constrained Application Protocol* (CoAP) dirancang untuk perangkat dan jaringan terbatas. CoAP menggunakan sumber daya beralamat URI dan metode seperti GET, POST, PUT, serta DELETE, sehingga terasa mirip REST. Transport awal dan yang paling umum adalah UDP; varian melalui TCP juga distandardisasi. Port 5683 lazim untuk CoAP dan 5684 untuk CoAP melalui DTLS.

Pesan *Confirmable* (CON) meminta pengakuan dan dapat dikirim ulang, sedangkan *Non-confirmable* (NON) tidak menjanjikan keandalan tersebut. ACK dan RST menyatakan penerimaan atau penolakan pesan. Karena UDP tidak membentuk koneksi seperti TCP, aplikasi tetap perlu mempertimbangkan duplikasi, batas waktu, pengiriman ulang, dan pemadatan data.

Opsi *Observe* memungkinkan klien mendaftar pada sumber daya dan menerima pemberitahuan ketika representasinya berubah. *Block-wise transfer* membagi muatan besar menjadi beberapa blok. CoAP dapat diamankan dengan DTLS; OSCORE memberi perlindungan pada tingkat pesan dan dapat melintasi perantara. CoAP sesuai untuk sensor berdaya rendah atau jaringan terbatas, tetapi kualitas implementasi, NAT, dan dukungan pustaka perlu diuji pada jaringan sasaran.

## 4. HTTP/REST dan WebSocket

### 4.1 HTTP/REST

HTTP memakai transaksi permintaan dan jawaban. *Representational State Transfer* (REST) adalah gaya arsitektur yang memodelkan sumber daya, representasi, dan operasi tanpa menyimpan konteks sesi klien di server. API REST umumnya menggunakan GET untuk membaca, POST untuk membuat, PUT atau PATCH untuk memperbarui, DELETE untuk menghapus, serta kode status HTTP untuk hasil operasi.

HTTP mudah diintegrasikan dengan layanan web, alat diagnosis, dan infrastruktur TLS. Kekurangannya, kepala pesan berbasis teks dan pembentukan transaksi dapat lebih berat daripada protokol terbatas, terutama untuk telemetri kecil yang sangat sering. Polling berlebihan memboroskan daya dan kuota. Gunakan interval yang masuk akal, kompresi bila didukung, atau pemanggilan balik melalui *webhook* ketika arsitekturnya memungkinkan.

### 4.2 WebSocket

WebSocket diawali melalui *handshake* HTTP, kemudian menyediakan kanal dua arah *full-duplex* yang tetap terbuka. Server dapat mendorong perubahan data tanpa menunggu permintaan baru. Protokol ini cocok untuk dasbor waktu nyata, visualisasi, dan kendali interaktif melalui peramban.

WebSocket bukan broker pesan: langganan topik, antrean luring, persistensi, dan pengakuan aplikasi harus disediakan bila diperlukan. Aplikasi juga harus menangani pemutusan koneksi, penyambungan ulang, autentikasi, serta batas ukuran dan frekuensi pesan.

## 5. AMQP

*Advanced Message Queuing Protocol* (AMQP) menyediakan perpesanan melalui broker dengan kemampuan perutean dan antrean yang kaya. Pada model AMQP 0-9-1, penerbit mengirim ke *exchange*, lalu *binding* dan *routing key* menentukan *queue* tujuan. Konsumen mengambil pesan dari antrean dan memberi *acknowledgement* setelah berhasil memprosesnya.

AMQP sesuai untuk integrasi layanan, pembagian tugas, dan alur yang memerlukan antrean tahan lama. Keandalan harus dirancang sebagai satu kesatuan: *publisher confirm*, antrean *durable*, pesan *persistent*, serta pengakuan konsumen memiliki fungsi berbeda. AMQP 0-9-1 dan AMQP 1.0 memiliki model serta implementasi yang berbeda, sehingga kompatibilitas klien dan broker harus diperiksa. Untuk sensor kecil, AMQP biasanya lebih berat daripada MQTT atau CoAP, tetapi sangat berguna di sisi backend.

## 6. LwM2M

*Lightweight Machine to Machine* (LwM2M) dari OMA SpecWorks menggabungkan komunikasi data dengan pengelolaan perangkat. Arsitekturnya meliputi LwM2M Client pada perangkat, LwM2M Server untuk operasi dan data, serta LwM2M Bootstrap Server untuk memberikan konfigurasi awal dan kredensial server. LwM2M sering berjalan di atas CoAP, dengan binding transport dan pilihan keamanan yang ditentukan oleh versi spesifikasinya.

Model datanya tersusun sebagai *object*, *instance*, dan *resource*. Alamat seperti `/3303/0/5700` menunjuk nilai sensor pada instance objek suhu yang terdaftar, bukan sekadar topik bebas. Operasi meliputi Read, Write, Execute, Discover, serta observasi perubahan resource. Pendaftaran dan pembaruan pendaftaran memberi tahu server tentang perangkat dan objek yang didukung.

Kelebihan LwM2M adalah cara baku untuk membaca parameter, mengamati sensor, mengelola konektivitas, dan menjalankan pembaruan firmware melalui objek standar. Implementasinya memerlukan server, registri objek, *bootstrap*, dan pengelolaan identitas yang benar. Ini lebih lengkap daripada sekadar protokol telemetri, tetapi juga lebih kompleks untuk proyek kecil.

## 7. Matter

Matter adalah protokol aplikasi untuk interoperabilitas rumah pintar yang dikembangkan Connectivity Standards Alliance. Arsitekturnya menempatkan model dan interaksi Matter di atas lapisan pesan, kemudian memakai IPv6 melalui Wi-Fi, Thread, atau Ethernet. Wi-Fi dan Thread menjadi pembawa paket IP, sedangkan format serta arti interaksi ditentukan Matter. Pesan operasional dapat menggunakan UDP atau TCP; pada UDP, *Message Reliability Protocol* menyediakan pengakuan, pengiriman ulang, dan deteksi duplikasi.

Perangkat Matter memiliki *node* yang memuat satu atau beberapa *endpoint*. Endpoint mewakili fungsi dan memiliki *cluster* server maupun client. Cluster mengelompokkan *attribute*, *command*, dan *event*, sedangkan *device type* menetapkan kombinasi kemampuan yang diharapkan. Model interaksi menyediakan operasi Read, Write, Invoke, dan Subscribe sehingga *controller* dapat membaca keadaan, mengubah atribut yang dapat ditulis, menjalankan perintah, serta menerima perubahan data.

*Commissioning* menambahkan perangkat ke *fabric*. Penemuan awal dapat menggunakan BLE pada perangkat yang mendukungnya atau mekanisme jaringan yang sesuai; BLE bukan transport utama komunikasi operasional Matter. Komisioner dan perangkat membentuk sesi awal PASE berdasarkan rahasia pemasangan, lalu melakukan pembuktian perangkat dan pemasangan *Node Operational Certificate* (NOC). Setelah itu, komunikasi operasional memakai identitas fabric dan sesi CASE berbasis sertifikat.

Matter mendukung kendali lokal sehingga fungsi dasar tidak selalu bergantung pada layanan awan vendor. *Bridge* dapat memetakan perangkat dari protokol lain menjadi endpoint Matter. Dukungan fitur tetap bergantung pada tipe perangkat, versi spesifikasi, dan pengendali yang digunakan.

## 8. OPC UA

*OPC Unified Architecture* (OPC UA) adalah kerangka komunikasi industri yang menggabungkan pertukaran data, model informasi, dan keamanan. Pada *address space*, objek, variabel, dan *method* direpresentasikan sebagai node yang dihubungkan oleh *reference*. Setiap node memiliki NodeId dan berada dalam namespace. Klien menggunakan layanan Browse untuk menelusuri struktur, lalu Read atau Write untuk mengakses nilai dan atribut; nilai juga dapat disertai status serta stempel waktu.

Pada pola *client-server*, klien menemukan endpoint, membentuk *secure channel*, kemudian membuat sesi dengan autentikasi yang dipilih. Untuk menerima perubahan secara efisien, klien membuat Subscription dan *MonitoredItem* dengan interval sampling serta filter tertentu. Server menyiapkan notifikasi dan mengirimkannya melalui respons Publish. Pemanggilan method menggunakan layanan Call, sedangkan layanan lain menangani alarm dan akses data historis.

OPC UA juga mendukung *PubSub* satu ke banyak. Publisher mengemas data sebagai DataSet dan mengirimkannya kepada Subscriber melalui transport serta pemetaan pesan yang dipilih. *Companion Specification* dapat menambahkan tipe dan model informasi baku untuk bidang tertentu. Sertifikat aplikasi, penandatanganan, dan enkripsi melindungi komunikasi sesuai kebijakan keamanan endpoint. Kekayaan model dan layanan ini membuat implementasi OPC UA memerlukan sumber daya serta konfigurasi yang lebih besar daripada protokol register sederhana.

## 9. Modbus RTU dan Modbus TCP

Modbus menggunakan transaksi permintaan dan respons. Klien mengirim *Protocol Data Unit* (PDU) yang berisi kode fungsi dan data, lalu server menjawab dengan data hasil atau pengecualian. Pada respons pengecualian, bit tertinggi kode fungsi diaktifkan dan bagian data berisi kode galat, misalnya alamat data yang tidak sah. Pada saluran serial, satu transaksi diselesaikan sebelum permintaan berikutnya agar respons tidak bercampur.

Modbus RTU membungkus PDU dengan alamat unit dan *Cyclic Redundancy Check* (CRC), kemudian mengirimkannya sebagai bingkai biner melalui saluran serial, sering kali RS-485. Jeda waktu antarbingkai digunakan untuk mengenali batas pesan. Modbus TCP membawa PDU yang sama dengan kepala MBAP melalui TCP, lazimnya pada port 502. Kepala MBAP memuat Transaction Identifier untuk memasangkan respons, Protocol Identifier, Length, dan Unit Identifier; bingkai Modbus TCP tidak memakai CRC RTU.

Model datanya mencakup *coil*, *discrete input*, *input register*, dan *holding register*. Register berukuran 16 bit; fungsi 0x03 membaca holding register, 0x06 menulis satu holding register, dan 0x10 menulis beberapa holding register. Permintaan baca menyebut alamat awal dan jumlah data, sedangkan respons membawa nilai yang diminta. Urutan byte, urutan register untuk nilai 32 bit, skala, satuan, serta perbedaan nomor referensi dan offset harus mengikuti dokumentasi perangkat.

Modbus klasik tidak menyediakan enkripsi atau autentikasi bawaan. Karena itu, jaringan perlu dibatasi dan dipisahkan; akses dari sistem IP sebaiknya melalui gateway yang terkendali. Batas waktu dan pengiriman ulang juga perlu disetel agar satu perangkat yang gagal tidak mengganggu seluruh saluran.

## 10. Format data: JSON, CBOR, dan Protobuf

Protokol mengangkut muatan, sedangkan format serialisasi menentukan representasi muatan tersebut.

| Format | Bentuk dan skema | Kelebihan | Batasan | Penggunaan tipikal |
|---|---|---|---|---|
| JSON | Teks UTF-8; skema opsional | Mudah dibaca, diperiksa, dan didukung banyak bahasa | Nama field berulang menambah ukuran; tipe biner perlu penyandian seperti Base64 | API REST, konfigurasi, MQTT, proyek pendidikan |
| CBOR | Biner; dapat dipetakan ke model data JSON dan memiliki tipe tambahan | Ringkas, mendukung data biner, cocok untuk perangkat terbatas | Tidak langsung terbaca manusia; decoder dan pemetaan tipe harus konsisten | CoAP, sensor, jaringan terbatas |
| Protobuf | Biner berdasarkan skema `.proto` dan nomor *tag* field | Ringkas, cepat, pemeriksaan tipe dan evolusi skema terstruktur | Muatan tidak *self-describing*; skema perlu dibagikan dan perubahan tag dikelola | Komunikasi layanan, telemetri bervolume tinggi, Sparkplug B |

Contoh telemetri JSON:

```json
{
  "schema": 1,
  "device": "esp32-01",
  "time": "2026-12-21T07:00:00Z",
  "temperature": {"value": 28.4, "unit": "Cel"},
  "sequence": 152
}
```

Gunakan identitas perangkat, waktu dengan zona yang jelas, satuan, versi skema, dan nomor urut bila diperlukan. Waktu UTC berformat ISO 8601 mengurangi salah tafsir antarzona. Pada Protobuf, nomor tag yang sudah digunakan jangan diubah artinya; field baru dapat ditambahkan sesuai aturan kompatibilitas. Pada semua format, validasi rentang dan tipe tetap diperlukan karena sintaks yang benar tidak menjamin nilai sensor masuk akal.

## 11. Perbandingan dan pemilihan

| Protokol | Pola utama | Kekuatan | Pertimbangan | Contoh penggunaan |
|---|---|---|---|---|
| MQTT | Publish-subscribe melalui broker | Ringan, topik fleksibel, QoS dan sesi | Broker menjadi komponen penting; semantik data perlu disepakati | Telemetri ESP32 dan kendali |
| CoAP | Request-response dan observasi resource | Ringkas, berbasis UDP, ramah perangkat terbatas | Penanganan NAT, duplikasi, dan pustaka perlu diuji | Sensor terbatas |
| HTTP/REST | Request-response | Ekosistem web dan alat diagnosis luas | Overhead dan polling dapat besar | API, konfigurasi, unggah data |
| WebSocket | Kanal dua arah persisten | Pembaruan waktu nyata ke peramban | Persistensi dan antrean disediakan aplikasi | Dasbor langsung |
| AMQP | Exchange dan antrean | Perutean serta integrasi backend kaya | Lebih kompleks untuk perangkat kecil | Antrean layanan dan pekerjaan |
| LwM2M | Client-server dan pengelolaan objek | Model perangkat serta manajemen baku | Bootstrap dan server menambah kompleksitas | Manajemen perangkat skala besar |
| Matter | Model cluster melalui IP | Interoperabilitas dan kendali lokal rumah pintar | Kecocokan fitur bergantung pada ekosistem | Lampu, stopkontak, sensor rumah |
| OPC UA | Client-server atau PubSub | Semantik industri dan keamanan kaya | Relatif berat untuk perangkat terbatas | Pertukaran data industri bermodel |
| Modbus RTU/TCP | Client-server/register | Sederhana dan sangat umum di industri | Keamanan klasik terbatas; pemetaan register manual | Akses coil dan register perangkat |

Untuk telemetri SMK berbasis ESP32, MQTT dengan JSON adalah titik awal yang praktis. Pilih CoAP/CBOR ketika jaringan dan perangkat sangat terbatas, HTTP/REST untuk integrasi API, serta Modbus atau OPC UA ketika berhadapan dengan peralatan industri. Kebutuhan nyata dan dukungan perangkat lebih menentukan daripada anggapan bahwa satu protokol selalu paling baik.

## Kaitan dengan praktik SMK (ESP8266/ESP32, MQTT, Node-RED)

Praktik yang baik dimulai dari satu ESP32 atau ESP8266 yang membaca sensor dan menerbitkan JSON ke broker MQTT lokal, misalnya Mosquitto. Node-RED berlangganan topik telemetri, memeriksa hasil *parse* JSON, menampilkan nilai pada dasbor, dan menyimpan data bila diperlukan. Pisahkan topik telemetri, perintah, dan status; berikan nama perangkat yang unik serta hindari memasukkan kata sandi dalam topik.

Urutan latihan yang dapat dilakukan:

1. Terbitkan suhu dengan QoS 0 dan amati data di Node-RED.
2. Ulangi dengan QoS 1, lalu putuskan jaringan untuk melihat perilaku penyambungan ulang dan kemungkinan duplikasi.
3. Aktifkan retain pada status, matikan perangkat secara tidak normal, dan periksa LWT.
4. Tambahkan perintah LED melalui topik kendali; validasi nilai yang diterima dan kirim status hasil eksekusi.
5. Batasi akun dan topik perangkat, kemudian aktifkan TLS jika pustaka dan memori mencukupi.
6. Sebagai pengayaan, baca register Modbus pada perangkat latih melalui gerbang dan ubah hasilnya menjadi pesan MQTT yang bermakna.

Jika pustaka hanya mendukung MQTT 3.1.1, gunakan fitur yang memang tersedia dan dokumentasikan batasannya. Jangan mengaktifkan QoS 2 hanya karena angkanya paling tinggi; pilih berdasarkan toleransi sistem terhadap kehilangan, duplikasi, latensi, dan beban jaringan.

## Rangkuman poin

- Protokol konektivitas menyediakan jalur, sedangkan protokol aplikasi mengatur interaksi dan makna pertukaran data.
- MQTT memakai broker dan topik; QoS 0, 1, dan 2 memiliki konsekuensi berbeda terhadap pengiriman, duplikasi, serta overhead.
- Retain menyimpan satu pesan terakhir per topik, sedangkan LWT membantu memberi tahu keadaan koneksi yang berakhir tidak normal.
- MQTT 5 menambah fitur pengelolaan sesi dan pesan; Sparkplug B menambahkan model data industri di atas MQTT.
- CoAP dan HTTP/REST memakai konsep resource, tetapi CoAP dioptimalkan untuk lingkungan terbatas.
- WebSocket menyediakan kanal dua arah, sementara AMQP unggul dalam antrean dan perutean backend.
- LwM2M menyediakan model pengelolaan perangkat, Matter menyediakan interoperabilitas rumah pintar, dan OPC UA menyediakan semantik industri.
- Modbus RTU/TCP sederhana dan populer, tetapi pemetaan register serta perlindungan jaringan harus diperhatikan.
- JSON mudah dibaca, CBOR ringkas dan biner, sedangkan Protobuf mengandalkan skema untuk efisiensi dan kompatibilitas.
- Desain pesan perlu mencantumkan identitas, waktu, satuan, versi skema, dan aturan validasi sesuai kebutuhan.

## Sumber rujukan

- OASIS, *MQTT Version 3.1.1* dan *MQTT Version 5.0*.
- Eclipse Sparkplug Working Group, *Sparkplug Specification* (Sparkplug B).
- IETF, RFC 7252 (*The Constrained Application Protocol*), RFC 7641 (*Observing Resources in CoAP*), RFC 7959 (*Block-Wise Transfers in CoAP*), RFC 8323 (*CoAP over TCP, TLS, and WebSockets*), dan RFC 8613 (*OSCORE*).
- IETF, RFC 9110 (*HTTP Semantics*), RFC 6455 (*The WebSocket Protocol*), dan RFC 8259 (*JSON*).
- OASIS, *AMQP Version 1.0*; dokumentasi resmi RabbitMQ untuk model AMQP 0-9-1.
- OMA SpecWorks, *LightweightM2M Core*, *LightweightM2M Transport*, dan registri objek OMNA/IPSO.
- Connectivity Standards Alliance, *Matter Specification* dan dokumentasi resmi Matter.
- OPC Foundation, *OPC Unified Architecture Specification*.
- Modbus Organization, *MODBUS Application Protocol Specification* dan *MODBUS Messaging on TCP/IP Implementation Guide*.
- IETF, RFC 8949 (*Concise Binary Object Representation*); Protocol Buffers Documentation dari Google.
