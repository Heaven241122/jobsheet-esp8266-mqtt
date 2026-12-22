#pragma once

// Kontrak topik: lihat ../TOPICS.md
#define TOPIC_PREFIX "pabrik/konveyor1/esp32"
#define TOPIC_CMD TOPIC_PREFIX "/cmd"
#define TOPIC_STATE TOPIC_PREFIX "/state"
#define TOPIC_TELEMETRY TOPIC_PREFIX "/telemetry"
#define TOPIC_ALARM TOPIC_PREFIX "/alarm"
#define TOPIC_STATUS TOPIC_PREFIX "/status"

// Topik status jembatan PLC CP1E (dipakai perangkat lain / simulator).
#define TOPIC_PLC_STATUS "pabrik/plc1/cp1e/status"
