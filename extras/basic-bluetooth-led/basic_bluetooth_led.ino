const int ledPin = 5;

char switchState = '0';

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  while (Serial.available() > 0) {
    switchState = Serial.read();
    Serial.println(switchState);
    delay(100);

    if (switchState == '1') {
      digitalWrite(ledPin, HIGH);
    } else if (switchState == '0') {
      digitalWrite(ledPin, LOW);
    }
  }
}
