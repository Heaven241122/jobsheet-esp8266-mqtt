# Jobsheet ESP8266

Kumpulan jobsheet praktikum ESP8266 (NodeMCU) untuk SMK.

| Folder / File | Isi |
|---|---|
| [`Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md`](Jobsheet_ESP8266_MQTT_NodeRED_Tailscale.md) | ESP8266 + DHT11 → MQTT (Mosquitto) → Node-RED Dashboard, diakses lewat VPN Tailscale |
| [`riset-iot-plc-omron/`](riset-iot-plc-omron/) | Riset IoT dengan PLC Omron (CP1E dkk.) bertarget latensi serendah mungkin: [laporan](riset-iot-plc-omron/Laporan_IoT_PLC_Omron_Zero_Latency.md) + catatan diskusi dan percobaan di `_catatan/` |
| [`iot-cp1e-e20-esp32/`](iot-cp1e-e20-esp32/) | IoT untuk PLC **CP1E-E20SDR-A** lewat jembatan I/O ESP32 (optocoupler, MQTT, Node-RED): [jobsheet](iot-cp1e-e20-esp32/JS-IOT-CP1E-jembatan-io.md), skema, ladder, firmware, flow, uji latensi |
| [`ensiklopedia-esp8266/`](ensiklopedia-esp8266/README.md) | Ensiklopedia ESP8266: sejarah, spesifikasi, pinout, periferal, WiFi, daya, tips, pembiasaan 30 hari, troubleshooting, kelebihan/kelemahan, 40 ide proyek, 12 contoh kode, [PDF](ensiklopedia-esp8266/pdf/Ensiklopedia-ESP8266.pdf) |
| [`jobsheet-esp8266-smk/`](jobsheet-esp8266-smk/) | 12 jobsheet (berdasarkan ide proyek Random Nerd Tutorials), lengkap dengan gambar rangkaian dan versi PDF |

## Isi `jobsheet-esp8266-smk/`

| No | Judul | Markdown | PDF |
|---|---|---|---|
| — | Daftar isi | [README.md](jobsheet-esp8266-smk/README.md) | [00-Daftar-Isi.pdf](jobsheet-esp8266-smk/pdf/00-Daftar-Isi.pdf) |
| JS01 | Web Server Kontrol 2 LED | [md](jobsheet-esp8266-smk/JS01-web-server-led.md) | [pdf](jobsheet-esp8266-smk/pdf/JS01-web-server-led.pdf) |
| JS02 | Web Server Suhu & Kelembapan DHT11 | [md](jobsheet-esp8266-smk/JS02-web-server-dht11.md) | [pdf](jobsheet-esp8266-smk/pdf/JS02-web-server-dht11.pdf) |
| JS03 | Teks di OLED SSD1306 | [md](jobsheet-esp8266-smk/JS03-oled-ssd1306.md) | [pdf](jobsheet-esp8266-smk/pdf/JS03-oled-ssd1306.pdf) |
| JS04 | Sensor Gerak Radar RCWL-0516 | [md](jobsheet-esp8266-smk/JS04-sensor-gerak-rcwl0516.md) | [pdf](jobsheet-esp8266-smk/pdf/JS04-sensor-gerak-rcwl0516.pdf) |
| JS05 | Input Digital: Tombol dan LED | [md](jobsheet-esp8266-smk/JS05-tombol-led.md) | [pdf](jobsheet-esp8266-smk/pdf/JS05-tombol-led.pdf) |
| JS06 | Input Analog: Potensiometer pada A0 | [md](jobsheet-esp8266-smk/JS06-potensiometer-adc.md) | [pdf](jobsheet-esp8266-smk/pdf/JS06-potensiometer-adc.pdf) |
| JS07 | PWM: Kecerahan LED lewat Slider Web | [md](jobsheet-esp8266-smk/JS07-pwm-slider-web.md) | [pdf](jobsheet-esp8266-smk/pdf/JS07-pwm-slider-web.pdf) |
| JS08 | Sensor Jarak Ultrasonik HC-SR04 | [md](jobsheet-esp8266-smk/JS08-ultrasonik-hcsr04.md) | [pdf](jobsheet-esp8266-smk/pdf/JS08-ultrasonik-hcsr04.pdf) |
| JS09 | Web Server Suhu DS18B20 | [md](jobsheet-esp8266-smk/JS09-web-server-ds18b20.md) | [pdf](jobsheet-esp8266-smk/pdf/JS09-web-server-ds18b20.pdf) |
| JS10 | Jam Digital NTP di OLED | [md](jobsheet-esp8266-smk/JS10-jam-ntp-oled.md) | [pdf](jobsheet-esp8266-smk/pdf/JS10-jam-ntp-oled.pdf) |
| JS11 | Kontrol LED lewat Bot Telegram | [md](jobsheet-esp8266-smk/JS11-bot-telegram-led.md) | [pdf](jobsheet-esp8266-smk/pdf/JS11-bot-telegram-led.pdf) |
| JS12 | Hemat Daya dengan Deep Sleep | [md](jobsheet-esp8266-smk/JS12-deep-sleep.md) | [pdf](jobsheet-esp8266-smk/pdf/JS12-deep-sleep.pdf) |
