// Runs on a PC. Checks that the new logic sends the same motor commands as the
// original sketch for every button combination, then checks the ramp.
#include <cstdio>
#include "../original/codettps4.ino"
#include "../firmware/megatron_ps4/drive_logic.h"

int failures = 0;

void check(bool ok, const char* name) {
  if (!ok) {
    std::printf("FAIL: %s\n", name);
    failures++;
  }
}

int main() {
  int cases = 0;
  for (int slow = 0; slow <= 1; slow++) {
    for (int mask = 0; mask < 64; mask++) {
      const Buttons b = {(mask & 1) != 0, (mask & 2) != 0,  (mask & 4) != 0,
                         (mask & 8) != 0, (mask & 16) != 0, (mask & 32) != 0};
      PS4.triangle = b.triangle;
      PS4.cross = b.cross;
      PS4.square = b.square;
      PS4.circle = b.circle;
      PS4.left = b.dpadLeft;
      PS4.right = b.dpadRight;
      PS4.r2 = slow;
      PS4.l2 = !slow;
      loop();  // original sketch

      const DriveCommand c = commandFromButtons(b, slow);
      // Controller 1 is the right side; controller 2 is the mirrored left side.
      check(motorController1.output == c.right, "right side matches original");
      check(motorController2.output == -c.left, "left side matches original");
      cases++;
    }
  }

  check(ramp(0, 255, 10) == 10, "ramp goes up by one step");
  check(ramp(250, 255, 10) == 255, "ramp does not overshoot going up");
  check(ramp(5, 0, 10) == 0, "ramp does not overshoot going down");
  check(ramp(255, -255, 10) == 245, "ramp slows down before reversing");
  check(ramp(100, 100, 10) == 100, "ramp holds the target");

  std::printf("%d button cases checked, %d failure(s)\n", cases, failures);
  return failures ? 1 : 0;
}
