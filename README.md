# Supplementaries Arduino Exercises

This repository contains cleaned and organized Arduino sketches for Exercises A to F, plus one extra Bluetooth LED example.

## Included Sketches

- `exercises/exercise-a-arrow-controller/exercise_a_arrow_controller.ino`
- `exercises/exercise-b-multi-led-pattern/exercise_b_multi_led_pattern.ino`
- `exercises/exercise-c-smart-fan/exercise_c_smart_fan.ino`
- `exercises/exercise-d-wheel-simulation/exercise_d_wheel_simulation.ino`
- `exercises/exercise-e-knight-rider-motor-sync/exercise_e_knight_rider_motor_sync.ino`
- `exercises/exercise-f-full-system-integration/exercise_f_full_system_integration.ino`
- `extras/basic-bluetooth-led/basic_bluetooth_led.ino`

## Notes

- The sketches were reformatted for readability and split into separate files.
- Exercise A and Exercise B were implemented from the assignment screenshots.
- Exercise E was adjusted to properly accept Bluetooth values from `1` to `10`.
- Exercise F was adjusted so the emergency stop works correctly with `INPUT_PULLUP`.
- Exercise F pin assignments were cleaned up so the motor outputs use practical Arduino pins.

## Assumptions

- Exercise A uses the following Bluetooth commands:
  - `Q` = Up-Left
  - `E` = Up-Right
  - `Z` = Down-Left
  - `C` = Down-Right
  - `X` = OFF
- Exercise B uses these pattern commands:
  - `A` = Blink All
  - `B` = Knight Rider
  - `C` = Alternate Blink
  - `D` = Wave

You can rename pins or command characters if your hardware setup or Bluetooth app uses different inputs.
