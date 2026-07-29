constexpr uint8_t kLedPins[] = {2, 3, 4, 5};
constexpr uint8_t kLedCount = sizeof(kLedPins) / sizeof(kLedPins[0]);

const uint8_t kBlinkAll[] = {0b1111, 0b0000};
const uint8_t kKnightRider[] = {0b0001, 0b0010, 0b0100, 0b1000,
                                0b0100, 0b0010};
const uint8_t kAlternate[] = {0b0101, 0b1010};
const uint8_t kWave[] = {0b0001, 0b0010, 0b0100, 0b1000};

const uint8_t* pattern = kBlinkAll;
uint8_t patternLength = sizeof(kBlinkAll);
uint8_t patternIndex = 0;
uint16_t intervalMs = 200;
uint32_t changedAt = 0;
char currentCommand = 'A';

void writeMask(uint8_t mask) {
  for (uint8_t index = 0; index < kLedCount; ++index) {
    digitalWrite(kLedPins[index], bitRead(mask, index) ? HIGH : LOW);
  }
}

void selectPattern(char command) {
  currentCommand = command;
  patternIndex = 0;
  changedAt = millis();

  switch (command) {
    case 'A':
      pattern = kBlinkAll;
      patternLength = sizeof(kBlinkAll);
      intervalMs = 200;
      Serial.println(F("Pattern: BLINK ALL"));
      break;
    case 'B':
      pattern = kKnightRider;
      patternLength = sizeof(kKnightRider);
      intervalMs = 120;
      Serial.println(F("Pattern: KNIGHT RIDER"));
      break;
    case 'C':
      pattern = kAlternate;
      patternLength = sizeof(kAlternate);
      intervalMs = 200;
      Serial.println(F("Pattern: ALTERNATE"));
      break;
    case 'D':
      pattern = kWave;
      patternLength = sizeof(kWave);
      intervalMs = 100;
      Serial.println(F("Pattern: WAVE"));
      break;
    default:
      currentCommand = 'X';
      writeMask(0);
      Serial.println(F("Pattern: OFF"));
      return;
  }
  writeMask(pattern[patternIndex]);
}

void setup() {
  Serial.begin(9600);
  for (uint8_t pin : kLedPins) {
    pinMode(pin, OUTPUT);
  }
  selectPattern(currentCommand);
}

void loop() {
  while (Serial.available() > 0) {
    const char received = Serial.read();
    if (received != '\r' && received != '\n' && received != currentCommand) {
      selectPattern(received);
    }
  }

  if (currentCommand != 'X' &&
      static_cast<uint32_t>(millis() - changedAt) >= intervalMs) {
    changedAt += intervalMs;
    patternIndex = (patternIndex + 1) % patternLength;
    writeMask(pattern[patternIndex]);
  }
}
