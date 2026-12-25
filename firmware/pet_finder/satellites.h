// Runs the L76K satellite receiver on Seeed's GNSS module for XIAO: wakes it, asks it where we
// are, and puts it back to rest.
//
// D0 goes to the module's WAKE_UP. The module wakes by itself when D0 is let go, and rests while D0
// is LOW. The XIAO's D0 pin must be cut so that it does not enter the radio board: that board pulls
// D0 up through 10 kilohms, which would cost 8 mAh a day while D0 is held LOW.
#pragma once
#include <Arduino.h>

#include "nmea.h"

namespace satellites {

constexpr uint8_t PIN_WAKE = D0;  // D6 (to the module's RX) and D7 (from its TX) are Serial1's own pins
constexpr uint32_t KNOWS_SKY_MS = 2 * 3600000UL;  // for so long the paths of the satellites stay useful

inline void rest() {
  Serial1.end();
  digitalWrite(PIN_WAKE, LOW);
  pinMode(PIN_WAKE, OUTPUT);
}

inline void wake() {
  pinMode(PIN_WAKE, INPUT);
  Serial1.begin(9600);
}

// Looks for our position. Takes from 4 seconds to 2 minutes, and leaves the module at rest.
inline Search find(Position& out) {
  static bool found = false;
  static uint32_t foundAt = 0;
  const uint32_t start = millis();
  PositionSearch search(start, found && start - foundAt < KNOWS_SKY_MS);
  NmeaReader reader;
  Search state = Search::kGoOn;
  wake();
  while (state == Search::kGoOn) {
    while (Serial1.available()) {
      if (reader.take(Serial1.read())) search.add(reader.position());
    }
    state = search.look(millis(), reader);
    delay(20);  // the processor sleeps, and at 9600 baud the buffer holds 60 ms
  }
  rest();
  if (state == Search::kFound) {
    out = search.best();
    found = true;
    foundAt = millis();
  }
  return state;
}

}  // namespace satellites
