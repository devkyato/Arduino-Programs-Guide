const int pinLow = 3;
const int pinMedium = 5;
const int pinHigh = 6;
const int motorPin1 = 10;
const int motorPin2 = 11;

char switchState = 'A';

void setup() {
  pinMode(pinLow, OUTPUT);
  pinMode(pinMedium, OUTPUT);
  pinMode(pinHigh, OUTPUT);
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    switchState = Serial.read();

    if (switchState == 'A') {
      digitalWrite(pinLow, LOW);
      digitalWrite(pinMedium, LOW);
      digitalWrite(pinHigh, LOW);
      analogWrite(motorPin1, 0);
      analogWrite(motorPin2, 0);
      Serial.println("Bluetooth app character code: A | Speed Level: OFF");
    } else if (switchState == 'B') {
      digitalWrite(pinLow, HIGH);
      digitalWrite(pinMedium, HIGH);
      digitalWrite(pinHigh, HIGH);
      analogWrite(motorPin1, 120);
      analogWrite(motorPin2, 0);
      Serial.println("Bluetooth app character code: B | Speed Level: ON");
    } else if (switchState == 'C') {
      digitalWrite(pinLow, HIGH);
      digitalWrite(pinMedium, LOW);
      digitalWrite(pinHigh, LOW);
      analogWrite(motorPin1, 170);
      analogWrite(motorPin2, 0);
      Serial.println("Bluetooth app character code: C | Speed Level: Low");
    } else if (switchState == 'D') {
      digitalWrite(pinLow, HIGH);
      digitalWrite(pinMedium, HIGH);
      digitalWrite(pinHigh, LOW);
      analogWrite(motorPin1, 200);
      analogWrite(motorPin2, 0);
      Serial.println("Bluetooth app character code: D | Speed Level: Medium");
    } else if (switchState == '1') {
      digitalWrite(pinLow, HIGH);
      digitalWrite(pinMedium, HIGH);
      digitalWrite(pinHigh, HIGH);
      analogWrite(motorPin1, 255);
      analogWrite(motorPin2, 0);
      Serial.println("Bluetooth app character code: 1 | Speed Level: High");
    }
  }
}
