# Supplementaries Arduino Exercises

This repository contains cleaned, formatted, and organized Arduino sketches for Exercises A to F, plus one extra Bluetooth LED example.

## Repository Contents

- `exercises/exercise-a-arrow-controller/exercise_a_arrow_controller.ino`
- `exercises/exercise-b-multi-led-pattern/exercise_b_multi_led_pattern.ino`
- `exercises/exercise-c-smart-fan/exercise_c_smart_fan.ino`
- `exercises/exercise-d-wheel-simulation/exercise_d_wheel_simulation.ino`
- `exercises/exercise-e-knight-rider-motor-sync/exercise_e_knight_rider_motor_sync.ino`
- `exercises/exercise-f-full-system-integration/exercise_f_full_system_integration.ino`
- `extras/basic-bluetooth-led/basic_bluetooth_led.ino`

Everything listed above is already included in the repository.

## How To Use

1. Clone or download this repository.
2. Open the Arduino IDE.
3. Open the exercise folder you want to test.
4. Load the `.ino` file for that exercise.
5. Connect your Arduino board.
6. Select the correct board and COM port in the Arduino IDE.
7. Upload the sketch.
8. Open the Serial Monitor and set the baud rate to `9600`.
9. Send commands from your Bluetooth app or serial connection based on the exercise instructions below.

## Exercise Summary

### Exercise A

Arrow controller using 4 LEDs.

- `Q` = Up-Left
- `E` = Up-Right
- `Z` = Down-Left
- `C` = Down-Right
- `X` = OFF

The Serial Monitor prints only the direction name.

### Exercise B

Bluetooth-controlled multi-LED pattern selector.

- `A` = Blink All
- `B` = Knight Rider
- `C` = Alternate Blink
- `D` = Wave

The Serial Monitor prints the selected LED pattern name.

### Exercise C

Smart fan control using Bluetooth, 3 LEDs, and a DC motor.

- `A` = OFF
- `B` = ON
- `C` = LOW
- `D` = MEDIUM
- `1` = HIGH

The LEDs show the speed level, and the motor speed changes with the selected mode.

### Exercise D

Wheel of a car simulation using Bluetooth.

- `F` = Forward
- `L` = Left
- `R` = Right
- `B` = Reverse

The LEDs show direction, and the wheels or motor outputs move according to the command.

### Exercise E

Knight Rider LED pattern with motor speed sync.

- Send a Bluetooth value from `1` to `10`

The LED animation becomes faster as the value increases, and the motor speed also increases.

### Exercise F

Full system integration with direction control, speed control, and emergency override.

- `F` = Forward
- `L` = Left
- `R` = Right
- `B` = Backward
- Potentiometer = Speed control
- Tact switch = Emergency stop override

The system status and speed indicator LEDs are also used in this sketch.

## Notes

- The sketches were reformatted for readability and split into separate files.
- Exercise A and Exercise B were created from the assignment screenshots.
- Exercise E was adjusted so values `1` to `10` work more reliably.
- Exercise F was adjusted so the emergency stop works correctly with `INPUT_PULLUP`.
- Exercise F pin assignments were cleaned up for a more practical Arduino setup.

## Important Reminder

You may still need to change some pin numbers depending on:

- your Arduino board
- your motor driver
- your Bluetooth module wiring
- your actual LED and button connections

If your Bluetooth app uses different button letters, you can edit the command characters in each sketch.
