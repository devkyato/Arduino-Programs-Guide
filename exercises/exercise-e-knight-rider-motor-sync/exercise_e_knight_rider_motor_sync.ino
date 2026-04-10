const int led1 = 3;
const int led2 = 5;
const int led3 = 6;
const int led4 = 9;

const int motorPin1 = 10;
const int motorPin2 = 11;

int btValue = 1;
int ledDelay = 300;
int motorSpeed1 = 120;

void setup() {
  Serial.begin(9600);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    btValue = Serial.parseInt();

    if (btValue >= 1 && btValue <= 10) {
      ledDelay = map(btValue, 1, 10, 300, 50);
      motorSpeed1 = map(btValue, 1, 10, 120, 255);

      analogWrite(motorPin1, motorSpeed1);
      analogWrite(motorPin2, 0);

      Serial.print("Bluetooth app character code: ");
      Serial.print(btValue);
      Serial.print(" | LED Delay: ");
      Serial.print(ledDelay);
      Serial.print(" | Motor Speed: ");
      Serial.println(motorSpeed1);
    }
  }

  digitalWrite(led1, HIGH);
  delay(ledDelay);
  digitalWrite(led1, LOW);

  digitalWrite(led2, HIGH);
  delay(ledDelay);
  digitalWrite(led2, LOW);

  digitalWrite(led3, HIGH);
  delay(ledDelay);
  digitalWrite(led3, LOW);

  digitalWrite(led4, HIGH);
  delay(ledDelay);
  digitalWrite(led4, LOW);

  digitalWrite(led3, HIGH);
  delay(ledDelay);
  digitalWrite(led3, LOW);

  digitalWrite(led2, HIGH);
  delay(ledDelay);
  digitalWrite(led2, LOW);

  analogWrite(motorPin1, motorSpeed1);
  digitalWrite(motorPin2, LOW);
}
