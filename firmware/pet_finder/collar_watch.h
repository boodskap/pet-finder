// Decides when it is worth switching the satellite receiver on, without any Arduino code, so that
// it can be tested on a computer. The satellite receiver uses far more than everything else, so it
// rests while the pet does.
#pragma once
#include <stdint.h>

constexpr uint8_t MOVES_NEEDED = 5;               // seconds with movement in them: the pet may be elsewhere
constexpr uint32_t TRY_AGAIN_MS = 60 * 60000UL;   // no position yet, and the pet lies still

// How far two readings in a row have to differ, in steps of the accelerometer's wake-up limit, for
// a sensitivity of 1 to 10. One step is 1/64 of its 2 g range.
inline uint8_t wakeSteps(int32_t sensitivity) {
  static const uint8_t steps[10] = {32, 24, 16, 12, 8, 6, 4, 3, 2, 1};
  return steps[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
}

class CollarWatch {
 public:
  // Called about once a second with whether anything moved since the last call.
  void look(bool moved, uint32_t now) {
    if (moved) {
      count(sinceTry_);
      count(sinceFix_);
      count(sinceReport_);
    }
    if (sinceFix_ < MOVES_NEEDED) heldAt_ = now;
  }

  // Whether to switch the satellite receiver on before this report. canFeel is false when the
  // accelerometer does not work: then every report gets a try.
  bool worthTrying(uint32_t now, bool canFeel) const {
    if (!tried_ || !canFeel || sinceTry_ >= MOVES_NEEDED) return true;
    return !(found_ && sinceFix_ < MOVES_NEEDED) && now - lastTry_ >= TRY_AGAIN_MS;
  }

  void tried(uint32_t now, bool found) {
    tried_ = true;
    lastTry_ = now;
    sinceTry_ = 0;
    if (!found) return;
    found_ = true;
    sinceFix_ = 0;
    heldAt_ = foundAt_ = now;
  }

  bool hasPosition() const { return found_; }

  // For how many minutes the last position may have been wrong. 0 while the pet has hardly moved
  // since. Without the accelerometer nobody knows that, so the age counts from the position itself.
  uint32_t positionAgeMin(uint32_t now, bool canFeel) const { return (now - (canFeel ? heldAt_ : foundAt_)) / 60000; }

  bool movedSinceReport() const { return sinceReport_ >= MOVES_NEEDED; }
  void reportArrived() { sinceReport_ = 0; }

 private:
  static void count(uint8_t& n) { if (n < 255) n++; }

  uint8_t sinceTry_ = 0, sinceFix_ = 0, sinceReport_ = 0;
  uint32_t lastTry_ = 0, foundAt_ = 0, heldAt_ = 0;
  bool tried_ = false, found_ = false;
};
