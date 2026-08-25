# Failsafe heartbeat

The built-in LED blinks while serial commands arrive often enough. After three
seconds without input, the output is forced off.

## Verify

1. Send characters repeatedly and confirm the heartbeat continues.
2. Stop sending and confirm the LED is off after three seconds.
3. Send another character and confirm normal blinking resumes.
4. Leave the board running across a millis() rollover test or simulated review.

## Challenge

Print one timeout warning without repeating it on every loop iteration.
