// Feels how much something shakes, with the accelerometer (LSM6DS3TR-C) that is built into the
// Seeed XIAO nRF52840 Sense. No wiring is needed. The chip gets power only while it measures.
// It knows nothing about washing machines, so other products can copy this file as it is.
#pragma once
#include <Arduino.h>
#include <Wire.h>

#include "shake_math.h"

namespace vibration {

constexpr uint8_t ADDRESS = 0x6A;
constexpr uint8_t WHO_AM_I = 0x0F, CTRL1_XL = 0x10, CTRL3_C = 0x12, STATUS = 0x1E, OUT_X = 0x28;  // its registers
constexpr uint8_t ITS_NAME = 0x6A;           // what WHO_AM_I answers
constexpr float MG_PER_STEP = 0.122f;        // in the range of 4 g
constexpr int SAMPLES = 100;                 // at 104 a second, so about a second
constexpr int SAMPLES_TO_SKIP = 4;           // the first ones after it is switched on are not right yet
const uint32_t POWER_PIN = g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER];
const uint32_t SDA_PIN = g_ADigitalPinMap[PIN_WIRE1_SDA], SCL_PIN = g_ADigitalPinMap[PIN_WIRE1_SCL];

inline bool writeRegister(uint8_t name, uint8_t value) {
  Wire1.beginTransmission(ADDRESS);
  Wire1.write(name);
  Wire1.write(value);
  return Wire1.endTransmission() == 0;
}

inline bool readRegisters(uint8_t first, uint8_t* data, uint8_t count) {
  Wire1.beginTransmission(ADDRESS);
  Wire1.write(first);
  if (Wire1.endTransmission(false) != 0 || Wire1.requestFrom(ADDRESS, count) != count) return false;
  for (uint8_t i = 0; i < count; i++) data[i] = Wire1.read();
  return true;
}

inline void powerOff() {
  Wire1.end();
  // Nothing may feed the chip through its data lines while it is off.
  nrf_gpio_cfg_default(SDA_PIN);
  nrf_gpio_cfg_default(SCL_PIN);
  nrf_gpio_pin_clear(POWER_PIN);
}

inline bool powerOn() {
  // The pin feeds the chip directly, so it needs its strong setting.
  nrf_gpio_cfg(POWER_PIN, NRF_GPIO_PIN_DIR_OUTPUT, NRF_GPIO_PIN_INPUT_DISCONNECT, NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_H0H1, NRF_GPIO_PIN_NOSENSE);
  nrf_gpio_pin_set(POWER_PIN);
  delay(25);  // it needs 15 ms to start
  Wire1.begin();
  Wire1.setClock(400000);
  uint8_t name = 0;
  return readRegisters(WHO_AM_I, &name, 1) && name == ITS_NAME &&
         writeRegister(CTRL3_C, 0x44) &&  // whole samples only, and read several registers in a row
         writeRegister(CTRL1_XL, 0x48);   // 104 samples a second, up to 4 g
}

// Measures for a second. Returns how much it shakes, in thousandths of g, or -1 if the chip does
// not answer. Standing still gives about 1. The direction it is mounted in does not matter.
inline float measure() {
  ShakeMeter meter;
  bool good = powerOn();
  int seen = 0;
  for (int tries = 0; good && seen < SAMPLES + SAMPLES_TO_SKIP && tries < 2 * SAMPLES; tries++) {
    delay(9);
    uint8_t status = 0, raw[6];
    good = readRegisters(STATUS, &status, 1);
    if (!good || !(status & 1)) continue;
    good = readRegisters(OUT_X, raw, sizeof(raw));
    if (good && ++seen > SAMPLES_TO_SKIP) {
      meter.add(static_cast<int16_t>(raw[0] | raw[1] << 8), static_cast<int16_t>(raw[2] | raw[3] << 8), static_cast<int16_t>(raw[4] | raw[5] << 8));
    }
  }
  powerOff();
  return good && meter.count() >= SAMPLES / 2 ? meter.steps() * MG_PER_STEP : -1;
}

}  // namespace vibration
