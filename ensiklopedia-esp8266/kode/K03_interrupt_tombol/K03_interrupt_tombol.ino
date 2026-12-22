// K03 - Tombol di D5 (GPIO14) ke GND memakai interrupt + debounce.
const uint8_t PIN_TOMBOL = D5;
volatile uint32_t jumlah = 0;
volatile uint32_t tTerakhir = 0;

// ISR wajib IRAM_ATTR dan harus singkat: tanpa delay, Serial, atau String.
void IRAM_ATTR saatDitekan() {
  uint32_t kini = millis();
  if (kini - tTerakhir > 200) {
    jumlah = jumlah + 1;
    tTerakhir = kini;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TOMBOL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_TOMBOL), saatDitekan, FALLING);
}

void loop() {
  static uint32_t lama = 0;
  uint32_t baru = jumlah;
  if (baru != lama) {
    lama = baru;
    Serial.printf("Tombol ditekan %u kali\n", baru);
  }
}
