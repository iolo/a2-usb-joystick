#pragma once

#include <stdint.h>

struct CalibrationPoint {
  uint8_t hid;
  uint8_t wiper;
};

struct AxisCalibration {
  CalibrationPoint low, center, high;

  uint8_t wiperFor(uint8_t axis) const {
    if (axis <= low.hid) return low.wiper;
    if (axis >= high.hid) return high.wiper;
    const CalibrationPoint &start = axis <= center.hid ? low : center;
    const CalibrationPoint &end = axis <= center.hid ? center : high;
    const unsigned span = end.hid - start.hid;
    const unsigned offset = axis - start.hid;
    return (start.wiper * (span - offset) + end.wiper * offset + span / 2) / span;
  }
};

struct PaddleCalibration {
  AxisCalibration x, y;
};

struct ControlMapping {
  uint8_t xAxis, yAxis, button0, button1;
};

struct JoystickProfile {
  PaddleCalibration paddles;
  ControlMapping mapping;
};

extern JoystickProfile profile;
void beginCalibration();
// Returns true when a serial command changes the active mapping.
bool pollCalibration();
