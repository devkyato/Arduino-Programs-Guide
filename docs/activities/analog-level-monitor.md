# Analog level monitor

Connect a potentiometer between 5 V and ground with its wiper on A0. Connect
four LEDs to pins 2 through 5 through separate 220–330 ohm resistors.

## Verify

1. Sweep the potentiometer through its full range.
2. Confirm the printed reading stays between 0 and 1023.
3. Confirm the bar grows monotonically as the reading increases.
4. Disconnect A0 and observe why floating inputs are unreliable.

## Challenge

Add hysteresis so readings close to a level boundary do not flicker.
