// Decides how fast each side of the robot should turn.
// No Arduino code here, so it can be tested on a PC (see tests/).
#pragma once

// Speeds go from -255 (full reverse) to +255 (full forward).
struct DriveCommand {
  int left;
  int right;
};

struct Buttons {
  bool triangle, cross, square, circle, dpadLeft, dpadRight;
};

const int FULL_SPEED = 255;
const int SLOW_SPEED = 178;        // about 70 % of full speed

// In a curve only one side pushes the robot, so slow mode needs extra power.
const int CURVE_SLOW = 249;
const int CURVE_FORWARD_FULL = 204;
const int CURVE_REVERSE_FULL = 255;

inline DriveCommand commandFromButtons(const Buttons& b, bool slowMode) {
  const int speed = slowMode ? SLOW_SPEED : FULL_SPEED;
  const int curveForward = slowMode ? CURVE_SLOW : CURVE_FORWARD_FULL;
  const int curveReverse = slowMode ? CURVE_SLOW : CURVE_REVERSE_FULL;

  // The order matters: the first match wins.
  if (b.square)                return {0, curveForward};    // forward-left
  if (b.circle)                return {curveForward, 0};    // forward-right
  if (b.cross && b.dpadRight)  return {-curveReverse, 0};   // reverse, left side only
  if (b.cross && b.dpadLeft)   return {0, -curveReverse};   // reverse, right side only
  if (b.dpadLeft)              return {-speed, speed};      // spin left
  if (b.dpadRight)             return {speed, -speed};      // spin right
  if (b.cross)                 return {-speed, -speed};     // backward
  if (b.triangle)              return {speed, speed};       // forward
  return {0, 0};                                            // nothing pressed
}

// Moves the current speed towards the target by at most `step`.
// Called at a fixed rate, this gives a smooth acceleration.
inline int ramp(int current, int target, int step) {
  if (current < target) return (current + step < target) ? current + step : target;
  if (current > target) return (current - step > target) ? current - step : target;
  return target;
}
