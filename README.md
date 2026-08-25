# Arduino Programs Guide

[![Sketch compilation](https://github.com/devkyato/Arduino-Programs-Guide/actions/workflows/compile.yml/badge.svg)](https://github.com/devkyato/Arduino-Programs-Guide/actions/workflows/compile.yml)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.21853286.svg)](https://doi.org/10.5281/zenodo.21853286)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Arduino Programs Guide 1.1.0 is a progressive, safety-first Arduino Uno course covering
serial commands, LED patterns, PWM motor control, state machines, and emergency-stop
behaviour. Each lesson includes a compile-checked sketch, wiring contract, test procedure,
and extension ideas.

> [!CAUTION]
> Never connect a DC motor directly to an Arduino pin. Motor lessons require a
> suitable transistor or H-bridge driver, flyback protection, an external motor
> supply, and a shared ground. Read [Hardware safety](docs/hardware-safety.md)
> before Exercises C–F.

## Learning outcomes

- Map serial commands to digital outputs and reusable functions.
- Build non-blocking LED patterns with arrays, bit masks, and `millis()`.
- Drive motors safely with PWM, drivers, and fail-safe stops.
- Integrate analog sensing, emergency override, and telemetry in Exercise F.

## Learning path

| Lesson | Project | Main concepts | Hardware |
| --- | --- | --- | --- |
| [A](docs/lessons/exercise-a.md) | Arrow controller | serial input, functions, digital output | 4 LEDs |
| [B](docs/lessons/exercise-b.md) | Pattern selector | arrays, bit masks, non-blocking timing | 4 LEDs |
| [C](docs/lessons/exercise-c.md) | Smart fan | PWM, command mapping, safe motor stop | 3 LEDs, driver, motor |
| [D](docs/lessons/exercise-d.md) | Wheel simulation | H-bridge direction, state machines | 4 LEDs, dual driver, 2 motors |
| [E](docs/lessons/exercise-e.md) | Synchronized scanner | numeric parsing, `map()`, animation | 4 LEDs, driver, motor |
| [F](docs/lessons/exercise-f.md) | Integrated vehicle | analog input, emergency override, telemetry | full circuit |

There is also a [Bluetooth LED warm-up](docs/lessons/bluetooth-warmup.md) for testing a
serial module before starting the main exercises.

Six [practice activities](docs/activities/README.md) extend the course with a
serial quiz, stopwatch, reaction timer, pedestrian request controller, analog
level meter, and communication-timeout heartbeat.

## Start here

1. Read [Getting started](docs/getting-started.md) and [Hardware safety](docs/hardware-safety.md).
2. Build Exercise A with the board disconnected from power.
3. Upload the sketch and test it in Serial Monitor before adding Bluetooth.
4. Complete the lesson's verification checklist.
5. After Exercise B, optionally try the companion [ArduinoPatterns](https://github.com/devkyato/Custom-Arduino-Libraries) library.

All sketches use `9600` baud and accept the same characters from USB Serial or a
TTL serial Bluetooth module. On an Uno, the hardware serial pins are shared with
USB; disconnect the module from pins 0/1 while uploading.

```bash
arduino-cli compile --fqbn arduino:avr:uno exercises/exercise-a-arrow-controller
```

## Instructor guidance

| Item | Guidance |
| --- | --- |
| Prerequisites | Arduino Uno or compatible board, breadboard, LEDs/resistors, and for C–F a motor driver, flyback protection, and separate motor supply |
| Suggested pacing | one lesson per session for A–B; one to two sessions for each motor lesson |
| Assessment | require completed wiring checklists, Serial Monitor verification, and a short reflection on safety or non-blocking behaviour |
| Safety gate | do not begin Exercises C–F until students can explain why motors need drivers and shared ground |

## Companion library progression

Exercise B teaches non-blocking patterns by hand. After students understand the timing model,
they can optionally refactor LED banks and timed sequences with
[ArduinoPatterns](https://github.com/devkyato/Custom-Arduino-Libraries). The course itself remains
complete without the library.

## Applications

- Introductory Arduino Uno coursework and maker-space labs.
- Safety-first PWM and H-bridge motor lessons.
- Compile-checked embedded systems laboratories.
- Independent practice with serial, state machines, and digital outputs.

## Compatibility and limitations

The examples target the Arduino Uno and the Arduino AVR Boards core. CI compiles every sketch
with the official Arduino toolchain; that is not hardware validation. Other boards may use
different PWM pins, voltage levels, serial ports, or ADC ranges. Porting notes are welcome
only when verified on hardware.

## Documentation index

- [Documentation index](docs/README.md)
- [Getting started](docs/getting-started.md)
- [Hardware safety](docs/hardware-safety.md)
- [Serial control](docs/serial-control.md)
- [Troubleshooting](docs/troubleshooting.md)
- [Lessons A–F](docs/lessons/)
- [Practice activities](docs/activities/README.md)
- [Instructor checklist](docs/INSTRUCTOR_CHECKLIST.md)
- [Assessment rubric](docs/ASSESSMENT_RUBRIC.md)
- [Bluetooth warm-up](docs/lessons/bluetooth-warmup.md)
- [Changelog](CHANGELOG.md)

## Citation

```text
@dev.mako (devkyato). (2026). Arduino Programs Guide: safety-first compile-checked Arduino Uno course (Version 1.1.0). Zenodo. https://doi.org/10.5281/zenodo.21853286
```

See [CITATION.cff](CITATION.cff) for machine-readable metadata.

## Connected projects

| Project | Role |
| --- | --- |
| **[ArduinoPatterns](https://github.com/devkyato/Custom-Arduino-Libraries)** | Optional non-blocking LED and digital-output library |
| **[Relay](https://github.com/devkyato/Relay)** | Timing-risk source review for control programs |
| **[OpenNet](https://github.com/devkyato/OpenNet)** | Typed ONP/1 messaging for ESP32, Raspberry Pi, and backends |
| **[Datary](https://github.com/devkyato/Datary)** | Local-first laboratory for reproducible program evidence |

## Contributing

Student contributions are encouraged. Good changes include clearer diagrams,
hardware results, non-blocking improvements, and new tests that preserve each
lesson's learning objective. Read [CONTRIBUTING.md](CONTRIBUTING.md) before
opening a pull request.

## License

[MIT](LICENSE)
