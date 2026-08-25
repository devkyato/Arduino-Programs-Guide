# Reaction timer

Connect a button between pin 2 and ground. Press once to arm, wait for the
built-in LED, then press as quickly as possible.

## Verify

1. Confirm an early press cancels the attempt.
2. Confirm the LED marks the start of measurement.
3. Confirm one reaction time is printed per valid attempt.
4. Run at least five attempts and record the median result.

## Challenge

Replace the fixed two-second wait with a pseudo-random wait between two and five
seconds, seeded from an unused analog input.
