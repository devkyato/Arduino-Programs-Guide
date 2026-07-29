constexpr uint8_t kLedUp = 2;
constexpr uint8_t kLedLeft = 3;
constexpr uint8_t kLedRight = 4;
constexpr uint8_t kLedDown = 5;

char currentCommand = 'X';

void writeDirection(bool up, bool left, bool right, bool down) {
  digitalWrite(kLedUp, up ? HIGH : LOW);
  digitalWrite(kLedLeft, left ? HIGH : LOW);
  digitalWrite(kLedRight, right ? HIGH : LOW);
  digitalWrite(kLedDown, down ? HIGH : LOW);
}

void applyCommand(char command) {
  switch (command) {
    case 'Q':
      writeDirection(true, true, false, false);
      Serial.println(F("Direction: UP-LEFT"));
      break;
    case 'E':
      writeDirection(true, false, true, false);
      Serial.println(F("Direction: UP-RIGHT"));
      break;
    case 'Z':
      writeDirection(false, true, false, true);
      Serial.println(F("Direction: DOWN-LEFT"));
      break;
    case 'C':
      writeDirection(false, false, true, true);
      Serial.println(F("Direction: DOWN-RIGHT"));
      break;
    default:
      currentCommand = 'X';
      writeDirection(false, false, false, false);
      Serial.println(F("Direction: OFF"));
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(kLedUp, OUTPUT);
  pinMode(kLedLeft, OUTPUT);
  pinMode(kLedRight, OUTPUT);
  pinMode(kLedDown, OUTPUT);
  applyCommand(currentCommand);
}

void loop() {
  if (Serial.available() == 0) {
    return;
  }

  const char received = Serial.read();
  if (received == '\r' || received == '\n' || received == currentCommand) {
    return;
  }

  currentCommand = received;
  applyCommand(currentCommand);
}
