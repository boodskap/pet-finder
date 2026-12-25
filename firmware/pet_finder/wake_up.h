// Lets the accelerometer (LSM6DS3TR-C) on the Seeed XIAO nRF52840 Sense feel movements by itself
// while the processor sleeps. It holds its INT1 line high after a movement until it is asked, so
// nothing is missed between two looks. It uses the register functions of vibration.h, but keeps
// the chip switched on: do not call vibration::measure() in the same product, which turns it off.
#pragma once
#include "vibration.h"

namespace wakeup {

constexpr uint8_t CTRL6_C = 0x15, WAKE_UP_SRC = 0x1B, TAP_CFG = 0x58, WAKE_UP_THS = 0x5B, WAKE_UP_DUR = 0x5C, MD1_CFG = 0x5E;
constexpr uint8_t LATCHED = 0x81;  // TAP_CFG: interrupts on, compare each reading with the one before, hold INT1

// Starts it, or sets it again. steps: the limit, 1 to 63 times 31 thousandths of g.
// Returns false if the chip does not answer.
inline bool start(uint8_t steps) {
  pinMode(PIN_LSM6DS3TR_C_INT1, INPUT);
  uint8_t old = 0;
  const bool good = vibration::powerOn() &&
                    vibration::writeRegister(CTRL6_C, 0x10) &&               // low-power mode
                    vibration::writeRegister(vibration::CTRL1_XL, 0x30) &&   // 52 readings a second, up to 2 g
                    vibration::writeRegister(WAKE_UP_DUR, 0) &&              // one reading is enough
                    vibration::writeRegister(WAKE_UP_THS, steps & 0x3F) &&
                    vibration::writeRegister(MD1_CFG, 0x20) &&               // movements go to INT1
                    vibration::writeRegister(TAP_CFG, LATCHED);
  delay(100);  // the first readings after a change are not right yet
  const bool cleared = good && vibration::readRegisters(WAKE_UP_SRC, &old, 1);
  Wire1.end();  // the chip goes on by itself
  if (!cleared) vibration::powerOff();
  return cleared;
}

// Whether something moved since the last call. Sets good to false if the chip does not answer.
inline bool moved(bool& good) {
  good = true;
  if (digitalRead(PIN_LSM6DS3TR_C_INT1) == LOW) return false;
  uint8_t source = 0;
  Wire1.begin();
  Wire1.setClock(400000);
  good = vibration::readRegisters(WAKE_UP_SRC, &source, 1);  // this also lets INT1 go
  Wire1.end();
  return good && (source & 0x08);
}

// Whether the chip is there and still has its settings.
inline bool healthy(uint8_t steps) {
  uint8_t name = 0, latched = 0, limit = 0;
  Wire1.begin();
  Wire1.setClock(400000);
  const bool good = vibration::readRegisters(vibration::WHO_AM_I, &name, 1) && name == vibration::ITS_NAME &&
                    vibration::readRegisters(TAP_CFG, &latched, 1) && latched == LATCHED &&
                    vibration::readRegisters(WAKE_UP_THS, &limit, 1) && (limit & 0x3F) == steps;
  Wire1.end();
  return good;
}

}  // namespace wakeup
