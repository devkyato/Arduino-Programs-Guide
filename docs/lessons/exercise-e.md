# Exercise E: synchronized scanner

## Objective

Map a numeric level to both animation interval and motor PWM, demonstrating
bounded input, arrays, and synchronized outputs.

## Pin map

| Signal | Uno pin |
| --- | --- |
| Four LEDs | 3, 5, 6, 9 |
| Driver PWM / direction | 10 / 11 |

Motor pins connect only to a rated driver. Follow
[Hardware safety](../hardware-safety.md).

## Commands

Send `1`–`9` for those levels and `0` for level 10. Level 1 uses a 300 ms step
and PWM 120; level 10 uses a 50 ms step and PWM 255.

## Verify

Confirm every input produces values within those bounds. Change level while the
scanner is moving and verify serial input remains responsive.

## Challenge

Add an `S` command that stops the motor and LEDs, then resumes the previous level
when a numeric command arrives.
