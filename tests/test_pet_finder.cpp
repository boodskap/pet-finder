// Checks the satellite sentences and the decisions of the collar on a computer.
#include <cstdio>
#include <cstdlib>
#include <string>

#include "../firmware/pet_finder/collar_watch.h"
#include "../firmware/pet_finder/nmea.h"

#define CHECK(x) do { if (!(x)) { printf("line %d failed: %s\n", __LINE__, #x); exit(1); } } while (0)

static std::string sentence(const std::string& body) {
  unsigned sum = 0;
  for (char c : body) sum ^= static_cast<unsigned char>(c);
  char end[8];
  snprintf(end, sizeof(end), "*%02X\r\n", sum);
  return "$" + body + end;
}
static int feed(NmeaReader& r, const std::string& text) {
  int n = 0;
  for (char c : text) n += r.take(c);
  return n;
}
static std::string gga(const char* lat, const char* ns, const char* lon, const char* ew, const char* quality = "1", const char* hdop = "1.10") {
  return sentence(std::string("GNGGA,081530.000,") + lat + "," + ns + "," + lon + "," + ew + "," + quality + ",08," + hdop + ",12.3,M,-86.1,M,,");
}
static const std::string STRONG = sentence("GPGSV,1,1,04,01,40,083,46,02,17,308,41,12,07,344,39,14,22,228,45");
static const std::string WEAK = sentence("GPGSV,1,1,04,01,40,083,,02,17,308,12,12,07,344,,14,22,228,30");

static void testSentences() {
  NmeaReader r;
  CHECK(!r.talks());
  CHECK(feed(r, gga("1304.96200", "N", "08016.24200", "E")) == 1);
  CHECK(r.talks() && r.hasFix());
  CHECK(r.position().latitude == 1308270 && r.position().longitude == 8027070 && r.position().hdop == 110);
  CHECK(feed(r, gga("3352.1280", "S", "15112.5580", "E")) == 1);  // 4 decimals, south
  CHECK(r.position().latitude == -3386880 && r.position().longitude == 15120930);
  CHECK(feed(r, gga("4042.76800", "N", "07400.36000", "W")) == 1);
  CHECK(r.position().longitude == -7400600);

  // No position: empty fields, quality 0, nonsense, or damage on the way
  CHECK(feed(r, sentence("GNGGA,,,,,,0,00,25.5,,,,,,")) == 0 && !r.hasFix());
  CHECK(feed(r, gga("1304.96200", "N", "08016.24200", "E", "0")) == 0);
  CHECK(feed(r, gga("1375.00000", "N", "08016.24200", "E")) == 0);
  CHECK(feed(r, gga("9104.00000", "N", "08016.24200", "E")) == 0);
  CHECK(feed(r, gga("13a4.96200", "N", "08016.24200", "E")) == 0);
  std::string damaged = gga("1304.96200", "N", "08016.24200", "E");
  damaged[25] = '7';
  CHECK(feed(r, damaged) == 0);
  CHECK(feed(r, "$" + std::string(300, 'A') + "*00\r\n") == 0);
  CHECK(feed(r, "$\r\n$*00\r\n$,,,*2C\r\n") == 0);
  // One that was cut off by the start of the next
  CHECK(feed(r, "$GNGGA,0815" + gga("1304.96200", "N", "08016.24200", "E")) == 1);

  // Random noise must not crash it or pass as a position
  NmeaReader noisy;
  srand(1);
  for (int i = 0; i < 2000000; i++) CHECK(!noisy.take("$*,.\r\n0123456789ABCDEFGNSV"[rand() % 27]));
}

static void testSatellites() {
  NmeaReader r;
  feed(r, STRONG);
  CHECK(r.strongSatellites() == 4);
  feed(r, sentence("BDGSV,2,1,05,01,40,083,30,02,17,308,30,12,07,344,30,14,22,228,30") + sentence("BDGSV,2,2,05,21,40,083,30"));
  CHECK(r.strongSatellites() == 9);
  feed(r, WEAK);  // a new round replaces the old one
  CHECK(r.strongSatellites() == 6);
}

static Search run(PositionSearch& s, NmeaReader& r, uint32_t from, const std::string& eachSecond, uint32_t& spent) {
  for (spent = 0; spent < 300000; spent += 1000) {
    for (char c : eachSecond) if (r.take(c)) s.add(r.position());
    const Search now = s.look(from + spent, r);
    if (now != Search::kGoOn) return now;
  }
  return Search::kGoOn;
}

static void testSearch() {
  const uint32_t late = 0xFFFFF000u;  // the clock runs over during the search
  const std::string noFix = sentence("GNGGA,,,,,,0,00,25.5,,,,,,");
  const std::string good = gga("1304.96200", "N", "08016.24200", "E");
  const std::string poor = gga("1304.96200", "N", "08016.24200", "E", "1", "4.00");
  const std::string useless = gga("1304.96200", "N", "08016.24200", "E", "1", "9.00");
  uint32_t spent;
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, "", spent) == Search::kSilent && spent == 5000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, noFix + WEAK, spent) == Search::kNoSky && spent == 20000); }
  { NmeaReader r; PositionSearch s(late, false); CHECK(run(s, r, late, noFix + WEAK, spent) == Search::kNoSky && spent == 40000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, noFix + STRONG, spent) == Search::kNoSky && spent == 60000); }
  { NmeaReader r; PositionSearch s(late, false); CHECK(run(s, r, late, noFix + STRONG, spent) == Search::kNoSky && spent == 120000); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, good + STRONG, spent) == Search::kFound && spent == 3000); CHECK(s.best().latitude == 1308270); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, poor + WEAK, spent) == Search::kFound && spent == 60000 && s.best().hdop == 400); }
  { NmeaReader r; PositionSearch s(late, true); CHECK(run(s, r, late, useless + WEAK, spent) == Search::kNoSky && spent == 20000); }
}

static void testWatch() {
  CollarWatch w;
  uint32_t now = 1000;
  CHECK(w.worthTrying(now, true) && !w.hasPosition());
  w.tried(now, false);
  CHECK(!w.worthTrying(now + 600000, true));      // lies still indoors: no use
  CHECK(w.worthTrying(now + TRY_AGAIN_MS, true)); // but an hour later it tries again
  CHECK(w.worthTrying(now + 1000, false));        // nobody feels movements: always try
  auto walk = [&](int seconds) { for (int i = 0; i < seconds; i++) w.look(true, now += 1000); };
  auto lie = [&](int seconds) { for (int i = 0; i < seconds; i++) w.look(false, now += 1000); };
  walk(4);
  CHECK(!w.worthTrying(now, true) && !w.movedSinceReport());
  walk(1);
  CHECK(w.worthTrying(now, true) && w.movedSinceReport());
  w.tried(now, true);
  w.reportArrived();
  CHECK(w.hasPosition() && w.positionAgeMin(now, true) == 0 && !w.movedSinceReport());
  lie(5 * 3600);
  CHECK(!w.worthTrying(now, true) && w.positionAgeMin(now, true) == 0);  // asleep in the garden: it still holds
  CHECK(w.positionAgeMin(now, false) == 300);
  walk(300);
  CHECK(w.worthTrying(now, true));
  w.tried(now, false);  // went indoors
  CHECK(w.positionAgeMin(now, true) == 4);
  lie(1200);
  CHECK(w.positionAgeMin(now, true) == 24 && !w.worthTrying(now, true));
  walk(300);
  CHECK(w.worthTrying(now, true));
  w.tried(now, true);
  CHECK(w.positionAgeMin(now, true) == 0);
  for (int i = 1; i < 10; i++) CHECK(wakeSteps(i) > wakeSteps(i + 1));
  CHECK(wakeSteps(-5) == wakeSteps(1) && wakeSteps(99) == wakeSteps(10));
}

int main() {
  testSentences();
  testSatellites();
  testSearch();
  testWatch();
  printf("pet finder: all checks passed\n");
}
