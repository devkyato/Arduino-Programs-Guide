// Motor pins are logic/PWM inputs to a rated dual H-bridge. Use an external
// motor supply and common ground; never connect motors directly to GPIO.
constexpr uint8_t kLedForward = 2;
constexpr uint8_t kLedLeft = 4;
constexpr uint8_t kLedRight = 7;
constexpr uint8_t kLedBackward = 8;
constexpr uint8_t kLedSpeed = 11;
constexpr uint8_t kLedStatus = 13;
constexpr uint8_t kLeftA = 3;
constexpr uint8_t kLeftB = 5;
constexpr uint8_t kRightA = 6;
constexpr uint8_t kRightB = 9;
constexpr uint8_t kEmergencyButton = 12;
constexpr uint8_t kSpeedPot = A0;
constexpr uint16_t kDirectionDeadTimeMs = 50;
constexpr uint16_t kSoftStartMaxRaw = 40;

enum class Direction : uint8_t { kStop, kForward, kBackward, kLeft, kRight };

Direction requestedDirection = Direction::kStop;
Direction activeDirection = Direction::kStop;
uint32_t directionRequestedAt = 0;
uint32_t emergencyBlinkAt = 0;
uint32_t telemetryAt = 0;
uint8_t speedPwm = 0;
bool emergencyActive = false;
bool emergencyLightsOn = false;
bool softStartCleared = false;

void stopMotors() {
  analogWrite(kLeftA, 0);
  analogWrite(kLeftB, 0);
  analogWrite(kRightA, 0);
  analogWrite(kRightB, 0);
}

void writeDirectionLeds(Direction direction) {
  digitalWrite(kLedForward, direction == Direction::kForward ? HIGH : LOW);
  digitalWrite(kLedLeft, direction == Direction::kLeft ? HIGH : LOW);
  digitalWrite(kLedRight, direction == Direction::kRight ? HIGH : LOW);
  digitalWrite(kLedBackward, direction == Direction::kBackward ? HIGH : LOW);
}

void requestDirection(Direction direction) {
  if (direction == requestedDirection) {
    return;
  }
  stopMotors();
  activeDirection = Direction::kStop;
  requestedDirection = direction;
  directionRequestedAt = millis();
  writeDirectionLeds(direction);
}

void updateMotors() {
  if (emergencyActive || requestedDirection == Direction::kStop) {
    stopMotors();
    activeDirection = Direction::kStop;
    return;
  }

  if (activeDirection != requestedDirection) {
    if (static_cast<uint32_t>(millis() - directionRequestedAt) <
        kDirectionDeadTimeMs) {
      return;
    }
    activeDirection = requestedDirection;
  }

  switch (activeDirection) {
    case Direction::kForward:
      analogWrite(kLeftA, 0);
      analogWrite(kLeftB, speedPwm);
      analogWrite(kRightA, speedPwm);
      analogWrite(kRightB, 0);
      break;
    case Direction::kBackward:
      analogWrite(kLeftA, speedPwm);
      analogWrite(kLeftB, 0);
      analogWrite(kRightA, 0);
      analogWrite(kRightB, speedPwm);
      break;
    case Direction::kLeft:
      analogWrite(kLeftA, 0);
      analogWrite(kLeftB, speedPwm);
      analogWrite(kRightA, 0);
      analogWrite(kRightB, speedPwm);
      break;
    case Direction::kRight:
      analogWrite(kLeftA, speedPwm);
      analogWrite(kLeftB, 0);
      analogWrite(kRightA, speedPwm);
      analogWrite(kRightB, 0);
      break;
    case Direction::kStop:
      stopMotors();
      break;
  }
}

void handleCommand(char command) {
  Direction next = Direction::kStop;
  switch (command) {
    case 'F':
      next = Direction::kForward;
      break;
    case 'B':
      next = Direction::kBackward;
      break;
    case 'L':
      next = Direction::kLeft;
      break;
    case 'R':
      next = Direction::kRight;
      break;
    default:
      next = Direction::kStop;
      break;
  }

  if (next != Direction::kStop && !softStartCleared) {
    if (analogRead(kSpeedPot) > kSoftStartMaxRaw) {
      Serial.println(F("Turn speed pot to minimum before first motion"));
      return;
    }
    softStartCleared = true;
  }
  requestDirection(next);
}

const __FlashStringHelper* directionName(Direction direction) {
  switch (direction) {
    case Direction::kForward:
      return F("FORWARD");
    case Direction::kBackward:
      return F("BACKWARD");
    case Direction::kLeft:
      return F("LEFT");
    case Direction::kRight:
      return F("RIGHT");
    default:
      return F("STOP");
  }
}

void updateEmergencyStop() {
  const bool pressed = digitalRead(kEmergencyButton) == LOW;
  if (pressed && !emergencyActive) {
    emergencyActive = true;
    requestDirection(Direction::kStop);
    stopMotors();
    emergencyBlinkAt = millis();
    emergencyLightsOn = true;
    Serial.println(F("Mode: EMERGENCY | Direction: STOP | Send a new command after release"));
  } else if (!pressed && emergencyActive) {
    emergencyActive = false;
    emergencyLightsOn = false;
    writeDirectionLeds(Direction::kStop);
    Serial.println(F("Mode: READY | Direction remains STOP"));
  }

  if (emergencyActive &&
      static_cast<uint32_t>(millis() - emergencyBlinkAt) >= 200) {
    emergencyBlinkAt += 200;
    emergencyLightsOn = !emergencyLightsOn;
  }

  if (emergencyActive) {
    digitalWrite(kLedForward, emergencyLightsOn ? HIGH : LOW);
    digitalWrite(kLedLeft, emergencyLightsOn ? HIGH : LOW);
    digitalWrite(kLedRight, emergencyLightsOn ? HIGH : LOW);
    digitalWrite(kLedBackward, emergencyLightsOn ? HIGH : LOW);
  }
}

void printTelemetry() {
  if (static_cast<uint32_t>(millis() - telemetryAt) < 500) {
    return;
  }
  telemetryAt += 500;
  Serial.print(F("Mode: "));
  Serial.print(emergencyActive ? F("EMERGENCY") : F("NORMAL"));
  Serial.print(F(" | Direction: "));
  Serial.print(directionName(requestedDirection));
  Serial.print(F(" | PWM: "));
  Serial.println(emergencyActive ? 0 : speedPwm);
}

void setup() {
  Serial.begin(9600);
  const uint8_t outputs[] = {kLedForward, kLedLeft, kLedRight, kLedBackward,
                             kLedSpeed,   kLedStatus, kLeftA,    kLeftB,
                             kRightA,     kRightB};
  for (uint8_t pin : outputs) {
    pinMode(pin, OUTPUT);
  }
  pinMode(kEmergencyButton, INPUT_PULLUP);
  stopMotors();
  writeDirectionLeds(Direction::kStop);
}

void loop() {
  updateEmergencyStop();

  while (!emergencyActive && Serial.available() > 0) {
    const char received = Serial.read();
    if (received != '\r' && received != '\n') {
      handleCommand(received);
    }
  }

  speedPwm = map(analogRead(kSpeedPot), 0, 1023, 0, 255);
  analogWrite(kLedSpeed, emergencyActive ? 0 : speedPwm);
  digitalWrite(kLedStatus, emergencyActive ? LOW : HIGH);
  updateMotors();
  printTelemetry();
}
