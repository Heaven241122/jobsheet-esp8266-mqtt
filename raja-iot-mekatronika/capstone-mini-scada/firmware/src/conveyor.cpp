#include "conveyor.h"

#include <cstring>

#include "config.h"

const char* Conveyor::stateName() const {
  switch (state_) {
    case ConveyorState::IDLE:
      return "IDLE";
    case ConveyorState::RUN:
      return "RUN";
    case ConveyorState::FAULT:
      return "FAULT";
    case ConveyorState::ESTOP:
      return "ESTOP";
  }
  return "IDLE";
}

bool Conveyor::command(const char* action) {
  if (!action) return false;
  if (strcmp(action, "start") == 0) {
    if (state_ == ConveyorState::IDLE && !estopActive_) {
      state_ = ConveyorState::RUN;
      return true;
    }
    return false;
  }
  if (strcmp(action, "stop") == 0) {
    if (state_ == ConveyorState::RUN) {
      state_ = ConveyorState::IDLE;
      return true;
    }
    return false;
  }
  if (strcmp(action, "reset") == 0) {
    bool estopLatched = (state_ == ConveyorState::ESTOP && estopActive_);
    if (!estopLatched) count_ = 0;
    if (state_ == ConveyorState::FAULT && sensorOk_) {
      state_ = ConveyorState::IDLE;
    } else if (state_ == ConveyorState::ESTOP && !estopActive_) {
      state_ = sensorOk_ ? ConveyorState::IDLE : ConveyorState::FAULT;
    }
    return true;
  }
  return false;
}

bool Conveyor::setEstop(bool active) {
  bool rising = active && !estopActive_;
  estopActive_ = active;
  if (active) state_ = ConveyorState::ESTOP;
  return rising;
}

bool Conveyor::reportSensor(bool ok) {
  if (ok) {
    sensorOk_ = true;
    sensorFailStreak_ = 0;
    return false;
  }
  sensorOk_ = false;
  if (sensorFailStreak_ < 255) sensorFailStreak_++;
  if (sensorFailStreak_ >= MODBUS_MAX_FAILS &&
      (state_ == ConveyorState::IDLE || state_ == ConveyorState::RUN)) {
    state_ = ConveyorState::FAULT;
    return true;
  }
  return false;
}

bool Conveyor::onProduct() {
  if (state_ == ConveyorState::RUN) {
    count_++;
    return true;
  }
  return false;
}
