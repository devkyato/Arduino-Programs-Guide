constexpr uint8_t kLedPin = LED_BUILTIN;
constexpr uint8_t kButtonPin = 2;
enum class State : uint8_t { Waiting, Ready, Measuring, Result };
State state = State::Waiting;
uint32_t stateStartedAt = 0;
bool previousButton = HIGH;

void enter(State next, uint32_t now) {
  state = next;
  stateStartedAt = now;
  digitalWrite(kLedPin, next == State::Measuring ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);
  pinMode(kLedPin, OUTPUT);
  pinMode(kButtonPin, INPUT_PULLUP);
  Serial.println(F("Press to arm the reaction timer."));
}

void loop() {
  const uint32_t now = millis();
  const bool button = digitalRead(kButtonPin);
  const bool pressed = previousButton == HIGH && button == LOW;
  previousButton = button;

  if (state == State::Waiting && pressed) {
    Serial.println(F("Wait for the LED."));
    enter(State::Ready, now);
  } else if (state == State::Ready && pressed) {
    Serial.println(F("Too early. Press to try again."));
    enter(State::Waiting, now);
  } else if (state == State::Ready && now - stateStartedAt >= 2000) {
    enter(State::Measuring, now);
  } else if (state == State::Measuring && pressed) {
    Serial.print(F("Reaction ms: "));
    Serial.println(now - stateStartedAt);
    enter(State::Result, now);
  } else if (state == State::Result && now - stateStartedAt >= 1000) {
    Serial.println(F("Press to arm again."));
    enter(State::Waiting, now);
  }
}
