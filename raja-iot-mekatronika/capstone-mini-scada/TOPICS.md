# TOPICS.md — Kontrak Topik MQTT & Payload JSON

Dokumen ini adalah **satu-satunya sumber kebenaran** untuk topik dan payload
mini pabrik. Semua bagian (firmware ESP32, simulator Python, Node-RED, Telegraf,
Grafana) wajib memakai nama topik dan kunci JSON yang persis sama.

## Konvensi umum (kontrak bersama tim)

- Pola topik: `pabrik/<area>/<perangkat>/<jenis>`
- `<jenis>` hanya salah satu dari: `telemetry`, `state`, `cmd`, `alarm`, `status`.
- `status` = **LWT retained** berisi teks biasa `online` atau `offline`.
- Payload JSON minimal: `{ts_ms, value, unit, quality}` dengan
  `quality` = `good` | `fault`.
- Telemetry boleh banyak field, mis. `{ts_ms, temp_c, rh_pct, quality}`.
- `ts_ms` = epoch Unix dalam milidetik. Field `time_synced` (bool) menandai
  apakah jam perangkat sudah sinkron NTP: `true` = `ts_ms` epoch ms asli
  (resolusi milidetik); `false` = fallback `millis()` (sejak boot) sehingga
  data tidak tampil di panel Grafana berbasis waktu sampai NTP sinkron.
  Simulator selalu mengirim `time_synced: true`.
- QoS default 1. Retain sesuai tabel. Semua koneksi MQTT wajib auth (bukan anonim).

## Perangkat di proyek ini

| Bagian | Prefix perangkat |
|---|---|
| Capstone mini pabrik (ESP32 / simulator) | `pabrik/konveyor1/esp32` |
| Jembatan PLC CP1E (dari `iot-cp1e-e20-esp32/`) | `pabrik/plc1/cp1e` |
| Jobsheet seri M | `pabrik/lab/xymd02`, `pabrik/lab/tangki1`, `pabrik/lab/stepper1`, `pabrik/lab/motordc1`, `pabrik/lab/getaran1` |

## Daftar topik capstone (`pabrik/konveyor1/esp32/...`)

| Topik | Arah | Retain | QoS | Isi |
|---|---|---|---|---|
| `pabrik/konveyor1/esp32/cmd` | Node-RED → perangkat | tidak | 1 | Perintah `start`, `stop`, `reset` |
| `pabrik/konveyor1/esp32/state` | perangkat → broker | ya | 1 | State machine + info perangkat |
| `pabrik/konveyor1/esp32/telemetry` | perangkat → broker | tidak | 0 | Suhu, kelembapan, hitungan produk |
| `pabrik/konveyor1/esp32/alarm` | perangkat → broker | ya | 1 | Kejadian alarm / pemulihan |
| `pabrik/konveyor1/esp32/status` | perangkat → broker (LWT) | ya | 1 | `online` / `offline` (teks biasa) |

### Topik jembatan PLC CP1E

| Topik | Arah | Retain | QoS | Isi |
|---|---|---|---|---|
| `pabrik/plc1/cp1e/status` | jembatan PLC → broker (LWT) | ya | 1 | `online` / `offline` (teks biasa) |

Jenis lain pada prefix `pabrik/plc1/cp1e/` (`state`, `telemetry`, `cmd`, `alarm`)
dicadangkan untuk jembatan `iot-cp1e-e20-esp32/` dan memakai kontrak JSON yang
sama. Simulator mini pabrik hanya meniru kehadiran jembatan PLC lewat topik
`status` (dua klien MQTT, masing-masing dengan LWT sendiri).

## Skema payload capstone

### 1. `pabrik/konveyor1/esp32/cmd`

Dikirim oleh tombol dashboard Node-RED, dibaca oleh firmware/simulator.

```json
{"ts_ms":1766400000000,"time_synced":true,"value":"start","unit":"action","quality":"good"}
```

| Kunci | Tipe | Nilai |
|---|---|---|
| `ts_ms` | integer | epoch ms (diisi Node-RED) |
| `time_synced` | bool | `true` (jam Node-RED sudah sinkron) |
| `value` | string | `"start"`, `"stop"`, atau `"reset"` |
| `unit` | string | `"action"` |
| `quality` | string | `"good"` |

Firmware/simulator wajib punya perilaku aman bila payload rusak/asing: abaikan.

### 2. `pabrik/konveyor1/esp32/state`

Dikirim perangkat minimal 1 Hz, saat perintah diterima, saat state berubah, dan
saat `count` berubah. Retained.

```json
{
  "ts_ms": 1766400000000,
  "time_synced": true,
  "value": "IDLE",
  "unit": "state",
  "quality": "good",
  "estop": false,
  "motor_on": false,
  "count": 12,
  "uptime_s": 123,
  "rssi": -61,
  "ip": "192.168.1.50",
  "fw": "1.0.0"
}
```

| Kunci | Tipe | Keterangan |
|---|---|---|
| `ts_ms` | integer | epoch ms bila `time_synced: true`; fallback `millis()` bila `false` |
| `time_synced` | bool | true bila jam sudah sinkron NTP |
| `value` | string | `IDLE`, `RUN`, `FAULT`, atau `ESTOP` |
| `unit` | string | `"state"` |
| `quality` | string | `good`; `fault` bila state `FAULT` |
| `estop` | bool | true bila kontak NC e-stop terbuka (ditekan / kabel putus) |
| `motor_on` | bool | true hanya di state `RUN` |
| `count` | integer | jumlah produk (>= 0) |
| `uptime_s` | integer | detik sejak boot |
| `rssi` | integer | RSSI Wi-Fi (dBm); simulator memakai nilai bervariasi |
| `ip` | string | alamat IP perangkat |
| `fw` | string | versi firmware |

### 3. `pabrik/konveyor1/esp32/telemetry`

Dikirim perangkat tiap 2 detik selama sensor XY-MD02 terbaca.

```json
{"ts_ms":1766400000000,"time_synced":true,"temp_c":27.4,"rh_pct":58.1,"count":12,"quality":"good"}
```

| Kunci | Tipe | Keterangan |
|---|---|---|
| `ts_ms` | integer | epoch ms / fallback `millis()` seperti pada `state` |
| `time_synced` | bool | true bila jam sudah sinkron NTP |
| `temp_c` | float | suhu udara °C (XY-MD02, skala 0,1) |
| `rh_pct` | float | kelembapan relatif %RH (XY-MD02, skala 0,1) |
| `count` | integer | jumlah produk saat ini |
| `quality` | string | `good`; `fault` bila data meragukan |

### 4. `pabrik/konveyor1/esp32/alarm`

Dikirim saat alarm muncul (`active: true`) dan saat pulih (`active: false`). Retained.

```json
{"ts_ms":1766400000000,"time_synced":true,"value":"ESTOP","unit":"alarm","quality":"fault","active":true,"message":"Tombol e-stop ditekan atau kabel putus"}
```

| Kunci | Tipe | Keterangan |
|---|---|---|
| `ts_ms` | integer | epoch ms / fallback `millis()` seperti pada `state` |
| `time_synced` | bool | true bila jam sudah sinkron NTP; alarm aktif dikirim ulang saat MQTT tersambung kembali |
| `value` | string | kode alarm: `ESTOP`, `MODBUS_FAIL`, atau `WDT_RESET` |
| `unit` | string | `"alarm"` |
| `quality` | string | `fault` saat `active: true`, `good` saat `active: false` |
| `active` | bool | true = alarm aktif, false = pulih |
| `message` | string | penjelasan singkat |

Kode alarm:

| `value` | Arti | Pulih dengan |
|---|---|---|
| `ESTOP` | e-stop NC aktif/terbuka | e-stop dilepas lalu `reset` |
| `MODBUS_FAIL` | 3 kali baca XY-MD02 gagal berturut-turut | sensor terbaca lagi (publish `active:false`) |
| `WDT_RESET` | ESP32 reboot karena watchdog | event sekali saat boot (`active:true`) |

### 5. `pabrik/konveyor1/esp32/status`

Teks biasa (bukan JSON), retained. `offline` didaftarkan sebagai LWT saat connect.

```text
online
```

## State machine konveyor

```
            cmd:start                    cmd:stop
  IDLE ───────────────────► RUN ───────────────────► IDLE
   ▲  ▲                      │
   │  │ e-stop dilepas       │ e-stop NC aktif / kabel putus
   │  │ + cmd:reset          ▼
   │  └────────────────── ESTOP  (motor OFF, latch)
   │                         │
   │   sensor OK + cmd:reset │
   │   (sensor rusak → FAULT)│
   │                         ▼
   └────────────────────── FAULT  (motor OFF, setelah 3x baca Modbus gagal)
```

Aturan:

1. Motor hanya ON di state `RUN`.
2. `cmd` value `start` hanya berlaku dari `IDLE` (bukan dari `FAULT`/`ESTOP`).
3. `cmd` value `stop` hanya mengubah `RUN` → `IDLE`.
4. E-stop NC aktif (GPIO membaca HIGH karena kontak terbuka / kabel putus)
   **selalu** memaksa state `ESTOP`, motor OFF, dan di-latch. `start` diabaikan
   sampai e-stop dilepas dan `reset` dikirim.
5. `MODBUS_FAIL`: setelah 3x baca sensor gagal berturut-turut, state menjadi
   `FAULT` dan motor OFF. Pemulihan butuh sensor terbaca lagi lalu `reset`.
6. `reset`: jika state `ESTOP` dan e-stop masih aktif, `count` tidak diubah
   dan state tetap `ESTOP`. Bila tidak, `reset` mengosongkan `count`; bila
   state `FAULT` dan sensor sudah OK → `IDLE`; bila state `ESTOP` dan e-stop
   sudah dilepas → `IDLE` bila sensor OK, atau `FAULT` bila sensor masih rusak;
   bila `RUN` tetap `RUN`; bila `IDLE` tetap `IDLE`.
7. Penghitung produk: tepi turun sensor IR (aktif LOW, debounce ±150 ms) hanya
   dihitung saat state `RUN`. Setiap perubahan `count` memicu publish `state`
   (retained) agar dashboard langsung terbarui.
8. Update OTA (ArduinoOTA ber-password) hanya diizinkan saat Wi-Fi tersambung,
   state `IDLE` atau `ESTOP`, dan motor mati. Alarm yang masih aktif dikirim
   ulang segera setelah MQTT tersambung kembali.
