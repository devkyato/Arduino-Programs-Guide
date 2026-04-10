const int ledUp = 2;
const int ledLeft = 3;
const int ledRight = 4;
const int ledDown = 5;

char btCommand = 'X';

void setup() {
  Serial.begin(9600);

  pinMode(ledUp, OUTPUT);
  pinMode(ledLeft, OUTPUT);
  pinMode(ledRight, OUTPUT);
  pinMode(ledDown, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    btCommand = Serial.read();
  }

  if (btCommand == 'Q') {
    digitalWrite(ledUp, HIGH);
    digitalWrite(ledLeft, HIGH);
    digitalWrite(ledRight, LOW);
    digitalWrite(ledDown, LOW);
    Serial.println("Up-Left");
  } else if (btCommand == 'E') {
    digitalWrite(ledUp, HIGH);
    digitalWrite(ledLeft, LOW);
    digitalWrite(ledRight, HIGH);
    digitalWrite(ledDown, LOW);
    Serial.println("Up-Right");
  } else if (btCommand == 'Z') {
    digitalWrite(ledUp, LOW);
    digitalWrite(ledLeft, HIGH);
    digitalWrite(ledRight, LOW);
    digitalWrite(ledDown, HIGH);
    Serial.println("Down-Left");
  } else if (btCommand == 'C') {
    digitalWrite(ledUp, LOW);
    digitalWrite(ledLeft, LOW);
    digitalWrite(ledRight, HIGH);
    digitalWrite(ledDown, HIGH);
    Serial.println("Down-Right");
  } else {
    digitalWrite(ledUp, LOW);
    digitalWrite(ledLeft, LOW);
    digitalWrite(ledRight, LOW);
    digitalWrite(ledDown, LOW);
    Serial.println("OFF");
  }

  delay(150);
}
