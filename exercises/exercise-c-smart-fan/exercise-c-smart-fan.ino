// Use a rated motor driver and external motor supply. Never power a motor
// directly from an Arduino pin.
constexpr uint8_t kLedLow = 3;
constexpr uint8_t kLedMedium = 5;
constexpr uint8_t kLedHigh = 6;
constexpr uint8_t kMotorPwm = 10;
constexpr uint8_t kMotorDirection = 11;

char currentCommand = 'A';

void setLevel(uint8_t pwm, uint8_t ledCount, const __FlashStringHelper* name) {
  digitalWrite(kLedLow, ledCount >= 1 ? HIGH : LOW);
  digitalWrite(kLedMedium, ledCount >= 2 ? HIGH : LOW);
  digitalWrite(kLedHigh, ledCount >= 3 ? HIGH : LOW);
  digitalWrite(kMotorDirection, LOW);
  analogWrite(kMotorPwm, pwm);

  Serial.print(F("Fan: "));
  Serial.print(name);
  Serial.print(F(" | PWM: "));
  Serial.println(pwm);
}

void applyCommand(char command) {
  currentCommand = command;
  switch (command) {
    case 'B':
      setLevel(120, 3, F("ON"));
      break;
    case 'C':
      setLevel(170, 1, F("LOW"));
      break;
    case 'D':
      setLevel(200, 2, F("MEDIUM"));
      break;
    case '1':
      setLevel(255, 3, F("HIGH"));
      break;
    default:
      currentCommand = 'A';
      setLevel(0, 0, F("OFF"));
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(kLedLow, OUTPUT);
  pinMode(kLedMedium, OUTPUT);
  pinMode(kLedHigh, OUTPUT);
  pinMode(kMotorPwm, OUTPUT);
  pinMode(kMotorDirection, OUTPUT);
  applyCommand(currentCommand);
}

void loop() {
  if (Serial.available() == 0) {
    return;
  }

  const char received = Serial.read();
  if (received != '\r' && received != '\n' && received != currentCommand) {
    applyCommand(received);
  }
}
