/*
  Jembatan I/O IoT untuk PLC Omron CP1E-E20SDR-A
  ------------------------------------------------
  CP1E-E20SDR-A tidak punya port serial maupun Ethernet, jadi ESP32 berkomunikasi
  dengan PLC lewat terminal I/O yang diisolasi optocoupler PC817:

    ESP32 GPIO26 (kanal A) --opto--> input PLC 0.04   (loopback uji latensi)
    ESP32 GPIO27 (kanal B) --opto--> input PLC 0.05   (perintah lampu dari IoT)
    output PLC 100.03 --opto--> ESP32 GPIO32 (kanal A, aktif LOW)
    output PLC 100.04 --opto--> ESP32 GPIO33 (kanal B, aktif LOW)

  MQTT (broker lokal, mis. Mosquitto):
    cp1e/perintah/a , cp1e/perintah/b   payload "1"/"0"  -> GPIO26/27
    cp1e/status/a   , cp1e/status/b     payload "1"/"0"  <- output PLC (saat berubah + sinkron tiap 5 s)
    cp1e/uji/mulai                      payload jumlah sampel (default 100, maks 500)
    cp1e/uji/hasil                      JSON statistik uji latensi lokal kanal A
    cp1e/esp32/online                   "1" saat tersambung, "0" (LWT) saat putus

  Board : ESP32 Dev Module (WAJIB ESP32 klasik / DevKit V1; bukan C3/S2/S3 karena ISR membaca register GPIO_IN1)
  Library: PubSubClient (Nick O'Leary)
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include "soc/soc.h"
#include "soc/gpio_reg.h"   // membaca register GPIO langsung di dalam ISR

// ======== GANTI SESUAI JARINGAN ========
const char* WIFI_SSID = "NAMA_WIFI";
const char* WIFI_PASS = "PASSWORD_WIFI";
const char* MQTT_HOST = "192.168.1.10";   // IP komputer/STB yang menjalankan Mosquitto
const uint16_t MQTT_PORT = 1883;
// =======================================

// Pin (hindari pin strapping 0, 2, 5, 12, 15)
const int PIN_OUT_A = 26;   // ke LED optocoupler -> input PLC 0.04
const int PIN_OUT_B = 27;   // ke LED optocoupler -> input PLC 0.05
const int PIN_IN_A  = 32;   // dari transistor optocoupler <- output PLC 100.03 (LOW = PLC ON)
const int PIN_IN_B  = 33;   // dari transistor optocoupler <- output PLC 100.04 (LOW = PLC ON)

const uint32_t JEDA_SINKRON_MS = 5000;   // kirim ulang semua status tiap 5 detik
const uint32_t KUNCI_PANTUL_MS = 5;      // abaikan pantulan kontak relay selama 5 ms
const uint32_t TIMEOUT_SAMPEL_MS = 200;  // batas tunggu satu sampel uji
const int MAKS_SAMPEL = 500;

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ---------- variabel yang diubah ISR ----------
volatile bool adaTepiA = false;
volatile bool adaTepiB = false;
volatile bool ujiSiaga = false;          // true = ISR sedang menunggu tepi pertama untuk uji
volatile uint32_t ujiLevelTarget = 0;    // level GPIO32 yang ditunggu (0 = LOW, 1 = HIGH)
volatile uint32_t ujiWaktuTepi = 0;      // micros() saat tepi pertama terdeteksi

// ---------- status yang sudah dikirim ----------
bool statusA = false, statusB = false;   // true = output PLC ON
bool kunciA = false, kunciB = false;
uint32_t tKunciA = 0, tKunciB = 0;
bool ujiBerjalan = false;
int ujiDiminta = 0;                      // >0 = ada permintaan uji dari MQTT
uint32_t tSinkronTerakhir = 0;
uint32_t tCobaMqtt = 0;

float sampelOn[MAKS_SAMPEL];
float sampelOff[MAKS_SAMPEL];

// GPIO32 dan GPIO33 ada di register GPIO_IN1 (bit 0 dan bit 1)
static inline uint32_t IRAM_ATTR levelPin3x(int pin) {
  return (REG_READ(GPIO_IN1_REG) >> (pin - 32)) & 1;
}

void IRAM_ATTR isrA() {
  uint32_t t = micros();
  if (ujiSiaga && levelPin3x(PIN_IN_A) == ujiLevelTarget) {
    ujiWaktuTepi = t;     // hanya tepi PERTAMA yang dicatat; pantulan berikutnya diabaikan
    ujiSiaga = false;
  }
  adaTepiA = true;
}

void IRAM_ATTR isrB() {
  adaTepiB = true;
}

// ---------- MQTT ----------
void kirimStatus(char kanal, bool nyala) {
  char topik[20];
  snprintf(topik, sizeof(topik), "cp1e/status/%c", kanal);
  mqtt.publish(topik, nyala ? "1" : "0");   // QoS 0: telemetri cepat
}

void saatPesanMasuk(char* topik, byte* isi, unsigned int panjang) {
  String t(topik);
  String p;
  for (unsigned int i = 0; i < panjang; i++) p += (char)isi[i];
  p.trim();

  if (t == "cp1e/perintah/a") {
    if (ujiBerjalan) return;                 // kanal A sedang dipakai uji latensi
    digitalWrite(PIN_OUT_A, p == "1" ? HIGH : LOW);
  } else if (t == "cp1e/perintah/b") {
    digitalWrite(PIN_OUT_B, p == "1" ? HIGH : LOW);
  } else if (t == "cp1e/uji/mulai") {
    if (ujiBerjalan) return;
    int n = p.toInt();
    if (n <= 0) n = 100;
    if (n > MAKS_SAMPEL) n = MAKS_SAMPEL;
    ujiDiminta = n;   // uji dijalankan dari loop(), bukan di dalam callback MQTT
  }
}

void sambungMqtt() {
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - tCobaMqtt < 2000) return;   // coba ulang tiap 2 detik tanpa memblok
  tCobaMqtt = millis();

  String id = "esp32-cp1e-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  // LWT: broker mengirim "0" (retain) bila ESP32 putus mendadak
  if (mqtt.connect(id.c_str(), "cp1e/esp32/online", 1, true, "0")) {
    espClient.setNoDelay(true);              // matikan algoritma Nagle (hindari jeda ±40 ms)
    mqtt.publish("cp1e/esp32/online", "1", true);
    mqtt.subscribe("cp1e/perintah/a", 1);    // perintah memakai QoS 1
    mqtt.subscribe("cp1e/perintah/b", 1);
    mqtt.subscribe("cp1e/uji/mulai", 1);
    kirimStatus('a', statusA);
    kirimStatus('b', statusB);
    Serial.println("MQTT tersambung.");
  } else {
    Serial.printf("MQTT gagal, kode %d\n", mqtt.state());
  }
}

// ---------- pembacaan status dengan penahan pantulan ----------
void periksaKanal(char kanal, int pin, volatile bool& adaTepi, bool& status, bool& kunci, uint32_t& tKunci) {
  if (adaTepi) {
    adaTepi = false;
    bool sekarang = (digitalRead(pin) == LOW);   // LOW = output PLC ON
    if (!kunci && sekarang != status) {
      status = sekarang;
      if (!(ujiBerjalan && kanal == 'a')) kirimStatus(kanal, status);   // kirim secepatnya
      kunci = true;
      tKunci = millis();
    }
  }
  if (kunci && millis() - tKunci >= KUNCI_PANTUL_MS) {
    kunci = false;
    bool sekarang = (digitalRead(pin) == LOW);
    if (sekarang != status) {                    // koreksi bila tepi tadi hanya pantulan
      status = sekarang;
      if (!(ujiBerjalan && kanal == 'a')) kirimStatus(kanal, status);
    }
  }
}

// ---------- uji latensi lokal: ESP32 -> PLC -> relay -> ESP32 ----------
void tungguMs(uint32_t ms) {
  uint32_t mulai = millis();
  while (millis() - mulai < ms) {
    sambungMqtt();   // sambung ulang bila MQTT putus di tengah uji
    mqtt.loop();     // jaga koneksi MQTT tetap hidup selama uji
    periksaKanal('b', PIN_IN_B, adaTepiB, statusB, kunciB, tKunciB);   // status B (lampu/STOP) tetap terkirim
    delay(1);
  }
}

// Satu sampel: ubah GPIO26 lalu tunggu tepi pertama di GPIO32. Mengembalikan ms, atau -1 bila timeout.
float ukurSatu(bool nyalakan) {
  ujiLevelTarget = nyalakan ? 0 : 1;   // relay ON -> opto ON -> GPIO32 LOW
  if ((uint32_t)digitalRead(PIN_IN_A) == ujiLevelTarget) {
    return -1;   // keadaan awal sudah sama dengan target: sampel tidak sah, hitung sebagai timeout
  }
  uint32_t t0 = micros();   // t0 dicatat SEBELUM ISR boleh mencatat tepi, jadi ujiWaktuTepi >= t0
  ujiSiaga = true;
  digitalWrite(PIN_OUT_A, nyalakan ? HIGH : LOW);
  uint32_t mulai = millis();
  while (ujiSiaga && millis() - mulai < TIMEOUT_SAMPEL_MS) {
    yield();   // tunggu tanpa mqtt.loop agar waktu tepi tidak tertunda
  }
  if (ujiSiaga) {          // tidak ada tepi sampai batas waktu
    ujiSiaga = false;
    return -1;
  }
  return (ujiWaktuTepi - t0) / 1000.0f;
}

void urutkan(float* a, int n) {   // insertion sort, cukup untuk <= 500 data
  for (int i = 1; i < n; i++) {
    float x = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; j--; }
    a[j + 1] = x;
  }
}

float persentil(float* a, int n, float p) {
  if (n == 0) return -1;
  int idx = (int)(p * (n - 1) + 0.5f);
  return a[idx];
}

void jalankanUji(int n) {
  ujiBerjalan = true;
  int nOn = 0, nOff = 0, timeout = 0;
  Serial.printf("Uji latensi kanal A: %d sampel...\n", n);

  digitalWrite(PIN_OUT_A, LOW);
  tungguMs(300);

  for (int i = 0; i < n; i++) {
    float on = ukurSatu(true);
    if (on < 0) timeout++; else sampelOn[nOn++] = on;
    tungguMs(random(100, 301));        // jeda acak 100–300 ms agar tidak "sinkron" dengan scan PLC

    float off = ukurSatu(false);
    if (off < 0) timeout++; else sampelOff[nOff++] = off;
    tungguMs(random(100, 301));
  }

  urutkan(sampelOn, nOn);
  urutkan(sampelOff, nOff);

  char json[400];
  snprintf(json, sizeof(json),
    "{\"n\":%d,\"timeout\":%d,"
    "\"on_min\":%.2f,\"on_median\":%.2f,\"on_p95\":%.2f,\"on_maks\":%.2f,"
    "\"off_min\":%.2f,\"off_median\":%.2f,\"off_p95\":%.2f,\"off_maks\":%.2f}",
    n, timeout,
    nOn ? sampelOn[0] : -1, persentil(sampelOn, nOn, 0.5f), persentil(sampelOn, nOn, 0.95f), nOn ? sampelOn[nOn - 1] : -1,
    nOff ? sampelOff[0] : -1, persentil(sampelOff, nOff, 0.5f), persentil(sampelOff, nOff, 0.95f), nOff ? sampelOff[nOff - 1] : -1);

  Serial.println(json);
  mqtt.publish("cp1e/uji/hasil", json);

  digitalWrite(PIN_OUT_A, LOW);
  tungguMs(50);          // biarkan relay stabil OFF
  adaTepiA = false;      // buang sisa tepi dari uji
  kunciA = false;
  ujiBerjalan = false;
  statusA = (digitalRead(PIN_IN_A) == LOW);
  kirimStatus('a', statusA);
}

// ---------- setup & loop ----------
void setup() {
  Serial.begin(115200);
  delay(500);

  digitalWrite(PIN_OUT_A, LOW);   // input PLC OFF saat awal (diset sebelum pinMode agar tidak ada kedip)
  digitalWrite(PIN_OUT_B, LOW);
  pinMode(PIN_OUT_A, OUTPUT);
  pinMode(PIN_OUT_B, OUTPUT);
  pinMode(PIN_IN_A, INPUT_PULLUP);   // tetap pasang pull-up luar 10 kΩ agar tepi cepat
  pinMode(PIN_IN_B, INPUT_PULLUP);

  statusA = (digitalRead(PIN_IN_A) == LOW);
  statusB = (digitalRead(PIN_IN_B) == LOW);
  attachInterrupt(digitalPinToInterrupt(PIN_IN_A), isrA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_IN_B), isrB, CHANGE);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);           // matikan modem sleep: sangat berpengaruh pada latensi WiFi
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan WiFi");
  int coba = 0;
  while (WiFi.status() != WL_CONNECTED && coba < 40) {
    delay(500);
    Serial.print(".");
    coba++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi tersambung, IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi belum tersambung; akan dicoba ulang otomatis.");
  }

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(saatPesanMasuk);
  mqtt.setBufferSize(512);         // cukup untuk JSON hasil uji
  mqtt.setKeepAlive(15);
  randomSeed(esp_random());
}

void loop() {
  sambungMqtt();
  mqtt.loop();

  periksaKanal('a', PIN_IN_A, adaTepiA, statusA, kunciA, tKunciA);
  periksaKanal('b', PIN_IN_B, adaTepiB, statusB, kunciB, tKunciB);

  if (ujiDiminta > 0) {
    int n = ujiDiminta;
    ujiDiminta = 0;
    jalankanUji(n);
  }

  if (millis() - tSinkronTerakhir >= JEDA_SINKRON_MS) {   // sinkronisasi berkala
    tSinkronTerakhir = millis();
    if (mqtt.connected()) {
      kirimStatus('a', statusA);
      kirimStatus('b', statusB);
    }
  }
}
