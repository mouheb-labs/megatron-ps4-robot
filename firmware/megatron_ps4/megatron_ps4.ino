// Megatron: 4-wheel robot driven with a PS4 controller over Bluetooth.
// ESP32 + two BTS7960 motor drivers.

#include <PS4Controller.h>
#include "drive_logic.h"
#include "motor.h"

#if __has_include("mac_config.h")
#include "mac_config.h"
#else
#error "Copy mac_config.example.h to mac_config.h and set your MAC address"
#endif

// Pins: EN, L_PWM, R_PWM. The left motors are mirrored, so they are inverted.
Motor rightMotor(13, 25, 26, false);
Motor leftMotor(16, 32, 33, true);

const uint32_t CONTROL_PERIOD_MS = 10;   // update the motors 100 times per second
const uint32_t PACKET_TIMEOUT_MS = 300;  // no gamepad data for this long = stop
const int RAMP_STEP = 10;                // 0 to 255 in about 0.26 s

// Written by the Bluetooth task, read by loop().
volatile uint32_t lastPacketMs = 0;

bool slowMode = false;
bool wasLinked = false;
int leftSpeed = 0;
int rightSpeed = 0;

void onPacket() {
  lastPacketMs = millis();
}

bool gamepadAlive() {
  // Read the packet time first, so it can never be later than "now".
  const uint32_t last = lastPacketMs;
  const uint32_t now = millis();
  return PS4.isConnected() && (now - last < PACKET_TIMEOUT_MS);
}

void setup() {
  Serial.begin(115200);
  leftMotor.begin();
  rightMotor.begin();

  PS4.attach(onPacket);
  if (!PS4.begin(PS4_HOST_MAC)) {
    Serial.println("Bluetooth start failed: check PS4_HOST_MAC");
  }
}

void loop() {
  static uint32_t lastUpdateMs = 0;
  if (millis() - lastUpdateMs < CONTROL_PERIOD_MS) return;
  lastUpdateMs = millis();

  const bool linked = gamepadAlive();
  if (linked != wasLinked) {
    Serial.println(linked ? "Gamepad connected" : "Gamepad lost: motors stopped");
    wasLinked = linked;
  }

  if (!linked) {
    // Safety stop: immediate, without the ramp.
    leftSpeed = 0;
    rightSpeed = 0;
  } else {
    if (PS4.R2()) slowMode = true;
    if (PS4.L2()) slowMode = false;

    const Buttons buttons = {PS4.Triangle(), PS4.Cross(), PS4.Square(),
                             PS4.Circle(),   PS4.Left(),  PS4.Right()};
    const DriveCommand target = commandFromButtons(buttons, slowMode);
    leftSpeed = ramp(leftSpeed, target.left, RAMP_STEP);
    rightSpeed = ramp(rightSpeed, target.right, RAMP_STEP);
  }

  leftMotor.drive(leftSpeed);
  rightMotor.drive(rightSpeed);
}
