#pragma once

#include <Arduino.h>

enum class ConveyorState : uint8_t { IDLE, RUN, FAULT, ESTOP };

class Conveyor {
 public:
  bool command(const char* action);
  bool setEstop(bool active);
  bool reportSensor(bool ok);
  bool onProduct();

  ConveyorState state() const { return state_; }
  const char* stateName() const;
  bool motorOn() const { return state_ == ConveyorState::RUN; }
  uint32_t count() const { return count_; }
  bool estopActive() const { return estopActive_; }
  bool sensorOk() const { return sensorOk_; }

 private:
  ConveyorState state_ = ConveyorState::IDLE;
  uint32_t count_ = 0;
  bool estopActive_ = false;
  bool sensorOk_ = true;
  uint8_t sensorFailStreak_ = 0;
};
