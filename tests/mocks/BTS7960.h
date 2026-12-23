// Fake motor driver: remembers the last command. R_PWM is positive.
#pragma once
#include <cstdint>
struct BTS7960 {
  int output = 0;
  BTS7960(uint8_t, uint8_t, uint8_t) {}
  void TurnRight(uint8_t pwm) { output = pwm; }
  void TurnLeft(uint8_t pwm) { output = -pwm; }
  void Stop() { output = 0; }
};
