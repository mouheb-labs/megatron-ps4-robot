// One BTS7960 driver: R_PWM turns the motors one way, L_PWM the other way.
// The enable pins are wired to 5 V, so the driver is always on.
#pragma once
#include <Arduino.h>

class Motor {
 public:
  Motor(uint8_t lPwmPin, uint8_t rPwmPin, bool inverted)
      : _lPwm(lPwmPin), _rPwm(rPwmPin), _inverted(inverted) {}

  void begin() {
    drive(0);
  }

  // speed: -255 (full reverse) to +255 (full forward)
  void drive(int speed) {
    if (_inverted) speed = -speed;
    speed = constrain(speed, -255, 255);
    if (speed >= 0) {
      analogWrite(_lPwm, 0);   // always switch one side off first
      analogWrite(_rPwm, speed);
    } else {
      analogWrite(_rPwm, 0);
      analogWrite(_lPwm, -speed);
    }
  }

 private:
  uint8_t _lPwm, _rPwm;
  bool _inverted;
};
