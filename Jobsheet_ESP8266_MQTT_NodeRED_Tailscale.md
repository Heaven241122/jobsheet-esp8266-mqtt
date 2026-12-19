# Monitoring dan Kontrol ESP8266 via MQTT (Mosquitto) dan Node-RED dengan Akses Remote Tailscale

## 1. Identitas

| Bagian | Isian |
|---|---|
| Mata pelajaran | Praktikum Internet of Things (IoT) |
| Kelas | ........................................................ |
| Waktu | 6 × 45 menit |
| Nama/NIM | ........................................................ |

## 2. Tujuan Praktikum

Setelah menyelesaikan praktikum ini, peserta didik diharapkan mampu:

1. Menjelaskan fungsi ESP8266, MQTT, Mosquitto, Node-RED, dan Tailscale dalam sistem IoT.
2. Merangkai sensor DHT11 dan LED pada NodeMCU ESP8266.
3. Memasang serta mengonfigurasi Mosquitto sebagai broker MQTT dengan autentikasi username dan password.
4. Memprogram ESP8266 untuk mempublikasikan data suhu dan kelembapan serta menerima perintah kontrol LED.
5. Membuat dashboard monitoring dan kontrol menggunakan Node-RED.
6. Mengakses dashboard Node-RED dari jaringan luar melalui Tailscale.
7. Melakukan pengujian, pencatatan hasil, analisis, dan penyelesaian masalah sederhana pada sistem.

## 3. Dasar Teori Singkat

### 3.1 ESP8266 (NodeMCU)

ESP8266 adalah mikrokontroler dengan kemampuan Wi-Fi yang banyak digunakan untuk perangkat IoT. NodeMCU adalah papan pengembangan berbasis ESP8266 yang menyediakan pin GPIO, regulator daya, serta antarmuka USB untuk pemrograman. Pada praktikum ini, NodeMCU membaca DHT11, mengirim data melalui MQTT, dan mengendalikan LED berdasarkan pesan yang diterima. GPIO ESP8266 menggunakan level logika **3,3 V**, bukan 5 V.

### 3.2 Protokol MQTT

MQTT (*Message Queuing Telemetry Transport*) adalah protokol pesan ringan yang menggunakan model **publish/subscribe**. Perangkat pengirim disebut *publisher*, sedangkan perangkat penerima yang berlangganan pesan disebut *subscriber*.

- **Broker** adalah server pusat yang menerima pesan dari publisher dan meneruskannya kepada subscriber yang sesuai.
- **Publish** adalah proses mengirim pesan ke suatu topic.
- **Subscribe** adalah proses berlangganan suatu topic agar menerima pesan yang dipublikasikan ke topic tersebut.
- **Topic** adalah alamat atau kanal pesan berbentuk hierarki, misalnya `gw/sensor/suhu` dan `gw/led`.
- **QoS (*Quality of Service*)** mengatur jaminan pengiriman pesan:
  - **QoS 0**: pesan dikirim paling banyak satu kali tanpa jaminan diterima.
  - **QoS 1**: pesan dijamin diterima paling sedikit satu kali dan dapat terduplikasi.
  - **QoS 2**: pesan dijamin diterima tepat satu kali dengan proses pertukaran yang paling kompleks.

Publisher dan subscriber tidak harus saling mengenal; keduanya cukup terhubung ke broker dan menggunakan topic yang sama.

### 3.3 Mosquitto

Eclipse Mosquitto adalah broker MQTT yang ringan dan mendukung mekanisme autentikasi. Mosquitto menerima koneksi klien MQTT pada port TCP 1883. Dalam praktikum ini, akses anonim dinonaktifkan sehingga ESP8266, Node-RED, dan klien pengujian harus menggunakan username serta password.

### 3.4 Node-RED

Node-RED adalah perangkat lunak pemrograman visual berbasis aliran (*flow*). Setiap node memiliki fungsi tertentu, misalnya menerima pesan MQTT, mengolah data, menampilkan grafik, atau mengirim perintah. Paket **node-red-dashboard** menyediakan komponen antarmuka seperti gauge, chart, dan switch.

### 3.5 Tailscale

Tailscale adalah layanan **VPN mesh berbasis WireGuard** yang menghubungkan perangkat ke sebuah jaringan privat virtual yang disebut tailnet. Setiap perangkat memperoleh alamat IP Tailscale, umumnya dalam rentang `100.x.x.x`. Tailscale memungkinkan laptop atau HP mengakses dashboard server dari jaringan luar tanpa membuka port pada router. Pada praktikum ini, Tailscale digunakan oleh server dan perangkat client, sedangkan ESP8266 tetap berkomunikasi dengan broker melalui IP LAN server.

## 4. Alat dan Bahan

### 4.1 Perangkat keras

1. Satu buah NodeMCU ESP8266.
2. Satu kabel micro USB yang mendukung transfer data.
3. Satu LED dan satu resistor 220 ohm.
4. Satu sensor DHT11 atau modul DHT11.
5. Satu breadboard.
6. Kabel jumper secukupnya.
7. PC/laptop atau Raspberry Pi sebagai server Mosquitto dan Node-RED.
8. HP atau laptop lain sebagai client Tailscale.
9. Access point/router Wi-Fi agar NodeMCU dan server berada pada LAN yang sama.

### 4.2 Perangkat lunak

1. Arduino IDE.
2. Paket board ESP8266 untuk Arduino IDE.
3. Library **PubSubClient** dan **DHT sensor library** oleh Adafruit beserta dependensinya.
4. Mosquitto dan Mosquitto clients.
5. Node.js LTS, Node-RED, dan node-red-dashboard.
6. Tailscale pada server dan perangkat client.
7. Web browser.

## 5. Skema Rangkaian

Gunakan supply 3,3 V untuk DHT11. Jika menggunakan sensor DHT11 tanpa modul, tambahkan resistor pull-up 4,7–10 kohm antara pin data dan 3,3 V. Modul DHT11 tiga pin umumnya sudah memiliki komponen tersebut.

| Komponen | Pin komponen | Terhubung ke NodeMCU | Keterangan |
|---|---|---|---|
| DHT11 | VCC | 3V3 | Supply 3,3 V |
| DHT11 | DATA | D2 / GPIO4 | Data suhu dan kelembapan |
| DHT11 | GND | GND | Ground bersama |
| LED | Anoda/kaki panjang | D1 / GPIO5 melalui resistor 220 ohm | Arus LED dibatasi resistor |
| LED | Katoda/kaki pendek | GND | Ground |

Urutan koneksi LED adalah **D1 → resistor 220 ohm → anoda LED → katoda LED → GND**. Pastikan semua koneksi benar sebelum kabel USB dicolokkan.

> **Catatan pin:** Hindari D3 (GPIO0), D4 (GPIO2), dan D8 (GPIO15) untuk sensor karena ketiganya adalah *strapping pin* yang menentukan mode boot ESP8266. D4 juga terhubung ke LED *built-in*. Karena itu DHT11 dipasang di D2 (GPIO4).

## 6. Langkah Kerja

### A. Instalasi dan Konfigurasi Mosquitto

#### 1. Menentukan alamat IP server

Catat alamat IP LAN server, misalnya `192.168.1.10`. Alamat ini akan digunakan pada kode ESP8266 dan konfigurasi broker di Node-RED.

Pada Windows, jalankan:

```powershell
ipconfig
```

Pada Linux/Raspberry Pi, jalankan:

```bash
hostname -I
```

Gunakan alamat IP LAN yang sesuai dengan jaringan Wi-Fi NodeMCU. Sebaiknya gunakan DHCP reservation pada router agar alamat IP server tidak berubah.

#### 2. Instalasi Mosquitto pada Windows

1. Unduh installer Mosquitto untuk Windows dari situs resmi Eclipse Mosquitto.
2. Pasang Mosquitto beserta komponen service dan command-line tools.
3. Buka PowerShell sebagai Administrator.
4. Buat user MQTT bernama `gwuser`. Opsi `-c` membuat file password baru; jangan gunakan `-c` lagi ketika menambahkan user berikutnya karena file lama akan ditimpa.

```powershell
& "C:\Program Files\Mosquitto\mosquitto_passwd.exe" -c "C:\Program Files\Mosquitto\passwordfile" gwuser
```

5. Masukkan password baru ketika diminta. Password tidak akan tampil saat diketik.
6. Buka file konfigurasi sebagai Administrator:

```powershell
notepad "C:\Program Files\Mosquitto\mosquitto.conf"
```

7. Pastikan file `mosquitto.conf` memuat konfigurasi berikut. Gunakan garis miring pada path Windows.

```conf
listener 1883
allow_anonymous false
password_file C:/Program Files/Mosquitto/passwordfile
```

`listener 1883` tanpa alamat membuat broker menerima koneksi IPv4 dan IPv6, sehingga pengujian dengan `-h localhost` tetap berhasil.

8. Restart service Mosquitto:

```powershell
Restart-Service -Name mosquitto
```

9. Periksa status service:

```powershell
Get-Service -Name mosquitto
```

#### 3. Instalasi Mosquitto pada Linux/Raspberry Pi

1. Pasang broker dan klien Mosquitto:

```bash
sudo apt update
sudo apt install -y mosquitto mosquitto-clients
```

2. Buat user `gwuser` dan file password:

```bash
sudo mosquitto_passwd -c /etc/mosquitto/passwd gwuser
```

3. Untuk menambahkan user lain tanpa menghapus user yang sudah ada, jalankan perintah tanpa opsi `-c`:

```bash
sudo mosquitto_passwd /etc/mosquitto/passwd user_tambahan
```

4. Atur kepemilikan dan hak akses file password:

```bash
sudo chown root:mosquitto /etc/mosquitto/passwd
sudo chmod 640 /etc/mosquitto/passwd
```

5. Buat file konfigurasi baru di direktori `conf.d` (file utama `/etc/mosquitto/mosquitto.conf` sudah memuat `include_dir /etc/mosquitto/conf.d`, dan file ini tidak tertimpa saat `apt upgrade`):

```bash
sudo nano /etc/mosquitto/conf.d/local.conf
```

6. Isi file tersebut dengan konfigurasi berikut:

```conf
listener 1883
allow_anonymous false
password_file /etc/mosquitto/passwd
```

7. Aktifkan dan restart Mosquitto:

```bash
sudo systemctl enable mosquitto
sudo systemctl restart mosquitto
sudo systemctl status mosquitto
```

#### 4. Menguji publish dan subscribe

Buka dua terminal pada server. Ganti `PASSWORD_MQTT` dengan password `gwuser`.

Terminal pertama menjalankan subscriber untuk seluruh topic di bawah `gw/`:

Windows:

```powershell
& "C:\Program Files\Mosquitto\mosquitto_sub.exe" -h localhost -p 1883 -u gwuser -P "PASSWORD_MQTT" -t "gw/#" -v
```

Linux:

```bash
mosquitto_sub -h localhost -p 1883 -u gwuser -P "PASSWORD_MQTT" -t "gw/#" -v
```

Terminal kedua mempublikasikan pesan percobaan:

Windows:

```powershell
& "C:\Program Files\Mosquitto\mosquitto_pub.exe" -h localhost -p 1883 -u gwuser -P "PASSWORD_MQTT" -t "gw/test" -m "hello" -q 1
```

Linux:

```bash
mosquitto_pub -h localhost -p 1883 -u gwuser -P "PASSWORD_MQTT" -t "gw/test" -m "hello" -q 1
```

Terminal subscriber harus menampilkan topic `gw/test` dan pesan `hello`. Uji juga autentikasi dengan password yang salah; koneksi harus ditolak.

### B. Instalasi Node.js dan Node-RED

1. Pasang **Node.js versi LTS** dari situs resmi Node.js atau melalui package manager yang menyediakan versi LTS yang masih didukung.
2. Periksa instalasi:

```bash
node -v
npm -v
```

3. Pasang Node-RED secara global.

Windows, pada terminal Administrator:

```powershell
npm install -g node-red
```

Linux:

```bash
sudo npm install -g node-red
```

Raspberry Pi / Debian (disarankan memakai skrip installer resmi Node-RED, yang sekaligus memasang Node.js dan service):

```bash
bash <(curl -sL https://github.com/node-red/linux-installers/releases/latest/download/update-nodejs-and-nodered-deb)
```

4. Jalankan Node-RED pada port 1880:

```bash
node-red -p 1880
```

5. Buka editor Node-RED melalui browser pada server:

```text
http://localhost:1880
```

6. Pasang dashboard melalui menu **hamburger → Manage palette → Install**.
7. Cari `node-red-dashboard`, pilih paket tersebut, lalu klik **Install**.
8. Setelah instalasi selesai, komponen seperti `ui_gauge`, `ui_chart`, dan `ui_switch` akan tersedia pada palette.

> **Catatan:** `node-red-dashboard` (Dashboard 1) sudah berstatus *legacy* dan tidak dikembangkan lagi, tetapi masih bisa dipasang dan cukup untuk praktikum ini. Penggantinya adalah `@flowfuse/node-red-dashboard` (Dashboard 2), yang memakai node berbeda sehingga flow JSON di bawah perlu disesuaikan bila ingin migrasi.

### C. Pemrograman ESP8266 di Arduino IDE

#### 1. Menambahkan board ESP8266

1. Buka **File → Preferences**.
2. Pada **Additional Boards Manager URLs**, masukkan URL berikut:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

3. Buka **Tools → Board → Boards Manager**.
4. Cari `esp8266`, lalu pasang paket **esp8266 by ESP8266 Community**.
5. Pilih **Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)**.
6. Pilih port COM atau port serial NodeMCU yang terdeteksi.

#### 2. Memasang library

Buka **Tools → Manage Libraries**, kemudian pasang:

1. **PubSubClient** oleh Nick O'Leary.
2. **DHT sensor library** oleh Adafruit.
3. **Adafruit Unified Sensor** jika diminta sebagai dependensi.

#### 3. Kode lengkap NodeMCU

Salin kode berikut ke sketch Arduino IDE. Ganti `NAMA_WIFI`, `PASSWORD_WIFI`, `192.168.1.10`, dan `PASSWORD_MQTT` sesuai konfigurasi jaringan.

```cpp
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* WIFI_SSID = "NAMA_WIFI";
const char* WIFI_PASSWORD = "PASSWORD_WIFI";

const char* MQTT_SERVER = "192.168.1.10";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_USER = "gwuser";
const char* MQTT_PASSWORD = "PASSWORD_MQTT";

const char* TOPIC_SUHU = "gw/sensor/suhu";
const char* TOPIC_KELEMBAPAN = "gw/sensor/kelembapan";
const char* TOPIC_LED = "gw/led";

#define DHTPIN D2
#define DHTTYPE DHT11
#define LEDPIN D1

const unsigned long INTERVAL_PUBLISH = 5000UL;
const unsigned long INTERVAL_RECONNECT = 5000UL;

DHT dht(DHTPIN, DHTTYPE);
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

unsigned long waktuPublishTerakhir = 0;
unsigned long waktuReconnectTerakhir = 0;

void callbackMQTT(char* topic, byte* payload, unsigned int length) {
  if (strcmp(topic, TOPIC_LED) != 0) {
    return;
  }

  String pesan;
  pesan.reserve(length);

  for (unsigned int i = 0; i < length; i++) {
    pesan += static_cast<char>(payload[i]);
  }

  pesan.trim();
  pesan.toUpperCase();

  if (pesan == "ON") {
    digitalWrite(LEDPIN, HIGH);
    Serial.println("LED ON");
  } else if (pesan == "OFF") {
    digitalWrite(LEDPIN, LOW);
    Serial.println("LED OFF");
  } else {
    Serial.println("Perintah LED tidak dikenal");
  }
}

bool reconnectMQTT() {
  String clientId = "NodeMCU-GW-";
  clientId += String(ESP.getChipId(), HEX);

  Serial.print("Menghubungkan ke broker MQTT... ");

  if (mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
    Serial.println("berhasil");
    mqttClient.subscribe(TOPIC_LED, 1);
    return true;
  }

  Serial.print("gagal, rc=");
  Serial.println(mqttClient.state());
  return false;
}

void setup() {
  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);

  Serial.begin(115200);
  Serial.println();
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan ke Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Wi-Fi terhubung, IP NodeMCU: ");
  Serial.println(WiFi.localIP());

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setCallback(callbackMQTT);
}

void loop() {
  unsigned long sekarang = millis();

  if (WiFi.status() != WL_CONNECTED) {
    // ESP8266 akan mencoba menyambung ulang Wi-Fi secara otomatis.
    if (sekarang - waktuReconnectTerakhir >= INTERVAL_RECONNECT) {
      waktuReconnectTerakhir = sekarang;
      Serial.println("Wi-Fi terputus, menunggu koneksi kembali...");
    }
    return;
  }

  if (!mqttClient.connected()) {
    if (sekarang - waktuReconnectTerakhir >= INTERVAL_RECONNECT) {
      waktuReconnectTerakhir = sekarang;

      if (reconnectMQTT()) {
        waktuReconnectTerakhir = 0;
      }
    }
  } else {
    mqttClient.loop();
  }

  if (mqttClient.connected() &&
      sekarang - waktuPublishTerakhir >= INTERVAL_PUBLISH) {
    waktuPublishTerakhir = sekarang;

    float suhu = dht.readTemperature();
    float kelembapan = dht.readHumidity();

    if (isnan(suhu) || isnan(kelembapan)) {
      Serial.println("Gagal membaca DHT11");
      return;
    }

    char payloadSuhu[16];
    char payloadKelembapan[16];
    dtostrf(suhu, 0, 1, payloadSuhu);
    dtostrf(kelembapan, 0, 1, payloadKelembapan);

    mqttClient.publish(TOPIC_SUHU, payloadSuhu);
    mqttClient.publish(TOPIC_KELEMBAPAN, payloadKelembapan);

    Serial.printf("Suhu: %.1f C | Kelembapan: %.1f %%\n", suhu, kelembapan);
  }
}
```

Kode menggunakan `millis()` untuk publish setiap lima detik dan membatasi percobaan reconnect MQTT setiap lima detik tanpa loop reconnect yang terus-menerus. Callback menerima payload `ON` atau `OFF` pada topic `gw/led`.

#### 4. Upload dan pengujian

1. Hubungkan NodeMCU ke komputer dengan kabel micro USB.
2. Klik **Verify/Compile**, kemudian klik **Upload**.
3. Buka **Tools → Serial Monitor** dan pilih baud rate **115200**.
4. Tekan tombol `RST` pada NodeMCU jika perlu.
5. Pastikan Serial Monitor menunjukkan Wi-Fi terhubung, MQTT berhasil terhubung, dan data DHT11 dikirim setiap lima detik.
6. Jalankan subscriber pada server untuk melihat data sensor:

Windows:

```powershell
& "C:\Program Files\Mosquitto\mosquitto_sub.exe" -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/#" -v
```

Linux:

```bash
mosquitto_sub -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/#" -v
```

7. Uji kontrol LED dari server:

Windows:

```powershell
& "C:\Program Files\Mosquitto\mosquitto_pub.exe" -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/led" -m "ON" -q 1
& "C:\Program Files\Mosquitto\mosquitto_pub.exe" -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/led" -m "OFF" -q 1
```

Linux:

```bash
mosquitto_pub -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/led" -m "ON" -q 1
mosquitto_pub -h 192.168.1.10 -u gwuser -P "PASSWORD_MQTT" -t "gw/led" -m "OFF" -q 1
```

### D. Membuat Flow Node-RED

#### 1. Susunan flow

Buat hubungan node berikut:

```text
mqtt in (gw/sensor/suhu) ────────► gauge Suhu
                              └──► chart Suhu

mqtt in (gw/sensor/kelembapan) ──► gauge Kelembapan
                              └──► chart Kelembapan

switch dashboard LED ────────────► mqtt out (gw/led)
```

Switch harus menghasilkan payload string `ON` saat aktif dan `OFF` saat nonaktif.

#### 2. Import JSON flow

1. Pada editor Node-RED, pilih **menu hamburger → Import**.
2. Salin seluruh JSON berikut, tempel pada kotak import, lalu klik **Import**.

```json
[
  {
    "id": "flow_gw",
    "type": "tab",
    "label": "Monitoring GW",
    "disabled": false,
    "info": "Monitoring DHT11 dan kontrol LED ESP8266"
  },
  {
    "id": "mqtt_broker_gw",
    "type": "mqtt-broker",
    "name": "Broker Mosquitto GW",
    "broker": "127.0.0.1",
    "port": "1883",
    "clientid": "",
    "autoConnect": true,
    "usetls": false,
    "protocolVersion": "4",
    "keepalive": "60",
    "cleansession": true,
    "autoUnsubscribe": true,
    "birthTopic": "",
    "birthQos": "0",
    "birthRetain": "false",
    "birthPayload": "",
    "birthMsg": {},
    "closeTopic": "",
    "closeQos": "0",
    "closeRetain": "false",
    "closePayload": "",
    "closeMsg": {},
    "willTopic": "",
    "willQos": "0",
    "willRetain": "false",
    "willPayload": "",
    "willMsg": {},
    "userProps": "",
    "sessionExpiry": ""
  },
  {
    "id": "ui_tab_gw",
    "type": "ui_tab",
    "name": "Monitoring GW",
    "icon": "dashboard",
    "disabled": false,
    "hidden": false
  },
  {
    "id": "ui_group_sensor",
    "type": "ui_group",
    "name": "Sensor DHT11",
    "tab": "ui_tab_gw",
    "order": 1,
    "disp": true,
    "width": "6",
    "collapse": false,
    "className": ""
  },
  {
    "id": "ui_group_led",
    "type": "ui_group",
    "name": "Kontrol LED",
    "tab": "ui_tab_gw",
    "order": 2,
    "disp": true,
    "width": "6",
    "collapse": false,
    "className": ""
  },
  {
    "id": "mqtt_in_suhu",
    "type": "mqtt in",
    "z": "flow_gw",
    "name": "Data Suhu",
    "topic": "gw/sensor/suhu",
    "qos": "1",
    "datatype": "auto-detect",
    "broker": "mqtt_broker_gw",
    "nl": false,
    "rap": true,
    "rh": 0,
    "inputs": 0,
    "x": 150,
    "y": 120,
    "wires": [
      [
        "gauge_suhu",
        "chart_suhu"
      ]
    ]
  },
  {
    "id": "gauge_suhu",
    "type": "ui_gauge",
    "z": "flow_gw",
    "name": "Gauge Suhu",
    "group": "ui_group_sensor",
    "order": 1,
    "width": 0,
    "height": 0,
    "gtype": "gage",
    "title": "Suhu",
    "label": "°C",
    "format": "{{value}}",
    "min": 0,
    "max": "50",
    "colors": [
      "#00b500",
      "#e6e600",
      "#ca3838"
    ],
    "seg1": "",
    "seg2": "",
    "diff": false,
    "className": "",
    "x": 400,
    "y": 80,
    "wires": []
  },
  {
    "id": "chart_suhu",
    "type": "ui_chart",
    "z": "flow_gw",
    "name": "Chart Suhu",
    "group": "ui_group_sensor",
    "order": 2,
    "width": 0,
    "height": 0,
    "label": "Suhu (°C)",
    "chartType": "line",
    "legend": "false",
    "xformat": "HH:mm:ss",
    "interpolate": "linear",
    "nodata": "Belum ada data",
    "dot": false,
    "ymin": "0",
    "ymax": "50",
    "removeOlder": 1,
    "removeOlderPoints": "",
    "removeOlderUnit": "3600",
    "cutout": 0,
    "useOneColor": false,
    "useUTC": false,
    "colors": [
      "#d62728",
      "#aec7e8",
      "#ff7f0e",
      "#98df8a",
      "#ff9896",
      "#9467bd",
      "#c5b0d5",
      "#8c564b",
      "#c49c94"
    ],
    "outputs": 1,
    "useDifferentColor": false,
    "className": "",
    "x": 400,
    "y": 160,
    "wires": [
      []
    ]
  },
  {
    "id": "mqtt_in_kelembapan",
    "type": "mqtt in",
    "z": "flow_gw",
    "name": "Data Kelembapan",
    "topic": "gw/sensor/kelembapan",
    "qos": "1",
    "datatype": "auto-detect",
    "broker": "mqtt_broker_gw",
    "nl": false,
    "rap": true,
    "rh": 0,
    "inputs": 0,
    "x": 180,
    "y": 280,
    "wires": [
      [
        "gauge_kelembapan",
        "chart_kelembapan"
      ]
    ]
  },
  {
    "id": "gauge_kelembapan",
    "type": "ui_gauge",
    "z": "flow_gw",
    "name": "Gauge Kelembapan",
    "group": "ui_group_sensor",
    "order": 3,
    "width": 0,
    "height": 0,
    "gtype": "gage",
    "title": "Kelembapan",
    "label": "%RH",
    "format": "{{value}}",
    "min": 0,
    "max": "100",
    "colors": [
      "#00b500",
      "#e6e600",
      "#ca3838"
    ],
    "seg1": "",
    "seg2": "",
    "diff": false,
    "className": "",
    "x": 440,
    "y": 240,
    "wires": []
  },
  {
    "id": "chart_kelembapan",
    "type": "ui_chart",
    "z": "flow_gw",
    "name": "Chart Kelembapan",
    "group": "ui_group_sensor",
    "order": 4,
    "width": 0,
    "height": 0,
    "label": "Kelembapan (%RH)",
    "chartType": "line",
    "legend": "false",
    "xformat": "HH:mm:ss",
    "interpolate": "linear",
    "nodata": "Belum ada data",
    "dot": false,
    "ymin": "0",
    "ymax": "100",
    "removeOlder": 1,
    "removeOlderPoints": "",
    "removeOlderUnit": "3600",
    "cutout": 0,
    "useOneColor": false,
    "useUTC": false,
    "colors": [
      "#1f77b4",
      "#aec7e8",
      "#ff7f0e",
      "#98df8a",
      "#ff9896",
      "#9467bd",
      "#c5b0d5",
      "#8c564b",
      "#c49c94"
    ],
    "outputs": 1,
    "useDifferentColor": false,
    "className": "",
    "x": 450,
    "y": 320,
    "wires": [
      []
    ]
  },
  {
    "id": "switch_led",
    "type": "ui_switch",
    "z": "flow_gw",
    "name": "Switch LED",
    "label": "LED",
    "tooltip": "Kirim ON atau OFF ke ESP8266",
    "group": "ui_group_led",
    "order": 1,
    "width": 0,
    "height": 0,
    "passthru": true,
    "decouple": "false",
    "topic": "gw/led",
    "topicType": "str",
    "style": "",
    "onvalue": "ON",
    "onvalueType": "str",
    "onicon": "",
    "oncolor": "",
    "offvalue": "OFF",
    "offvalueType": "str",
    "officon": "",
    "offcolor": "",
    "animate": false,
    "className": "",
    "x": 160,
    "y": 420,
    "wires": [
      [
        "mqtt_out_led"
      ]
    ]
  },
  {
    "id": "mqtt_out_led",
    "type": "mqtt out",
    "z": "flow_gw",
    "name": "Perintah LED",
    "topic": "gw/led",
    "qos": "1",
    "retain": "false",
    "respTopic": "",
    "contentType": "",
    "userProps": "",
    "correl": "",
    "expiry": "",
    "broker": "mqtt_broker_gw",
    "x": 410,
    "y": 420,
    "wires": []
  }
]
```

#### 3. Mengonfigurasi dan menjalankan flow

1. Klik dua kali salah satu node MQTT, lalu buka konfigurasi **Broker Mosquitto GW**.
2. Alamat broker sudah diisi `127.0.0.1` karena Node-RED dan Mosquitto berjalan di server yang sama. Ubah ke IP server Mosquitto hanya jika broker berada di komputer lain. Client ID sengaja dikosongkan agar Node-RED membuat ID unik secara otomatis.
3. Pada bagian **Security**, isi username `gwuser` dan password MQTT yang telah dibuat.
4. Klik **Update/Done**, kemudian klik **Deploy**.
5. Pastikan seluruh node MQTT menampilkan status **connected**.
6. Buka dashboard:

```text
http://localhost:1880/ui
```

7. Amati gauge dan chart suhu serta kelembapan. Gerakkan switch LED dan pastikan LED menyala ketika payload `ON` dikirim serta mati ketika payload `OFF` dikirim.

### E. Instalasi Tailscale dan Akses Remote

#### 1. Memasang Tailscale pada server

**Windows:**

1. Unduh dan pasang Tailscale untuk Windows dari situs resmi Tailscale.
2. Buka Tailscale melalui ikon pada system tray.
3. Klik **Log in** dan masuk menggunakan akun Tailscale.

**Linux/Raspberry Pi:**

```bash
curl -fsSL https://tailscale.com/install.sh | sh
sudo tailscale up
```

Buka URL login yang ditampilkan, kemudian masuk menggunakan akun Tailscale.

#### 2. Memasang Tailscale pada HP/laptop client

1. Pada HP, pasang aplikasi Tailscale dari Google Play Store atau Apple App Store. Pada laptop client, pasang Tailscale dari situs resmi Tailscale.
2. Login menggunakan **akun yang sama** sehingga server dan client berada dalam tailnet yang sama.
3. Aktifkan koneksi Tailscale pada client.

#### 3. Memeriksa IP Tailscale server

Jalankan perintah berikut pada server:

```bash
tailscale ip -4
```

Hasilnya berupa alamat `100.x.x.x`, misalnya `100.101.102.103`. Gunakan alamat hasil perintah tersebut, bukan angka contoh.

Status perangkat dapat diperiksa dengan:

```bash
tailscale status
```

#### 4. Membuka firewall Windows

Jika server menggunakan Windows, buka **PowerShell sebagai Administrator**, lalu izinkan koneksi masuk TCP untuk Node-RED dan Mosquitto:

```powershell
New-NetFirewallRule -DisplayName "Node-RED via Tailscale TCP 1880" -Direction Inbound -Protocol TCP -LocalPort 1880 -Action Allow -Profile Any -RemoteAddress 100.64.0.0/10
New-NetFirewallRule -DisplayName "Mosquitto MQTT LAN TCP 1883" -Direction Inbound -Protocol TCP -LocalPort 1883 -Action Allow -Profile Private -RemoteAddress LocalSubnet
```

Port 1880 hanya dibuka untuk alamat Tailscale (`100.64.0.0/10`), sehingga dashboard bisa dibuka dari client Tailscale tetapi tidak dari sembarang perangkat di Wi-Fi yang sama. Port 1883 hanya dibuka untuk subnet LAN pada profil jaringan *Private*, agar ESP8266 dapat terhubung ke broker. Pastikan profil jaringan Wi-Fi server diset ke **Private**.

> **Penting — keamanan editor Node-RED:** Secara bawaan editor Node-RED (`http://IP:1880`) tidak memakai login, dan siapa pun yang bisa membukanya dapat menjalankan perintah di server (misalnya lewat node `exec`). Aktifkan `adminAuth` di file `settings.js` Node-RED (folder `.node-red` di direktori user), lalu buat hash password dengan perintah berikut dan salin hasilnya ke `settings.js`:
>
> ```bash
> node-red admin hash-pw
> ``` Pada Linux dengan firewall aktif, izinkan kedua port tersebut sesuai firewall yang digunakan dan kebijakan jaringan setempat.

#### 5. Mengakses dashboard dari jaringan luar

1. Pastikan Node-RED dan Mosquitto berjalan pada server.
2. Pastikan Tailscale aktif pada server dan client.
3. Pada client, gunakan koneksi jaringan luar, misalnya hotspot/data seluler yang berbeda dari LAN server.
4. Buka alamat berikut pada browser client dan ganti `100.x.x.x` dengan hasil `tailscale ip -4` pada server:

```text
http://100.x.x.x:1880/ui
```

5. Pastikan data sensor tampil dan switch dapat mengontrol LED.

**Alur koneksi yang benar:** ESP8266 tetap terhubung ke broker Mosquitto melalui **IP LAN server**, misalnya `192.168.1.10:1883`. ESP8266 tidak menjalankan Tailscale. Tailscale digunakan oleh server dan HP/laptop client agar client dari jaringan luar dapat mengakses Node-RED melalui IP `100.x.x.x` pada port 1880.

## 7. Tabel Pengamatan

Isi tabel berikut selama praktikum. Gunakan waktu pengamatan yang sama untuk pasangan data suhu dan kelembapan.

| No. | Waktu | Suhu (°C) | Kelembapan (%RH) | Payload `gw/led` | Keadaan LED | Keterangan |
|---:|---|---|---|---|---|---|
| 1 |  |  |  |  |  |  |
| 2 |  |  |  |  |  |  |
| 3 |  |  |  |  |  |  |
| 4 |  |  |  |  |  |  |
| 5 |  |  |  |  |  |  |

## 8. Pertanyaan/Tugas Analisis

1. Jelaskan perbedaan mekanisme publish dan subscribe pada MQTT, serta mengapa ESP8266 dan Node-RED dapat berkomunikasi tanpa membuka koneksi langsung satu sama lain.
2. Bandingkan QoS 0, QoS 1, dan QoS 2. QoS mana yang sesuai untuk perintah kontrol LED pada praktikum ini? Jelaskan alasan dan konsekuensinya.
3. Mengapa fungsi `millis()` lebih sesuai daripada `delay(5000)` untuk pengiriman data sensor sambil menerima perintah MQTT? Jelaskan berdasarkan kode yang digunakan.
4. Jelaskan fungsi `allow_anonymous false` dan `password_file` pada Mosquitto. Apa risikonya jika broker dapat diakses secara anonim oleh perangkat lain?
5. Gambarkan dan jelaskan alur data dari DHT11 hingga tampil pada dashboard HP dari jaringan luar, serta alur perintah switch hingga LED berubah. Jelaskan pula mengapa ESP8266 menggunakan IP LAN, sedangkan client remote menggunakan IP Tailscale.

## 9. Kesimpulan

Tuliskan kesimpulan berdasarkan tujuan praktikum, hasil pengamatan, dan jawaban analisis.

........................................................................................................................................

........................................................................................................................................

........................................................................................................................................

........................................................................................................................................

## 10. Troubleshooting Umum

| Masalah | Kemungkinan penyebab | Solusi |
|---|---|---|
| NodeMCU tidak terdeteksi di Arduino IDE | Kabel USB hanya untuk charging, driver USB belum terpasang, atau port salah | Gunakan kabel data, pasang driver USB-to-serial yang sesuai, lalu pilih port yang benar |
| Paket board ESP8266 tidak muncul | URL Boards Manager salah atau tidak ada koneksi internet | Periksa kembali URL paket ESP8266, koneksi internet, dan daftar board pada Boards Manager |
| Kode gagal dikompilasi karena library tidak ditemukan | PubSubClient, DHT sensor library, atau dependensi belum terpasang | Pasang library melalui Library Manager dan pastikan nama library sesuai petunjuk |
| Pembacaan DHT11 menghasilkan `nan` | Pin data salah, supply/ground terlepas, atau sensor belum siap | Pastikan DATA ke D2/GPIO4, VCC ke 3,3 V, GND terhubung, dan beri waktu sensor sebelum pembacaan |
| LED tidak menyala | LED terpasang terbalik, resistor/koneksi terlepas, atau pin tidak sesuai | Periksa polaritas LED, rangkaian resistor 220 ohm, dan koneksi D1/GPIO5 |
| Wi-Fi tidak terhubung | SSID/password salah atau sinyal lemah | Periksa kredensial, gunakan jaringan 2,4 GHz yang kompatibel dengan ESP8266, dan dekatkan NodeMCU ke access point |
| ESP8266 gagal terhubung ke MQTT | IP server salah, broker berhenti, username/password salah, atau port 1883 terhalang | Cocokkan IP LAN, periksa service Mosquitto, uji dengan `mosquitto_sub`, dan periksa firewall |
| Mosquitto gagal dijalankan setelah konfigurasi | Kesalahan sintaks, path password salah, atau konfigurasi listener bertentangan | Periksa isi file konfigurasi dan log service Mosquitto, lalu pastikan path file password benar |
| Node MQTT di Node-RED berstatus disconnected | IP, port, atau kredensial broker salah | Edit config node `mqtt-broker`, isi IP LAN serta kredensial yang benar, lalu Deploy |
| Gauge/chart tidak menampilkan data | Topic tidak sama, data DHT11 gagal, atau pesan tidak sampai ke broker | Cocokkan topic, periksa Serial Monitor, dan pantau `gw/#` menggunakan `mosquitto_sub` |
| Switch tidak mengendalikan LED | Payload/topic salah atau ESP8266 belum subscribe | Pastikan switch mengirim `ON`/`OFF` ke `gw/led` dan status MQTT ESP8266 connected |
| Dashboard dapat dibuka di server tetapi tidak melalui Tailscale | Tailscale nonaktif, akun berbeda, IP salah, atau port 1880 terhalang | Periksa `tailscale status`, gunakan akun yang sama, salin hasil `tailscale ip -4`, dan periksa firewall |
| Client remote dapat terhubung tetapi dashboard lambat/terputus | Koneksi internet server/client tidak stabil atau service kehabisan sumber daya | Periksa kualitas jaringan, status Tailscale, penggunaan resource server, dan log Node-RED |
