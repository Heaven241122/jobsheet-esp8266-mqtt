#pragma once

#include <Arduino.h>

namespace modbus {
void begin();
bool read(float& tempC, float& rhPct);
}  // namespace modbus
