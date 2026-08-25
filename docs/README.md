# Documentation index

Arduino Programs Guide 1.1.0 documentation for instructors, students, and offline archive users.

## Course setup

1. [Getting started](getting-started.md) — clone, toolchain, first upload.
2. [Hardware safety](hardware-safety.md) — mandatory before motor lessons.
3. [Serial control](serial-control.md) — USB and Bluetooth serial notes.
4. [Troubleshooting](troubleshooting.md) — common wiring and upload failures.

## Lessons

| Lesson | Document | Sketch |
| --- | --- | --- |
| A | [exercise-a.md](lessons/exercise-a.md) | `exercises/exercise-a-arrow-controller` |
| B | [exercise-b.md](lessons/exercise-b.md) | `exercises/exercise-b-pattern-selector` |
| C | [exercise-c.md](lessons/exercise-c.md) | `exercises/exercise-c-smart-fan` |
| D | [exercise-d.md](lessons/exercise-d.md) | `exercises/exercise-d-wheel-simulation` |
| E | [exercise-e.md](lessons/exercise-e.md) | `exercises/exercise-e-synchronized-scanner` |
| F | [exercise-f.md](lessons/exercise-f.md) | `exercises/exercise-f-integrated-vehicle` |
| Warm-up | [bluetooth-warmup.md](lessons/bluetooth-warmup.md) | `extras/basic-bluetooth-led` |

## Instructor notes

- Use the [practice activities](activities/README.md) after the core lesson that
  introduces the required concept.
- Apply the [assessment rubric](ASSESSMENT_RUBRIC.md) consistently and complete
  the [instructor checklist](INSTRUCTOR_CHECKLIST.md) before hardware sessions.

- Keep Exercises A–B LED-only so students learn serial and timing before power electronics.
- Gate Exercises C–F on a short safety quiz or checklist review.
- After Exercise B, introduce [ArduinoPatterns](https://github.com/devkyato/Custom-Arduino-Libraries) as an optional abstraction, not a required dependency.
- Prefer verification checklists over grading wiring aesthetics; unsafe motor wiring fails the lesson.

## Offline archive contents

Release ZIP `Arduino-Programs-Guide-1.1.0.zip` includes exercises, activities,
docs, citation metadata, changelog, and governance files so the course can be
taught without a live GitHub session.
