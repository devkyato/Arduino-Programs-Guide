// kLeftA/B and kRightA/B are logic inputs to a dual H-bridge, not direct
// motor connections.
constexpr uint8_t kLedLeft = 2;
constexpr uint8_t kLedForward = 4;
constexpr uint8_t kLedRight = 7;
constexpr uint8_t kLedReverse = 8;
constexpr uint8_t kLeftA = 10;
constexpr uint8_t kLeftB = 11;
constexpr uint8_t kRightA = 5;
constexpr uint8_t kRightB = 6;

char currentCommand = 'S';
uint32_t blinkChangedAt = 0;
bool reverseLedsOn = false;

void setLeds(bool left, bool forward, bool right, bool reverse) {
  digitalWrite(kLedLeft, left ? HIGH : LOW);
  digitalWrite(kLedForward, forward ? HIGH : LOW);
  digitalWrite(kLedRight, right ? HIGH : LOW);
  digitalWrite(kLedReverse, reverse ? HIGH : LOW);
}

void setMotors(bool leftA, bool leftB, bool rightA, bool rightB) {
  digitalWrite(kLeftA, leftA ? HIGH : LOW);
  digitalWrite(kLeftB, leftB ? HIGH : LOW);
  digitalWrite(kRightA, rightA ? HIGH : LOW);
  digitalWrite(kRightB, rightB ? HIGH : LOW);
}

void applyCommand(char command) {
  currentCommand = command;
  reverseLedsOn = true;
  blinkChangedAt = millis();

  switch (command) {
    case 'F':
      setLeds(false, true, false, false);
      setMotors(true, false, false, true);
      Serial.println(F("Direction: FORWARD"));
      break;
    case 'L':
      setLeds(true, false, false, false);
      setMotors(false, true, false, true);
      Serial.println(F("Direction: LEFT"));
      break;
    case 'R':
      setLeds(false, false, true, false);
      setMotors(true, false, true, false);
      Serial.println(F("Direction: RIGHT"));
      break;
    case 'B':
      setLeds(true, true, true, true);
      setMotors(false, true, true, false);
      Serial.println(F("Direction: REVERSE"));
      break;
    default:
      currentCommand = 'S';
      setLeds(false, false, false, false);
      setMotors(false, false, false, false);
      Serial.println(F("Direction: STOP"));
      break;
  }
}

void setup() {
  Serial.begin(9600);
  const uint8_t outputs[] = {kLedLeft, kLedForward, kLedRight, kLedReverse,
                             kLeftA,   kLeftB,      kRightA,  kRightB};
  for (uint8_t pin : outputs) {
    pinMode(pin, OUTPUT);
  }
  applyCommand(currentCommand);
}

void loop() {
  while (Serial.available() > 0) {
    const char received = Serial.read();
    if (received != '\r' && received != '\n' && received != currentCommand) {
      applyCommand(received);
    }
  }

  if (currentCommand == 'B' &&
      static_cast<uint32_t>(millis() - blinkChangedAt) >= 300) {
    blinkChangedAt += 300;
    reverseLedsOn = !reverseLedsOn;
    setLeds(reverseLedsOn, reverseLedsOn, reverseLedsOn, reverseLedsOn);
  }
}
