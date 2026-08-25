# Non-blocking stopwatch

Connect a normally open button between pin 2 and ground. The internal pull-up
keeps the input high while the button is released.

## Verify

1. Press once to start and once to pause.
2. Confirm the elapsed value stops changing while paused.
3. Resume and confirm timing continues from the accumulated value.
4. Hold the button and confirm one press does not repeatedly toggle the state.

## Challenge

Add a long-press reset without using delay().
