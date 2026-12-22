#include <Arduino.h>
#include <ArduinoJson.h>
#include <esp_system.h>
#include <math.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#include "config.h"
#include "conveyor.h"
#include "modbus_sensor.h"
#include "ota.h"
#include "safety.h"
#include "topics.h"
#include "wifi_mqtt.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Salin firmware/include/secrets.example.h menjadi firmware/include/secrets.h lalu isi kredensial"
#endif

namespace {

WifiMqtt net;
Conveyor conveyor;

bool estopAlarmActive = false;
bool modbusAlarmActive = false;
bool pendingWdtReset = false;

unsigned long lastStateMs = 0;
unsigned long lastSensorPollMs = 0;
unsigned long lastIrTriggerMs = 0;
bool irPrevActive = false;

void applyRelay() {
  digitalWrite(PIN_RELAY, conveyor.motorOn() ? RELAY_ON_LEVEL : !RELAY_ON_LEVEL);
}

uint64_t nowEpochMs(bool& synced) {
  time_t sec = time(nullptr);
  if (sec > 1700000000) {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    synced = true;
    return static_cast<uint64_t>(tv.tv_sec) * 1000ULL + static_cast<uint64_t>(tv.tv_usec) / 1000ULL;
  }
  synced = false;
  return static_cast<uint64_t>(millis());
}

void addTimeFields(JsonDocument& doc) {
  bool synced = false;
  doc["ts_ms"] = nowEpochMs(synced);
  doc["time_synced"] = synced;
}

void publishState() {
  JsonDocument doc;
  addTimeFields(doc);
  doc["value"] = conveyor.stateName();
  doc["unit"] = "state";
  doc["quality"] = conveyor.state() == ConveyorState::FAULT ? "fault" : "good";
  doc["estop"] = conveyor.estopActive();
  doc["motor_on"] = conveyor.motorOn();
  doc["count"] = conveyor.count();
  doc["uptime_s"] = millis() / 1000;
  doc["rssi"] = net.rssi();
  doc["ip"] = net.ip();
  doc["fw"] = FW_VERSION;

  String out;
  serializeJson(doc, out);
  net.publish(TOPIC_STATE, out, true);
  lastStateMs = millis();
}

void publishTelemetry(float tempC, float rhPct) {
  JsonDocument doc;
  addTimeFields(doc);
  doc["temp_c"] = roundf(tempC * 10.0f) / 10.0f;
  doc["rh_pct"] = roundf(rhPct * 10.0f) / 10.0f;
  doc["count"] = conveyor.count();
  doc["quality"] = "good";

  String out;
  serializeJson(doc, out);
  net.publish(TOPIC_TELEMETRY, out, false);
}

void publishAlarm(const char* code, bool active, const char* message) {
  JsonDocument doc;
  addTimeFields(doc);
  doc["value"] = code;
  doc["unit"] = "alarm";
  doc["quality"] = active ? "fault" : "good";
  doc["active"] = active;
  doc["message"] = message;

  String out;
  serializeJson(doc, out);
  net.publish(TOPIC_ALARM, out, true);
}

void onCommand(const String& raw) {
  JsonDocument doc;
  if (deserializeJson(doc, raw) != DeserializationError::Ok) return;
  const char* action = doc["value"];
  if (!action) action = doc["action"];
  if (!action) return;
  if (!conveyor.command(action)) return;

  if (strcmp(action, "reset") == 0 && estopAlarmActive && conveyor.state() != ConveyorState::ESTOP) {
    estopAlarmActive = false;
    publishAlarm("ESTOP", false, "E-stop dilepas dan direset");
  }
  applyRelay();
  publishState();
}

void onMqttConnected() {
  if (pendingWdtReset) {
    pendingWdtReset = false;
    publishAlarm("WDT_RESET", true, "ESP32 restart karena watchdog");
  }
  if (estopAlarmActive) {
    publishAlarm("ESTOP", true, "Tombol e-stop ditekan atau kabel putus");
  }
  if (modbusAlarmActive) {
    publishAlarm("MODBUS_FAIL", true, "Sensor XY-MD02 gagal dibaca 3x berturut-turut");
  }
  publishState();
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(50);

  // Motor OFF lebih dulu sebelum apa pun (fail-safe).
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, RELAY_ON_LEVEL ? LOW : HIGH);
  pinMode(PIN_IR, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  safety::begin();
  safety::watchdogBegin();

  esp_reset_reason_t reason = esp_reset_reason();
  if (reason == ESP_RST_TASK_WDT || reason == ESP_RST_INT_WDT || reason == ESP_RST_WDT) {
    pendingWdtReset = true;
  }

  if (safety::estopActive()) {
    conveyor.setEstop(true);
    estopAlarmActive = true;
  }

  modbus::begin();
  ota::begin();
  net.begin(onCommand, onMqttConnected);

  lastSensorPollMs = millis();
  applyRelay();
}

void loop() {
  unsigned long now = millis();

  // 1. E-stop NC selalu dicek setiap iterasi (fail-safe).
  bool estopNow = safety::estopActive();
  bool prevEstop = conveyor.estopActive();
  bool estopRising = conveyor.setEstop(estopNow);
  if (estopRising) {
    estopAlarmActive = true;
    publishAlarm("ESTOP", true, "Tombol e-stop ditekan atau kabel putus");
  }
  if (estopNow != prevEstop) {
    applyRelay();
    publishState();
  }

  // 2. Jaringan/MQTT (reconnect backoff) + OTA hanya saat Wi-Fi aktif dan motor mati.
  net.loop();
  bool otaAllowed = net.wifiConnected() &&
                    (conveyor.state() == ConveyorState::IDLE || conveyor.state() == ConveyorState::ESTOP) &&
                    !conveyor.motorOn();
  ota::handle(otaAllowed);

  // 3. Poll Modbus XY-MD02 setiap 2 detik.
  if (now - lastSensorPollMs >= SENSOR_POLL_MS) {
    lastSensorPollMs = now;
    float tempC = 0.0f;
    float rhPct = 0.0f;
    bool ok = modbus::read(tempC, rhPct);
    ConveyorState before = conveyor.state();
    bool enteredFault = conveyor.reportSensor(ok);
    if (enteredFault) {
      modbusAlarmActive = true;
      publishAlarm("MODBUS_FAIL", true, "Sensor XY-MD02 gagal dibaca 3x berturut-turut");
    } else if (ok && modbusAlarmActive) {
      modbusAlarmActive = false;
      publishAlarm("MODBUS_FAIL", false, "Sensor XY-MD02 terbaca kembali");
    }
    if (ok) publishTelemetry(tempC, rhPct);
    if (conveyor.state() != before) {
      applyRelay();
      publishState();
    }
  }

  // 4. Sensor IR benda (aktif LOW, debounce 150 ms) hanya dihitung saat RUN.
  bool irActive = digitalRead(PIN_IR) == IR_ACTIVE_LEVEL;
  if (irActive && !irPrevActive && (now - lastIrTriggerMs >= IR_DEBOUNCE_MS)) {
    lastIrTriggerMs = now;
    if (conveyor.onProduct()) publishState();
  }
  irPrevActive = irActive;

  // 5. Publish state berkala 1 Hz.
  if (now - lastStateMs >= STATE_PUBLISH_MS) {
    publishState();
  }

  // 6. Indikator LED.
  if (conveyor.state() == ConveyorState::RUN) {
    digitalWrite(PIN_LED, HIGH);
  } else if (conveyor.state() == ConveyorState::ESTOP) {
    digitalWrite(PIN_LED, ((now / 150) % 2) ? HIGH : LOW);
  } else if (conveyor.state() == ConveyorState::FAULT) {
    digitalWrite(PIN_LED, ((now / 500) % 2) ? HIGH : LOW);
  } else {
    digitalWrite(PIN_LED, LOW);
  }

  // 7. Feed watchdog hanya jika satu iterasi loop selesai normal.
  safety::watchdogFeed();
}
