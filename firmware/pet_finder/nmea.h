// Understands what a satellite receiver says (NMEA 0183), and decides when a position is good
// enough or not worth waiting for. No Arduino code, so it can be tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct Position {
  int32_t latitude = 0, longitude = 0;  // in 1/100000 of a degree, about a metre
  uint16_t hdop = 9999;                 // in hundredths. Below 250 is good, and lower is better
};

class NmeaReader {
 public:
  // Takes one character. Returns true when it ends a sentence that says where we are.
  bool take(char c) {
    if (c == '$') {
      length_ = 0;
      inside_ = true;
    } else if (inside_ && (c == '\r' || c == '\n')) {
      inside_ = false;
      line_[length_] = 0;
      return understand();
    } else if (inside_) {
      if (length_ < sizeof(line_) - 1) line_[length_++] = c;
      else inside_ = false;  // too long to be true
    }
    return false;
  }

  const Position& position() const { return position_; }
  bool talks() const { return sentences_ > 0; }  // the module is there and makes sense
  bool hasFix() const { return hasFix_; }        // by its newest word on it

  // How many satellites come in well enough to be of use.
  uint8_t strongSatellites() const {
    uint8_t n = 0;
    for (const uint8_t s : strong_) n += s;
    return n;
  }

 private:
  static constexpr int STRONG_DB = 22;
  static constexpr int MOST_FIELDS = 24;

  static int hex(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }

  // Reads digits with up to `decimals` after the point, as a whole number. -1 if it is no number.
  static int32_t number(const char* text, int decimals) {
    if (*text == 0) return -1;
    int32_t value = 0;
    int after = -1;
    for (; *text; text++) {
      if (*text == '.' && after < 0) {
        after = 0;
        continue;
      }
      if (*text < '0' || *text > '9') return -1;
      if (after >= decimals) continue;  // finer than needed
      if (value > 200000000) return -1;
      value = value * 10 + (*text - '0');
      if (after >= 0) after++;
    }
    for (int i = after < 0 ? 0 : after; i < decimals; i++) value *= 10;
    return value;
  }

  // "1259.12345" with 2 digits of degrees is 12 degrees and 59.12345 minutes.
  static bool angle(const char* text, int degreeDigits, const char* side, char minus, int32_t most, int32_t& out) {
    if (strlen(text) < static_cast<size_t>(degreeDigits) + 2 || side[0] == 0) return false;
    int32_t degrees = 0;
    for (int i = 0; i < degreeDigits; i++) {
      if (text[i] < '0' || text[i] > '9') return false;
      degrees = degrees * 10 + (text[i] - '0');
    }
    const int32_t minutes = number(text + degreeDigits, 5);
    if (minutes < 0 || minutes >= 6000000) return false;
    out = degrees * 100000 + (minutes + 30) / 60;
    if (out > most) return false;
    if (side[0] == minus) out = -out;
    return true;
  }

  bool understand() {
    char* star = strrchr(line_, '*');
    if (!star || strlen(star) != 3 || hex(star[1]) < 0 || hex(star[2]) < 0) return false;
    uint8_t sum = 0;
    for (const char* c = line_; c < star; c++) sum ^= static_cast<uint8_t>(*c);
    if (sum != (hex(star[1]) << 4 | hex(star[2]))) return false;
    *star = 0;
    sentences_++;

    const char* field[MOST_FIELDS];
    int fields = 0;
    for (char* c = line_; c && fields < MOST_FIELDS;) {
      field[fields++] = c;
      c = strchr(c, ',');
      if (c) *c++ = 0;
    }
    if (strlen(field[0]) != 5) return false;
    if (!strcmp(field[0] + 2, "GGA") && fields >= 9) return readPlace(field);
    if (!strcmp(field[0] + 2, "GSV") && fields >= 4) readSatellites(field, fields);
    return false;
  }

  bool readPlace(const char* const* field) {
    Position p;
    const int32_t hdop = number(field[8], 2);
    hasFix_ = number(field[6], 0) > 0 && hdop > 0 && angle(field[2], 2, field[3], 'S', 9000000, p.latitude) && angle(field[4], 3, field[5], 'W', 18000000, p.longitude);
    if (!hasFix_) return false;
    p.hdop = hdop > 9999 ? 9999 : hdop;
    position_ = p;
    return true;
  }

  // The satellites of one system come in several sentences: number 1 starts over.
  void readSatellites(const char* const* field, int fields) {
    const int system = field[0][1] == 'P' ? 0 : field[0][1] == 'L' ? 1 : 2;  // GP, GL, and GB or BD
    if (number(field[2], 0) == 1) strong_[system] = 0;
    for (int i = 7; i < fields; i += 4) {
      if (number(field[i], 0) >= STRONG_DB) strong_[system]++;
    }
  }

  char line_[100];
  size_t length_ = 0;
  bool inside_ = false, hasFix_ = false;
  uint32_t sentences_ = 0;
  uint8_t strong_[3] = {};
  Position position_;
};

enum class Search { kGoOn, kFound, kNoSky, kSilent };

// One search for a position, from switching the satellite receiver on to switching it off.
class PositionSearch {
 public:
  // fresh: the receiver was used within the last hours, so it still knows where the satellites are.
  PositionSearch(uint32_t now, bool fresh) : start_(now), noSkyMs_(fresh ? 20000 : 40000), mostMs_(fresh ? 60000 : 120000) {}

  // A new position came in.
  void add(const Position& p) {
    if (p.hdop > WORST_HDOP) return;
    if (!any_ || p.hdop <= best_.hdop) best_ = p;
    any_ = true;
    if (p.hdop <= GOOD_HDOP) good_++;
  }

  Search look(uint32_t now, const NmeaReader& reader) const {
    const uint32_t spent = now - start_;
    if (good_ >= GOOD_NEEDED) return Search::kFound;
    if (spent >= SILENT_MS && !reader.talks()) return Search::kSilent;
    if (spent >= mostMs_) return any_ ? Search::kFound : Search::kNoSky;
    // Indoors hardly any satellite comes in, and waiting longer would only empty the battery.
    if (spent >= noSkyMs_ && !any_ && reader.strongSatellites() < 3) return Search::kNoSky;
    return Search::kGoOn;
  }

  const Position& best() const { return best_; }

 private:
  static constexpr uint16_t GOOD_HDOP = 250, WORST_HDOP = 600;
  static constexpr uint8_t GOOD_NEEDED = 4;  // the first positions after waking are the worst ones
  static constexpr uint32_t SILENT_MS = 5000;

  uint32_t start_, noSkyMs_, mostMs_;
  Position best_;
  bool any_ = false;
  uint8_t good_ = 0;
};
