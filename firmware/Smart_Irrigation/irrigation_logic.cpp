#include "irrigation_logic.h"

namespace irrigation {

SoilState classifySoil(int rawReading) {
  if (rawReading > kDryAbove) {
    return SoilState::Dry;
  }
  if (rawReading >= kWetBelow) {  // kWetBelow <= rawReading <= kDryAbove
    return SoilState::Moist;
  }
  return SoilState::Wet;
}

Decision decide(int rawReading) {
  Decision d;
  d.state = classifySoil(rawReading);
  // In the final revision every branch commands pump 1 on and sets the LED red.
  d.pump1On = true;
  d.led.red = 255;
  d.led.green = 0;
  switch (d.state) {
    case SoilState::Dry:
      d.label = "Dry > Motor ON";
      break;
    case SoilState::Moist:
      d.label = "Moist > Motor ON";
      break;
    case SoilState::Wet:
    default:
      d.label = "Wet > Motor ON";
      break;
  }
  return d;
}

const char* soilStateName(SoilState state) {
  switch (state) {
    case SoilState::Dry:
      return "Dry";
    case SoilState::Moist:
      return "Moist";
    case SoilState::Wet:
    default:
      return "Wet";
  }
}

}  // namespace irrigation
