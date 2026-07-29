# Hardware safety

## LEDs

Use one 220–330 Ω series resistor per LED. Confirm polarity before power-up.
The pin maps describe logic connections, not permission to exceed the board's
electrical ratings.

## DC motors

An Arduino GPIO pin is a logic signal, not a motor power source. Motors create
startup current and inductive voltage spikes that can damage the microcontroller.
Exercises C–F assume:

- a transistor/MOSFET driver or H-bridge rated above the motor's stall current;
- flyback protection, built into the driver or added as required;
- a separately rated motor supply;
- a common ground between Arduino, driver, and motor supply;
- no motor current flowing through an Arduino GPIO pin.

For bidirectional exercises, use an H-bridge or dual motor-driver module. Verify
its truth table because input polarity differs between modules.

## Power-up checklist

1. Disconnect the motor supply.
2. Check continuity and polarity.
3. Confirm driver input and enable voltage compatibility.
4. Upload the sketch.
5. Verify stop-state output with LEDs or a multimeter.
6. Secure the motor so moving parts cannot cause injury.
7. Connect motor power and begin at the lowest PWM command.

If the Arduino resets, the driver heats rapidly, or wiring smells hot, disconnect
power immediately. Do not solve power problems by bypassing protection.

Official background: [Arduino transistor motor control](https://docs.arduino.cc/learn/electronics/transistor-motor-control)
and [Arduino Motor Shield Rev3](https://docs.arduino.cc/hardware/motor-shield-rev3).
