// Motor pins connect to a rated driver, never directly to the motor.
constexpr uint8_t kLedPins[] = {3, 5, 6, 9};
constexpr uint8_t kMotorPwm = 10;
constexpr uint8_t kMotorDirection = 11;
constexpr uint8_t kSequence[] = {0, 1, 2, 3, 2, 1};

uint8_t level = 1;
uint8_t sequenceIndex = 0;
uint16_t intervalMs = 300;
uint8_t motorPwm = 120;
uint32_t changedAt = 0;

void writeCurrentLed() {
  for (uint8_t index = 0; index < 4; ++index) {
    digitalWrite(kLedPins[index], index == kSequence[sequenceIndex] ? HIGH : LOW);
  }
}

void applyLevel(uint8_t newLevel) {
  level = newLevel;
  intervalMs = map(level, 1, 10, 300, 50);
  motorPwm = map(level, 1, 10, 120, 255);
  digitalWrite(kMotorDirection, LOW);
  analogWrite(kMotorPwm, motorPwm);

  Serial.print(F("Level: "));
  Serial.print(level);
  Serial.print(F(" | Interval ms: "));
  Serial.print(intervalMs);
  Serial.print(F(" | Motor PWM: "));
  Serial.println(motorPwm);
}

void setup() {
  Serial.begin(9600);
  for (uint8_t pin : kLedPins) {
    pinMode(pin, OUTPUT);
  }
  pinMode(kMotorPwm, OUTPUT);
  pinMode(kMotorDirection, OUTPUT);
  applyLevel(level);
  writeCurrentLed();
}

void loop() {
  while (Serial.available() > 0) {
    const char received = Serial.read();
    if (received >= '1' && received <= '9') {
      applyLevel(received - '0');
    } else if (received == '0') {
      applyLevel(10);
    }
  }

  if (static_cast<uint32_t>(millis() - changedAt) >= intervalMs) {
    changedAt += intervalMs;
    sequenceIndex = (sequenceIndex + 1) % sizeof(kSequence);
    writeCurrentLed();
  }
}
