constexpr uint8_t kSensorPin = A0;
const uint8_t kLedPins[] = {2, 3, 4, 5};
constexpr uint32_t kSampleIntervalMs = 100;
uint32_t lastSampleAt = 0;

void showLevel(uint8_t level) {
  for (uint8_t index = 0; index < 4; ++index) {
    digitalWrite(kLedPins[index], index < level ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(9600);
  for (uint8_t pin : kLedPins) {
    pinMode(pin, OUTPUT);
  }
}

void loop() {
  const uint32_t now = millis();
  if (now - lastSampleAt < kSampleIntervalMs) {
    return;
  }
  lastSampleAt = now;
  const int reading = analogRead(kSensorPin);
  const uint8_t level = static_cast<uint8_t>(map(reading, 0, 1023, 0, 4));
  showLevel(level);
  Serial.println(reading);
}
