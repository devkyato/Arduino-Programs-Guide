const int ledLeft = 2;
const int ledForward = 4;
const int ledRight = 7;
const int ledReverse = 8;

const int motorPin1B = 10;
const int motorPin2B = 11;
const int motorPin1A = 5;
const int motorPin2A = 6;

char switchState = 'X';

void setup() {
  Serial.begin(9600);

  pinMode(ledLeft, OUTPUT);
  pinMode(ledForward, OUTPUT);
  pinMode(ledRight, OUTPUT);
  pinMode(ledReverse, OUTPUT);

  pinMode(motorPin1B, OUTPUT);
  pinMode(motorPin2B, OUTPUT);
  pinMode(motorPin1A, OUTPUT);
  pinMode(motorPin2A, OUTPUT);
}

void loop() {
  if (Serial.available() > 0) {
    switchState = Serial.read();
  }

  switch (switchState) {
    case 'F':
      Serial.println("Bluetooth app character code: F | Direction: Forward");

      digitalWrite(ledLeft, LOW);
      digitalWrite(ledForward, HIGH);
      digitalWrite(ledRight, LOW);
      digitalWrite(ledReverse, LOW);

      digitalWrite(motorPin1B, HIGH);
      digitalWrite(motorPin2B, LOW);
      digitalWrite(motorPin1A, LOW);
      digitalWrite(motorPin2A, HIGH);
      break;

    case 'L':
      Serial.println("Bluetooth app character code: L | Direction: Left");

      digitalWrite(ledLeft, HIGH);
      digitalWrite(ledForward, LOW);
      digitalWrite(ledRight, LOW);
      digitalWrite(ledReverse, LOW);

      digitalWrite(motorPin1B, LOW);
      digitalWrite(motorPin2B, HIGH);
      digitalWrite(motorPin1A, LOW);
      digitalWrite(motorPin2A, HIGH);
      break;

    case 'R':
      Serial.println("Bluetooth app character code: R | Direction: Right");

      digitalWrite(ledLeft, LOW);
      digitalWrite(ledForward, LOW);
      digitalWrite(ledRight, HIGH);
      digitalWrite(ledReverse, LOW);

      digitalWrite(motorPin1B, HIGH);
      digitalWrite(motorPin2B, LOW);
      digitalWrite(motorPin1A, HIGH);
      digitalWrite(motorPin2A, LOW);
      break;

    case 'B':
      Serial.println("Bluetooth app character code: B | Direction: Reverse");

      digitalWrite(ledLeft, HIGH);
      digitalWrite(ledForward, HIGH);
      digitalWrite(ledRight, HIGH);
      digitalWrite(ledReverse, HIGH);
      delay(300);

      digitalWrite(ledLeft, LOW);
      digitalWrite(ledForward, LOW);
      digitalWrite(ledRight, LOW);
      digitalWrite(ledReverse, LOW);
      delay(300);

      digitalWrite(motorPin1B, LOW);
      digitalWrite(motorPin2B, HIGH);
      digitalWrite(motorPin1A, HIGH);
      digitalWrite(motorPin2A, LOW);
      break;

    default:
      digitalWrite(ledLeft, LOW);
      digitalWrite(ledForward, LOW);
      digitalWrite(ledRight, LOW);
      digitalWrite(ledReverse, LOW);

      digitalWrite(motorPin1B, LOW);
      digitalWrite(motorPin2B, LOW);
      digitalWrite(motorPin1A, LOW);
      digitalWrite(motorPin2A, LOW);
      break;
  }
}
