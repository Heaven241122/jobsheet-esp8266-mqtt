// K02 - Dua pekerjaan berjalan bersamaan tanpa delay().
const uint8_t PIN_LED = LED_BUILTIN;  // umumnya aktif LOW
unsigned long tLed = 0, tLapor = 0;
bool nyala = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
}

void loop() {
  unsigned long kini = millis();
  if (kini - tLed >= 250) {        // pengurangan ini aman saat millis() kembali ke 0
    tLed = kini;
    nyala = !nyala;
    digitalWrite(PIN_LED, nyala ? LOW : HIGH);
  }
  if (kini - tLapor >= 2000) {
    tLapor = kini;
    Serial.printf("Hidup selama %lu detik\n", kini / 1000);
  }
}
