#pragma once

// ---------------------------------------------------------------------------
// Pure irrigation decision logic (no Arduino dependencies), so it can be
// compiled and unit-tested on a host machine as well as on the board.
//
// The rules reproduce the final revision of Smart_Irrigation.ino exactly:
//   raw > 950          -> "Dry"    : pump 1 ON, LED red
//   400 <= raw <= 950  -> "Moist"  : pump 1 ON, LED red
//   raw < 400          -> "Wet"    : pump 1 ON, LED red
// ---------------------------------------------------------------------------

namespace irrigation {

// Soil-moisture band boundaries (raw 10-bit analogRead values, 0-1023).
static const int kWetBelow = 400;   // readings below this are "Wet"
static const int kDryAbove = 950;   // readings above this are "Dry"

enum class SoilState {
  Dry,
  Moist,
  Wet,
};

struct LedColor {
  int red;    // 0-255 PWM duty for the red channel
  int green;  // 0-255 PWM duty for the green channel
};

struct Decision {
  SoilState state;
  bool pump1On;
  LedColor led;
  const char* label;  // status text printed to the serial monitor
};

// Classify a raw soil-moisture reading into Dry / Moist / Wet.
SoilState classifySoil(int rawReading);

// Decide pump and LED outputs for a raw soil-moisture reading.
Decision decide(int rawReading);

// Human-readable name of a soil state ("Dry", "Moist", "Wet").
const char* soilStateName(SoilState state);

}  // namespace irrigation
