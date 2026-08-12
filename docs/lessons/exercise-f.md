# Exercise F: integrated vehicle

## Objective

Combine differential drive, potentiometer speed input, direction indicators,
periodic telemetry, and an emergency-stop override in one responsive loop.

## Pin map

| Signal | Uno pin |
| --- | --- |
| Forward / left / right / backward LEDs | 2 / 4 / 7 / 8 |
| Speed / status LEDs | 11 / 13 |
| Left driver A / B | 3 / 5 |
| Right driver A / B | 6 / 9 |
| Emergency button | 12 to GND (`INPUT_PULLUP`) |
| Speed potentiometer wiper | A0 |

The potentiometer's outer legs connect to 5 V and GND. Motor connections require
a rated dual H-bridge, external supply, protection, and common ground.

## Behavior

`F`, `B`, `L`, and `R` request motion; any other command requests stop. A 50 ms
stop interval occurs before a new direction is energized. The first motion
command is refused until the speed potentiometer is near its minimum so a
centered or high pot cannot launch motors at full PWM. Pressing the emergency
button stops all motor PWM immediately, flashes the direction LEDs, and discards
the old direction. Releasing the button does not resume motion—a new command is
required.

## Verify

1. Keep motor power disconnected and verify every indicator and driver input.
2. Leave the potentiometer away from minimum and send `F`; the sketch must refuse motion.
3. Turn the potentiometer to minimum, then send a direction and raise speed gradually.
4. Press emergency stop during every requested direction.
5. Hold the button, send commands, then release it; the motors must remain stopped.
6. Turn the potentiometer through its range and check reported PWM.
7. Secure the vehicle before cautious powered testing.

## Challenge

Debounce the release transition without delaying emergency activation, then
explain why stopping should not wait for debounce.
