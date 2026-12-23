// Fake gamepad and Serial, so the original sketch can run on a PC.
#pragma once
#include <cstdint>
struct FakePS4 {
  bool connected = true, r2 = false, l2 = false;
  bool square = false, circle = false, cross = false, triangle = false;
  bool left = false, right = false;
  void begin(const char*) {}
  bool isConnected() { return connected; }
  bool R2() { return r2; }
  bool L2() { return l2; }
  bool Square() { return square; }
  bool Circle() { return circle; }
  bool Cross() { return cross; }
  bool Triangle() { return triangle; }
  bool Left() { return left; }
  bool Right() { return right; }
};
struct FakeSerial {
  void begin(int) {}
  void println(const char*) {}
};
static FakePS4 PS4;
static FakeSerial Serial;
