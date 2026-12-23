# Megatron: a PS4-controlled robot with ESP32

A four-wheel robot driven with a PS4 controller over Bluetooth. An ESP32 reads the controller and drives the motors through two BTS7960 H-bridge drivers.

I built this robot myself, using what I learned in the ING.ENIM Robotics Club, and drove it in several competitions with the original code.

![Megatron with its PS4 controller](docs/images/megatron-with-controller.jpg)

## Project status

| Version | Where | Status |
|---|---|---|
| Original | [`original/`](original/codettps4.ino) | Tested on the robot and used in competitions |
| Improved | [`firmware/megatron_ps4/`](firmware/megatron_ps4/) | Compiles for ESP32 and passes the PC tests. **Not yet tested on the robot.** |

## How it works

```mermaid
flowchart LR
    G[3S LiPo battery] --> H[12 V to 5 V converter]
    H -- 5 V --> B
    G -- motor power --> C
    G -- motor power --> D
    A[PS4 controller] -- Bluetooth --> B[ESP32]
    B -- PWM --> C[BTS7960 driver 1]
    B -- PWM --> D[BTS7960 driver 2]
    C --> E[Right motors]
    D --> F[Left motors]
```

The robot steers like a tank: it has no steering wheels. It turns by giving the left and right sides different speeds.

Every 10 ms the ESP32:

1. checks that the controller is still sending data
2. converts the pressed buttons into a target speed for each side
3. moves the real speed one small step towards that target
4. sends the result to the drivers as PWM

## Controls

| Button | Action |
|---|---|
| Triangle | Forward |
| Cross | Backward |
| D-pad left / right | Spin left / right |
| Square / Circle | Forward curve to the left / right |
| Cross + D-pad left / right | Reverse using only the right / left side |
| R2 | Slow mode (about 70 %) |
| L2 | Full speed |

## Hardware

- ESP32 board
- Two BTS7960 motor drivers
- 12 V DC motors, 300 rpm
- 3S LiPo battery (11.1 V nominal, 12.6 V fully charged)
- 12 V to 5 V converter that powers the ESP32 from the same battery
- PS4 controller

## Wiring

| Driver pin | Driver 1 (right) | Driver 2 (left) |
|---|---|---|
| Enable pins | 5 V | 5 V |
| L_PWM | GPIO 25 | GPIO 32 |
| R_PWM | GPIO 26 | GPIO 33 |

The enable pins are wired directly to 5 V, so the drivers are always on and the ESP32 controls them only with PWM. The original sketch still declares GPIO 13 and 16 as enable pins, but they are not used.

The ESP32 and both drivers must share the same ground.

![Side view with the power switch](docs/images/megatron-power-switch.jpg)

## What the improved version changes

| Problem in the original | Solution |
|---|---|
| If the controller disconnected, the motors kept their last command | The motors stop if no data arrives for 300 ms |
| The speed jumped straight from 0 to maximum | The speed ramps up in about 0.26 s |
| Some function names and messages said the opposite of the real movement | Speeds are now signed: positive is forward, negative is reverse |
| The decision code was mixed with the hardware code | It is separate, so it can be tested on a PC |

The PC test runs the original sketch and the new logic side by side. It checks that both give the same motor command for all 64 button combinations, in slow and full speed.

## Build and upload

1. Install the **esp32** boards in the Arduino IDE. Version 3.3.5 was used here.
2. Install the [PS4Controller](https://github.com/pablomarquez76/PS4_Controller_Host) library.
3. In `firmware/megatron_ps4/`, copy `mac_config.example.h` to `mac_config.h` and write the Bluetooth address your controller is paired with.
4. Open `megatron_ps4.ino`, select **ESP32 Dev Module** and upload.

**Lift the wheels off the ground for the first test.**

To run the PC tests:

```
g++ -std=c++17 -Itests/mocks tests/test_drive.cpp -o test_drive
./test_drive
```

## Next steps

- [ ] Test the improved version on the robot and measure the stopping time
- [ ] Use the analog sticks for proportional speed
- [ ] Add wheel encoders and PID speed control

## Credits

- [PS4Controller](https://github.com/pablomarquez76/PS4_Controller_Host) library by Juan Pablo Marquez
- [BTS7960](https://github.com/luisllamasbinaburo/Arduino-BTS7960) library by Luis Llamas, used by the original version
- I designed, built and programmed the original robot. The improved version, the tests and this README were made with the help of an AI assistant (Claude), starting from my code.
