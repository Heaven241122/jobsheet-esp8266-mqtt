#pragma once

namespace safety {
void begin();
bool estopActive();
void watchdogBegin();
void watchdogFeed();
}  // namespace safety
