// Host-side unit tests for the Smart Irrigation decision logic.
// Build and run with: make -C tests test

#include <cstdio>
#include <cstring>

#include "irrigation_logic.h"

namespace {

int g_checks = 0;
int g_failures = 0;
const char* g_current = "";

void check(bool condition, const char* what) {
  ++g_checks;
  if (!condition) {
    ++g_failures;
    std::printf("  FAIL [%s] %s\n", g_current, what);
  }
}

void checkState(int raw, irrigation::SoilState expected) {
  irrigation::SoilState actual = irrigation::classifySoil(raw);
  ++g_checks;
  if (actual != expected) {
    ++g_failures;
    std::printf("  FAIL [%s] reading %d classified as %s, expected %s\n",
                g_current, raw, irrigation::soilStateName(actual),
                irrigation::soilStateName(expected));
  }
}

// Every branch of the final firmware revision turns pump 1 on and sets the
// status LED to red (255, 0).
void checkOutputsMatchFirmware(int raw) {
  irrigation::Decision d = irrigation::decide(raw);
  check(d.pump1On, "pump 1 should be commanded on");
  check(d.led.red == 255, "LED red channel should be 255");
  check(d.led.green == 0, "LED green channel should be 0");
  check(d.state == irrigation::classifySoil(raw),
        "decision state should match classifySoil");
}

void testThresholdConstants() {
  g_current = "threshold constants";
  check(irrigation::kWetBelow == 400, "wet/moist boundary should be 400");
  check(irrigation::kDryAbove == 950, "moist/dry boundary should be 950");
}

void testWetBand() {
  g_current = "wet band";
  checkState(0, irrigation::SoilState::Wet);
  checkState(200, irrigation::SoilState::Wet);
  checkState(399, irrigation::SoilState::Wet);
}

void testMoistBand() {
  g_current = "moist band";
  checkState(400, irrigation::SoilState::Moist);  // lower boundary inclusive
  checkState(401, irrigation::SoilState::Moist);
  checkState(675, irrigation::SoilState::Moist);
  checkState(949, irrigation::SoilState::Moist);
  checkState(950, irrigation::SoilState::Moist);  // upper boundary inclusive
}

void testDryBand() {
  g_current = "dry band";
  checkState(951, irrigation::SoilState::Dry);
  checkState(1000, irrigation::SoilState::Dry);
  checkState(1023, irrigation::SoilState::Dry);  // top of the 10-bit ADC range
}

void testBoundaries() {
  g_current = "band boundaries";
  check(irrigation::classifySoil(399) != irrigation::classifySoil(400),
        "399 and 400 should fall in different bands");
  check(irrigation::classifySoil(950) != irrigation::classifySoil(951),
        "950 and 951 should fall in different bands");
}

void testLabels() {
  g_current = "serial status labels";
  check(std::strcmp(irrigation::decide(951).label, "Dry > Motor ON") == 0,
        "dry label");
  check(std::strcmp(irrigation::decide(700).label, "Moist > Motor ON") == 0,
        "moist label");
  check(std::strcmp(irrigation::decide(100).label, "Wet > Motor ON") == 0,
        "wet label");
}

void testStateNames() {
  g_current = "state names";
  check(std::strcmp(irrigation::soilStateName(irrigation::SoilState::Dry), "Dry") == 0,
        "Dry name");
  check(std::strcmp(irrigation::soilStateName(irrigation::SoilState::Moist), "Moist") == 0,
        "Moist name");
  check(std::strcmp(irrigation::soilStateName(irrigation::SoilState::Wet), "Wet") == 0,
        "Wet name");
}

void testPumpAndLedAcrossFullAdcRange() {
  g_current = "pump and LED across ADC range";
  for (int raw = 0; raw <= 1023; ++raw) {
    checkOutputsMatchFirmware(raw);
  }
}

void testOutOfRangeReadingsAreClassified() {
  g_current = "out-of-range readings";
  // analogRead returns 0-1023, but the classifier should still be total.
  checkState(-1, irrigation::SoilState::Wet);
  checkState(1024, irrigation::SoilState::Dry);
  checkOutputsMatchFirmware(-1);
  checkOutputsMatchFirmware(4095);
}

}  // namespace

int main() {
  testThresholdConstants();
  testWetBand();
  testMoistBand();
  testDryBand();
  testBoundaries();
  testLabels();
  testStateNames();
  testPumpAndLedAcrossFullAdcRange();
  testOutOfRangeReadingsAreClassified();

  std::printf("%d checks, %d failures\n", g_checks, g_failures);
  if (g_failures == 0) {
    std::printf("All irrigation logic tests passed.\n");
    return 0;
  }
  return 1;
}
