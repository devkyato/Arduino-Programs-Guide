const int led1 = 2;
const int led2 = 3;
const int led3 = 4;
const int led4 = 5;

char btCommand = 'A';

void setup() {
  Serial.begin(9600);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    btCommand = Serial.read();
  }

  if (btCommand == 'A') {
    Serial.println("LED Pattern Name: Blink All");

    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, HIGH);
    digitalWrite(led4, HIGH);
    delay(200);

    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
    delay(200);
  } else if (btCommand == 'B') {
    Serial.println("LED Pattern Name: Knight Rider");

    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
    delay(120);

    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    delay(120);

    digitalWrite(led2, LOW);
    digitalWrite(led3, HIGH);
    delay(120);

    digitalWrite(led3, LOW);
    digitalWrite(led4, HIGH);
    delay(120);

    digitalWrite(led4, LOW);
    digitalWrite(led3, HIGH);
    delay(120);

    digitalWrite(led3, LOW);
    digitalWrite(led2, HIGH);
    delay(120);
  } else if (btCommand == 'C') {
    Serial.println("LED Pattern Name: Alternate Blink");

    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    digitalWrite(led3, HIGH);
    digitalWrite(led4, LOW);
    delay(200);

    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, LOW);
    digitalWrite(led4, HIGH);
    delay(200);
  } else if (btCommand == 'D') {
    Serial.println("LED Pattern Name: Wave");

    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
    delay(100);

    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    delay(100);

    digitalWrite(led2, LOW);
    digitalWrite(led3, HIGH);
    delay(100);

    digitalWrite(led3, LOW);
    digitalWrite(led4, HIGH);
    delay(100);

    digitalWrite(led4, LOW);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
  }
}
