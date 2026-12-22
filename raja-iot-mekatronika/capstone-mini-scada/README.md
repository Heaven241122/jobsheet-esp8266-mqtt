# Capstone Mini SCADA — Mini Pabrik IoT

Proyek akhir "mini pabrik" untuk seri RAJA IoT Mekatronika: konveyor (motor lewat
relay/driver) + sensor benda IR + penghitung produk + sensor suhu-kelembapan
XY-MD02 via Modbus RTU/RS-485 (MAX485 di UART2) + e-stop NC, lengkap dengan
stack SCADA Docker (Mosquitto, Node-RED, InfluxDB 2, Telegraf, Grafana),
firmware ESP32 modular, dan simulator Python untuk uji tanpa hardware.

- Kontrak topik & payload: **[TOPICS.md](TOPICS.md)** (wajib sama di semua bagian).
- Pin & keselamatan: lihat bagian [Pin ESP32](#pin-esp32) dan [Keselamatan](#keselamatan).

## Arsitektur

```
┌───────────────────────────┐  MQTT (auth)   ┌───────────────────────┐
│ ESP32 DevKit V1           │───────────────►│ Mosquitto 2.0.20      │
│ (atau simulator Python)   │◄───────────────│ password + ACL        │
│ - relay motor, IR, e-stop │      cmd       └───────┬───────────────┘
│ - XY-MD02 via MAX485      │                        │
│ - WDT + OTA (IDLE/ESTOP)  │          ┌─────────────┼───────────────┐
└───────────────────────────┘          ▼             ▼               ▼
                                 ┌────────────┐ ┌──────────┐  ┌───────────────┐
                                 │ Node-RED   │ │ Telegraf │  │ Simulator PLC │
                                 │ dashboard  │ │ mqtt →   │  │ CP1E (status) │
                                 │ start/stop │ │ InfluxDB │  │ pabrik/plc1/  │
                                 │ /reset     │ └────┬─────┘  └───────────────┘
                                 └────────────┘      ▼
                                                ┌──────────┐   ┌──────────┐
                                                │InfluxDB 2│──►│ Grafana  │
                                                └──────────┘   └──────────┘
```

Topik utama (detail di `TOPICS.md`):
`pabrik/konveyor1/esp32/{cmd,state,telemetry,alarm,status}` dan topik status
jembatan PLC `pabrik/plc1/cp1e/status` (`online`/`offline`, retained/LWT).

## Struktur folder

| Path | Isi |
|---|---|
| `TOPICS.md` | Kontrak topik MQTT & payload JSON |
| `docker-compose.yml` | Stack 5 layanan, semua image dikunci versinya |
| `.env.example` | Contoh variabel lingkungan tanpa rahasia asli |
| `mosquitto/` | `mosquitto.conf` (tanpa anonymous), `aclfile` contoh, `passwd` (dibuat sendiri, tidak di-commit) |
| `nodered/` | `Dockerfile` (node-red-dashboard 3.6.5), `flows.json`, `flows_cred.example.json`, `settings.js`; `flows_cred.json` disalin sendiri dan di-ignore Git |
| `telegraf/telegraf.conf` | `mqtt_consumer` JSON → `influxdb_v2` |
| `grafana/` | Provisioning datasource/dashboard + `dashboards/mini-pabrik.json` |
| `firmware/` | PlatformIO ESP32 modular (lihat bawah) |
| `simulator/` | `sim_pabrik.py`, `requirements.txt`, `tests/test_sim.py` |

Versi yang dipakai (dikunci): image `eclipse-mosquitto:2.0.20`,
`nodered/node-red:4.0.9` + `node-red-dashboard@3.6.5`, `influxdb:2.7.11`,
`telegraf:1.31.3`, `grafana/grafana:11.2.0`; firmware memakai pioarduino
`55.03.313` (= **Arduino core esp32 3.3.13**, ESP-IDF 5.5.6),
`knolleary/PubSubClient@2.8.0`, `bblanchon/ArduinoJson@7.2.0`.

## Menjalankan di Windows (langkah demi langkah)

Prasyarat: Docker Desktop (mode Linux container), Python 3.10+, PlatformIO
(VS Code + ekstensi PlatformIO, atau CLI `pio`).

Semua perintah PowerShell dijalankan dari folder `capstone-mini-scada`.

### 1. Siapkan `.env` (rahasia sendiri)

```powershell
Copy-Item .env.example .env
notepad .env
```

Ganti `MQTT_PASS`, `INFLUXDB_PASSWORD`, `INFLUXDB_TOKEN`,
`GRAFANA_ADMIN_PASSWORD` dengan nilai acak Anda. Minimal:
`INFLUXDB_PASSWORD` 8 karakter, `INFLUXDB_TOKEN` panjang (mis. 32+ karakter).
Jangan commit `.env`.

### 2. Buat password file Mosquitto

```powershell
docker run --rm -v "${PWD}/mosquitto:/mosquitto/config" eclipse-mosquitto:2.0.20 `
  mosquitto_passwd -b -c /mosquitto/config/passwd pabrik "PASSWORD_MQTT_ANDA"
```

Perintah di atas menulis file ke `./mosquitto/passwd` (folder yang di-mount
`docker-compose.yml`). Samakan `PASSWORD_MQTT_ANDA` dengan `MQTT_PASS` di
`.env`. Lalu salin template kredensial Node-RED dan isi password yang sama
(Node-RED memakai `credentialSecret: false`, kredensial MQTT disimpan plaintext
di `nodered/flows_cred.json`; file itu sudah masuk `.gitignore`):

```powershell
Copy-Item nodered\flows_cred.example.json nodered\flows_cred.json
notepad nodered\flows_cred.json
```

Isinya:

```json
{ "mqtt_broker_1": { "user": "pabrik", "password": "PASSWORD_MQTT_ANDA" } }
```

Folder `./nodered` di-mount sebagai `/data` (bukan file tunggal) sehingga
tombol **Deploy** di editor Node-RED bisa menyimpan `flows.json` tanpa error
`EBUSY`; file backup/runtime Node-RED ikut di-ignore Git.

ACL contoh ada di `mosquitto/aclfile` (saat ini user `pabrik` boleh
readwrite `pabrik/#`; contoh user read-only `telegraf` ada sebagai komentar).
Jika ingin memakai user Telegraf terpisah, buat password tambahan dengan
`mosquitto_passwd -b /mosquitto/config/passwd telegraf "PASSWORD_TELEGRAF"`,
aktifkan blok `user telegraf` di `aclfile`, lalu isi `MQTT_USER`/`MQTT_PASS`
khusus layanan telegraf.

### 3. Nyalakan stack

```powershell
docker compose up -d --build
docker compose ps
docker compose logs -f mosquitto
```

Akses:

| Layanan | URL | Login |
|---|---|---|
| Node-RED dashboard | http://localhost:1880/ui | - |
| Node-RED editor | http://localhost:1880 | - |
| InfluxDB 2 | http://localhost:8086 | `INFLUXDB_USERNAME` / `INFLUXDB_PASSWORD` |
| Grafana | http://localhost:3000 | `admin` / `GRAFANA_ADMIN_PASSWORD` |

Dashboard Grafana "Mini Pabrik — Konveyor 1" sudah ter-provisioning otomatis
(datasource UID `influxdb-mini-pabrik`, bucket `mini_scada`).

### 4. Uji tanpa hardware memakai simulator

```powershell
cd simulator
py -m venv .venv
.\.venv\Scripts\Activate.ps1
pip install -r requirements.txt

$env:MQTT_USER="pabrik"
$env:MQTT_PASS="PASSWORD_MQTT_ANDA"
python sim_pabrik.py --host localhost --port 1883
```

Simulator meniru firmware: topik `pabrik/konveyor1/esp32/...` dengan payload
sesuai `TOPICS.md`, status `online`/`offline` retained (LWT), serta meniru
kehadiran jembatan PLC CP1E di `pabrik/plc1/cp1e/status` (klien MQTT kedua
dengan LWT sendiri). Buka http://localhost:1880/ui dan tekan START/STOP/RESET.

Uji otomatis logika murni (tanpa broker/paho):

```powershell
cd simulator
pytest -q
```

Ctrl+C menghentikan simulator dengan publish `offline` (bila crash, LWT
`offline` dikirim broker).

Uji manual MQTT (opsional):

```powershell
# dari folder capstone-mini-scada
docker compose exec mosquitto mosquitto_sub -u pabrik -P "PASSWORD_MQTT_ANDA" -t "pabrik/#" -v

# terminal lain: kirim perintah start
docker compose exec mosquitto mosquitto_pub -u pabrik -P "PASSWORD_MQTT_ANDA" `
  -t "pabrik/konveyor1/esp32/cmd" `
  -m '{\"ts_ms\":1766400000000,\"value\":\"start\",\"unit\":\"action\",\"quality\":\"good\"}'
```

Contoh payload per topik (state, telemetry, alarm, cmd) ada di `TOPICS.md`.

### 5. Firmware ESP32 (PlatformIO)

```powershell
cd firmware
Copy-Item include\secrets.example.h include\secrets.h
notepad include\secrets.h    # isi WIFI_SSID/PASS, MQTT_HOST/PORT/USER/PASS, OTA_PASSWORD
pio run                      # kompilasi
pio run -t upload            # flash lewat USB (upload_port otomatis/atur di platformio.ini)
pio device monitor           # serial 115200
```

MQTT HOST untuk perangkat fisik = IP LAN komputer yang menjalankan Docker
(port 1883), bukan `localhost`. Pastikan firewall Windows mengizinkan 1883
dari jaringan lokal. Jika memakai simulator, jangan jalankan simulator dan
ESP32 bersamaan karena keduanya memakai topik yang sama (client id berbeda:
ESP32 `mini-pabrik-konveyor1-<mac>`, simulator `mini-pabrik-simulator`).

Modul firmware:
- `src/main.cpp`: orkestrasi, payload JSON, publish state 1 Hz & telemetry 2 s.
- `src/wifi_mqtt.cpp`: Wi-Fi + MQTT non-blocking, reconnect backoff 1→30 s,
  LWT `status` `offline`/`online`, NTP untuk `ts_ms`.
- `src/modbus_sensor.cpp`: master Modbus RTU manual (CRC16, fungsi `0x04`
  Input Register, register 0x0001–0x0002 XY-MD02, timeout 200 ms).
- `src/conveyor.cpp`: state machine `IDLE/RUN/FAULT/ESTOP` (cermin simulator).
- `src/safety.cpp`: e-stop NC fail-safe berdebounce 30 ms + `esp_task_wdt`
  (API core 3.x, 5 s).
- `src/ota.cpp`: ArduinoOTA ber-password; layanan hanya aktif saat Wi-Fi
  tersambung, state `IDLE`/`ESTOP`, dan motor OFF, otomatis dimatikan saat
  `RUN`/`FAULT`; watchdog tetap diberi makan selama progres OTA.

OTA (ArduinoOTA, port 3232, password = `OTA_PASSWORD` pada `secrets.h`) bisa
dilepas dari PlatformIO (upload via jaringan) atau `espota.py` dari paket
framework Arduino. Pastikan konveyor IDLE/ESTOP saat update.

### 6. Uji dengan hardware

1. Rakit sesuai tabel pin di bawah; beri catu terpisah untuk motor dan
   pastikan GND bersama.
2. Set e-stop kondisi normal (kontak NC tertutup → GPIO32 LOW).
3. Nyalakan; di serial monitor cek Wi-Fi/MQTT terhubung; cek
   `pabrik/konveyor1/esp32/status` = `online`.
4. Dari dashboard Node-RED tekan START; motor berputar, state `RUN`; halangi
   sensor IR untuk menambah `count`.
5. Tekan e-stop: motor langsung mati, state `ESTOP`, alarm `ESTOP` active.
   Lepas e-stop lalu tekan RESET untuk kembali `IDLE`.
6. Cabut kabel sensor (atau matikan XY-MD02) ≥ 3 polling (±6 s): state `FAULT`
   + alarm `MODBUS_FAIL`; sambung lagi lalu RESET.

## Pin ESP32 (DevKit V1 / ESP32-WROOM-32)

Mematuhi peta pin standar tim: I2C SDA21/SCL22; UART2 RX16/TX17 (DE/RE
RS-485 GPIO4); SPI VSPI MOSI23/MISO19/SCK18/CS25; I/O aman
4,13,25,26,27,32,33; input saja 34,35,36,39 (pull-up eksternal).
Tidak memakai GPIO1/3 (UART0), GPIO0/2/5/12/15 (strapping/boot),
GPIO14 (sinyal saat boot), GPIO6–11 (flash). Relay/motor tidak memakai
GPIO5/14/15. ADC1 hanya GPIO32–36 dan 39 (proyek ini tidak memakai ADC).

| Fungsi | GPIO | Mode/level | Catatan |
|---|---|---|---|
| Relay/driver motor | 26 | output, `RELAY_ON_LEVEL` | I/O aman; sesuaikan modul relay aktif HIGH/LOW di `config.h`; beri dioda flyback jika koil |
| Sensor IR benda | 27 | `INPUT_PULLUP`, aktif LOW | I/O aman; debounce ±150 ms; level shifter/optocoupler untuk sensor 5/24 V |
| E-stop NC | 32 | `INPUT_PULLUP`, NC ke GND | Normal LOW, ditekan/kabel putus HIGH → `ESTOP` (fail-safe); pull-up eksternal 4,7–10 kΩ + kapasitor 100 nF disarankan; firmware berdebounce 30 ms |
| MAX485 DE/RE | 4 | output | I/O aman; HIGH saat kirim |
| MAX485 RO/RX | 16 | UART2 RX | **Wajib 3,3 V**: IC MAX485 bertegangan 5 V; gunakan modul MAX3485/SP3485 (3,3 V) atau pembagi tegangan (mis. 1 kΩ/2 kΩ) di jalur RO → GPIO16 agar ESP32 tidak rusak |
| MAX485 DI/TX | 17 | UART2 TX | Logika 3,3 V (VIH MAX485 umumnya 2,0 V); catu modul 5 V dan GND bersama |
| LED indikator | 33 | output | I/O aman |

`config.h` memuat `static_assert` agar pin relay/IR/e-stop/DE-RE/LED hanya
berada di daftar I/O aman.

## Keselamatan

- E-stop **hardware** wajib memutus daya motor (kontaktor/relay pengaman);
  e-stop yang dibaca ESP32 hanya pelengkap (software), bukan pengganti
  pengaman keras.
- Kontak NC dipilih agar kabel putus = kondisi darurat (fail-safe). Motor
  default OFF saat boot, `setup()` mematikan relay lebih dulu.
- Gangguan sensor Modbus 3× berturut-turut memaksa `FAULT` dan motor OFF.
- Watchdog 5 detik me-reset ESP32 jika loop macet; setelah boot motor tetap OFF.
  Timeout soket MQTT diperpendek 2 detik agar tidak memicu watchdog saat broker
  tidak terjangkau.
- OTA hanya aktif saat Wi-Fi tersambung, motor mati (`IDLE`/`ESTOP`), dan
  ber-password; callback progres OTA memberi makan watchdog agar tidak reboot
  di tengah flash.
- Jangan menyentuh bagian 220 VAC; gunakan catu motor sesuai spesifikasi
  (mis. 12/24 VDC) dengan driver yang sesuai. Untuk sinyal industri 24 VDC
  gunakan optocoupler/level shifter ke logika 3,3 V; untuk RS-485 gunakan
  MAX3485/SP3485 3,3 V atau pembagi tegangan di RO (lihat tabel pin).

## Keterbatasan & catatan uji

- **Sudah lolos kompilasi** (Desember 2026): `pio run` → `[SUCCESS]`,
  RAM 16,0 %, Flash 76,0 % (framework arduino-esp32 3.3.13). `pytest -q` di
  `simulator/` → **19 passed**. Firmware **belum di-flash ke papan ESP32 asli**.
- **Windows: `pio run` pertama bisa gagal saat mengekstrak framework** dengan
  `FileNotFoundError` pada path yang sangat panjang (lebih dari 260 karakter,
  folder `espressif__esp_matter`). Penyebabnya batas panjang path Windows.
  Pilih salah satu:
  1. Aktifkan *long paths* (butuh admin, lalu restart):
     `reg add HKLM\SYSTEM\CurrentControlSet\Control\FileSystem /v LongPathsEnabled /t REG_DWORD /d 1 /f`
  2. Atau pakai folder PlatformIO yang pendek sebelum `pio run`:
     `$env:PLATFORMIO_CORE_DIR = "C:\pio"` (PowerShell).
- **Stack Docker belum dijalankan di mesin ini**; verifikasi `docker compose
  up -d --build`, provisioning Grafana, dan build Node-RED (mengunduh
  `node-red-dashboard@3.6.5`).
- Pin Modbus XY-MD02: fungsi `0x04` (Input Register), alamat 1, 9600 8N1,
  register 0x0001 suhu (signed, skala 0,1) dan 0x0002 RH (unsigned, skala
  0,1). Cocokkan dengan datasheet modul Anda; sebagian varian berbeda.
- `ts_ms` firmware memakai epoch ms resolusi milidetik (`gettimeofday`) bila
  NTP sudah sinkron (`time > 1700000000`) dan menandai `time_synced: true`;
  bila NTP belum sinkron, firmware mengirim `ts_ms = millis()` dengan
  `time_synced: false`. Data sebelum NTP sinkron akan bertanggal 1970 sehingga
  tidak tampil di panel Grafana yang memakai rentang `-5m`/`-15m`/`-1h`.
  Sediakan akses NTP (internet atau server NTP lokal) agar waktu cepat benar.
  Simulator selalu memakai waktu sistem dan menyertakan `time_synced: true`
  pada payload JSON `state`, `telemetry`, dan `alarm`.
- Telegraf memakai parser `json_v2` (`timestamp_key = ts_ms`, format
  `unix_ms`) supaya field string dan boolean (`value`, `quality`, `estop`,
  `active`, `message`) ikut tersimpan untuk panel State/E-Stop/Riwayat Alarm.
- `reset` saat `ESTOP` masih ditekan tidak menghapus `count`; setelah e-stop
  dilepas, `reset` mengosongkan `count` dan kembali ke `IDLE` (atau `FAULT`
  bila sensor Modbus masih rusak).
- PubSubClient hanya mendukung QoS 0 saat publish (subscribe QoS 1); retain
  tetap dikelola broker. Untuk QoS publish 1 penuh perlu pustaka lain.
- Dashboard Node-RED memakai node klasik `node-red-dashboard` (ui_*),
  bukan Dashboard 2.0 `@flowfuse/node-red-dashboard`.
- Dashboard Grafana menulis bucket `mini_scada` langsung di query Flux;
  ubah bila `INFLUXDB_BUCKET` di `.env` berbeda. Nama datasource/UID tetap.
- Simulator meniru logika inti (bukan CRC Modbus / bounce IR sungguhan) dan
  memakai dua klien MQTT untuk konveyor + status PLC CP1E; saat berhenti
  simulator memanggil `wait_for_publish()` sebelum `disconnect()` agar status
  `offline` terkirim.
- ACL contoh hanya satu user `pabrik` readwrite `pabrik/#`; untuk produksi
  pisahkan user (contoh read-only Telegraf ada di `aclfile`) dan aktifkan TLS.
  Jangan buka port 1883/1880/8086/3000 ke internet.
- `nodered/flows_cred.json` (disalin dari `flows_cred.example.json`) menyimpan
  kredensial MQTT plaintext karena `credentialSecret: false`; file itu sudah
  masuk `.gitignore`. Jangan isi rahasia asli di file yang di-commit.
- OTA belum diuji di papan; perilaku `ArduinoOTA.end()` saat state berubah
  menjadi RUN/FAULT perlu diverifikasi di bench.
- Semua nilai di `.env.example`, `secrets.example.h`, dan
  `flows_cred.example.json` adalah placeholder, bukan rahasia asli. File
  `.env`, `mosquitto/passwd`, `nodered/flows_cred.json`,
  `firmware/include/secrets.h`, `.pio/`, `.venv/` sudah masuk `.gitignore`.
