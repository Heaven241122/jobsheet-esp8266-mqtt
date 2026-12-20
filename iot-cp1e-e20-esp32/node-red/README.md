# Flow Node-RED Jembatan CP1E

## Cara import

1. Jalankan Node-RED dan Mosquitto pada komputer yang sama. Flow memakai broker `127.0.0.1:1883` tanpa client ID.
2. Buka menu **Manage palette → Install**, lalu pasang **node-red-dashboard**. Node MQTT, Function, dan context merupakan bawaan Node-RED.
3. Buka menu **Import → Clipboard**, pilih `flow-cp1e.json`, lalu klik **Import** dan **Deploy**.
4. Buka dashboard di `http://localhost:1880/ui`. Ganti `localhost` dengan alamat Node-RED bila diakses dari perangkat lain.

## Topik MQTT

| Topik | Arah Node-RED | Payload |
|---|---|---|
| `cp1e/perintah/a` | Publish, QoS 1 | `1` / `0` |
| `cp1e/perintah/b` | Publish, QoS 1 | `1` / `0` |
| `cp1e/status/a` | Subscribe | `1` / `0` |
| `cp1e/status/b` | Subscribe | `1` / `0` |
| `cp1e/esp32/online` | Subscribe | `1` = online, `0` = offline (LWT) |
| `cp1e/uji/mulai` | Publish | `100` untuk uji lokal 100 sampel |
| `cp1e/uji/hasil` | Subscribe | JSON statistik ON/OFF dan timeout dalam ms |

Tombol **Uji end-to-end 20 siklus** diawali dengan perintah A=`0` dan jeda 300 ms. Waktu ON/OFF diukur dari publish perintah sampai status A yang sesuai diterima. Setelah status ON diterima, flow menunggu 200 ms sebelum mengirim OFF; jeda ini tidak dihitung sebagai latensi OFF. Setiap langkah ON/OFF memiliki timeout 2 detik, dengan jeda 300 ms antarsiklus. Sampel dan keadaan pengujian disimpan di flow context `ujiE2E`; hasil min/median/p95/maks ON dan OFF ditampilkan di dashboard.
