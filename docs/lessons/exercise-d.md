# Exercise D: wheel simulation

## Objective

Control two H-bridge channels as a small differential-drive system and run a
reverse warning animation without blocking serial commands.

## Pin map

| Signal | Uno pin |
| --- | --- |
| Left / forward / right / reverse LEDs | 2 / 4 / 7 / 8 |
| Left driver inputs A / B | 10 / 11 |
| Right driver inputs A / B | 5 / 6 |

Confirm the H-bridge truth table before connecting motors. Reversing polarity or
using a different driver may require changing the four logic values.

## Commands

`F` = forward, `L` = left, `R` = right, `B` = reverse, and any other character
= stop.

## Verify

With motor power disconnected, check each driver input and direction LED. This
base sketch drives direction pins fully on or off (`digitalWrite`); it does not
yet use PWM enable pins. On boards with ENA/ENB jumpers, remove those jumpers or
keep enable pins at the lowest safe PWM before connecting motor power. With the
vehicle lifted so wheels are clear, connect motor power at low voltage and
verify one direction at a time. Confirm a stop command is accepted while the
reverse LEDs are blinking.

## Challenge

Add PWM enable pins and three speed levels without changing direction input pins.
