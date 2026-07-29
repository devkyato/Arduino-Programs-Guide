constexpr uint8_t kLedPin = 5;
bool ledOn = false;

void setup() {
  Serial.begin(9600);
  pinMode(kLedPin, OUTPUT);
  digitalWrite(kLedPin, LOW);
  Serial.println(F("Send 1 for ON or 0 for OFF."));
}

void loop() {
  if (Serial.available() == 0) {
    return;
  }

  const char received = Serial.read();
  if (received == '1') {
    ledOn = true;
  } else if (received == '0') {
    ledOn = false;
  } else {
    return;
  }

  digitalWrite(kLedPin, ledOn ? HIGH : LOW);
  Serial.println(ledOn ? F("LED: ON") : F("LED: OFF"));
}
