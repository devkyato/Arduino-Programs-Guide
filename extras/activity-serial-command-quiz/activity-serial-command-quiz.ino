constexpr uint8_t kLedPin = LED_BUILTIN;
uint8_t score = 0;

void askQuestion() {
  Serial.println(F("Which function configures a pin? A=pinMode B=digitalWrite C=analogRead"));
}

void setup() {
  Serial.begin(9600);
  pinMode(kLedPin, OUTPUT);
  askQuestion();
}

void loop() {
  if (Serial.available() == 0) {
    return;
  }
  const char answer = Serial.read();
  if (answer == '\r' || answer == '\n') {
    return;
  }
  if (answer == 'A' || answer == 'a') {
    ++score;
    digitalWrite(kLedPin, HIGH);
    Serial.print(F("Correct. Score: "));
    Serial.println(score);
  } else {
    digitalWrite(kLedPin, LOW);
    Serial.println(F("Try again."));
  }
}
