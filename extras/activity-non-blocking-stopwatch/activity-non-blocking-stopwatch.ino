constexpr uint8_t kButtonPin = 2;
bool running = false;
bool previousButton = HIGH;
uint32_t startedAt = 0;
uint32_t accumulatedMs = 0;
uint32_t lastPrintAt = 0;

void setup() {
  Serial.begin(9600);
  pinMode(kButtonPin, INPUT_PULLUP);
}

void loop() {
  const uint32_t now = millis();
  const bool button = digitalRead(kButtonPin);
  if (previousButton == HIGH && button == LOW) {
    if (running) {
      accumulatedMs += now - startedAt;
    } else {
      startedAt = now;
    }
    running = !running;
  }
  previousButton = button;

  if (now - lastPrintAt >= 1000) {
    lastPrintAt = now;
    const uint32_t elapsed = accumulatedMs + (running ? now - startedAt : 0);
    Serial.print(F("Elapsed ms: "));
    Serial.println(elapsed);
  }
}
