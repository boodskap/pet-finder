// Pet finder: a collar unit that tells the home receiver or a LoRaWAN gateway where a pet is. For
// pets only, never for following people. For a Seeed XIAO nRF52840 Sense, whose accelerometer is
// built in, with a Wio-SX1262 radio and an L76K satellite receiver.
#include "sensor_node.h"

#include "collar_watch.h"
#include "satellites.h"
#include "wake_up.h"

constexpr uint32_t CHECK_EVERY_MS = 60000;  // how often the accelerometer is checked, or tried again
constexpr uint8_t FAULT_AFTER = 3;          // failures in a row before it says that it needs checking

CollarWatch watch;
Position position;
bool feeling = false;  // the accelerometer runs with the limit below
uint8_t limitNow = 0;
uint8_t failedChecks = 0, silentSearches = 0;
uint32_t lastCheck = 0;

// Starts the accelerometer, and starts it again if it stopped or the sensitivity was changed.
void keepFeeling() {
  const uint8_t wanted = wakeSteps(setting(sensorlink::kSensitivity));
  const bool changed = wanted != limitNow;
  if (!changed && millis() - lastCheck < CHECK_EVERY_MS) return;
  lastCheck = millis();
  if (feeling && !changed && wakeup::healthy(wanted)) {
    failedChecks = 0;
    return;
  }
  limitNow = wanted;
  feeling = wakeup::start(wanted);
  if (feeling) failedChecks = 0;
  else if (failedChecks < FAULT_AFTER) failedChecks++;
}

void prepareSensor() {
  satellites::rest();
  // Charge at 100 mA in place of 50, so that a 500 mAh cell is full after about 6 hours.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_PDM_PWR, OUTPUT);  // the board's microphone is never used, so it stays off
  digitalWrite(PIN_PDM_PWR, LOW);
}

// sensor_node.h asks this every second while the collar sleeps. Reports always wait for their time.
bool reportNow() {
  keepFeeling();
  bool answers = true;
  const bool moved = feeling && wakeup::moved(answers);
  if (!answers) feeling = false;  // keepFeeling() starts it again at its next check
  watch.look(moved, millis());
  return false;
}

void measure(sensorlink::Report& report, float) {
  if (watch.worthTrying(millis(), feeling)) {
    const Search result = satellites::find(position);
    if (result != Search::kSilent) silentSearches = 0;
    else if (silentSearches < FAULT_AFTER) silentSearches++;
    watch.tried(millis(), result == Search::kFound);
  }
  // The receiver shows only the newest report, so the last known position is sent every time, with
  // its age.
  if (watch.hasPosition()) {
    report.values.add(sensorlink::kLatitude, position.latitude);
    report.values.add(sensorlink::kLongitude, position.longitude);
    report.values.add(sensorlink::kPositionAge, watch.positionAgeMin(millis(), feeling));
  }
  report.values.add(sensorlink::kMotion, watch.movedSinceReport());
  if (failedChecks >= FAULT_AFTER || silentSearches >= FAULT_AFTER) report.values.add(sensorlink::kSensorFault, 1);
}

void reported(bool delivered) {
  if (delivered) watch.reportArrived();
}

void setup() { beginNode(); }
void loop() { runNode(); }
