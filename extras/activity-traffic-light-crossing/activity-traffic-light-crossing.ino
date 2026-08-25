constexpr uint8_t kRedPin = 2;
constexpr uint8_t kYellowPin = 3;
constexpr uint8_t kGreenPin = 4;
constexpr uint8_t kRequestPin = 7;
enum class Phase : uint8_t { Green, Yellow, Red };
Phase phase = Phase::Green;
uint32_t phaseStartedAt = 0;
bool requestPending = false;

void show(Phase next, uint32_t now) {
  phase = next;
  phaseStartedAt = now;
  digitalWrite(kRedPin, next == Phase::Red);
  digitalWrite(kYellowPin, next == Phase::Yellow);
  digitalWrite(kGreenPin, next == Phase::Green);
}

void setup() {
  pinMode(kRedPin, OUTPUT);
  pinMode(kYellowPin, OUTPUT);
  pinMode(kGreenPin, OUTPUT);
  pinMode(kRequestPin, INPUT_PULLUP);
  show(Phase::Green, millis());
}

void loop() {
  const uint32_t now = millis();
  requestPending = requestPending || digitalRead(kRequestPin) == LOW;
  if (phase == Phase::Green && requestPending && now - phaseStartedAt >= 3000) {
    show(Phase::Yellow, now);
  } else if (phase == Phase::Yellow && now - phaseStartedAt >= 1000) {
    show(Phase::Red, now);
  } else if (phase == Phase::Red && now - phaseStartedAt >= 3000) {
    requestPending = false;
    show(Phase::Green, now);
  }
}
