const int ledPinForward = 2;
const int ledPinLeft = 4;
const int ledPinRight = 7;
const int ledPinBackward = 8;
const int ledPinSpeed = 11;
const int ledPinStatus = 13;

const int motorPin1B = 3;
const int motorPin2B = 5;
const int motorPin1A = 6;
const int motorPin2A = 9;

const int buttonPin = 12;
const int potPin = A0;

char btCommand = 'S';
int speedValue = 0;

void stopMotors() {
  analogWrite(motorPin1A, 0);
  analogWrite(motorPin2A, 0);
  analogWrite(motorPin1B, 0);
  analogWrite(motorPin2B, 0);
}

void setDirectionLeds(bool forwardOn, bool leftOn, bool rightOn, bool backwardOn) {
  digitalWrite(ledPinForward, forwardOn ? HIGH : LOW);
  digitalWrite(ledPinLeft, leftOn ? HIGH : LOW);
  digitalWrite(ledPinRight, rightOn ? HIGH : LOW);
  digitalWrite(ledPinBackward, backwardOn ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(ledPinForward, OUTPUT);
  pinMode(ledPinLeft, OUTPUT);
  pinMode(ledPinRight, OUTPUT);
  pinMode(ledPinBackward, OUTPUT);
  pinMode(ledPinSpeed, OUTPUT);
  pinMode(ledPinStatus, OUTPUT);

  pinMode(motorPin1B, OUTPUT);
  pinMode(motorPin2B, OUTPUT);
  pinMode(motorPin1A, OUTPUT);
  pinMode(motorPin2A, OUTPUT);

  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  if (Serial.available() > 0) {
    btCommand = Serial.read();
  }

  speedValue = map(analogRead(potPin), 0, 1023, 0, 255);

  // INPUT_PULLUP means the button reads LOW when pressed.
  if (digitalRead(buttonPin) == LOW) {
    stopMotors();

    digitalWrite(ledPinForward, HIGH);
    digitalWrite(ledPinLeft, HIGH);
    digitalWrite(ledPinRight, HIGH);
    digitalWrite(ledPinBackward, HIGH);
    analogWrite(ledPinSpeed, 255);
    digitalWrite(ledPinStatus, HIGH);
    delay(300);

    digitalWrite(ledPinForward, LOW);
    digitalWrite(ledPinLeft, LOW);
    digitalWrite(ledPinRight, LOW);
    digitalWrite(ledPinBackward, LOW);
    analogWrite(ledPinSpeed, 0);
    digitalWrite(ledPinStatus, LOW);
    delay(300);

    Serial.println("Bluetooth app character code: --- | Mode: EMERGENCY | Direction: STOP | Speed: 0");
    return;
  }

  String direction = "Stop";

  if (btCommand == 'F') {
    direction = "Forward";

    analogWrite(motorPin1B, 0);
    analogWrite(motorPin2B, speedValue);
    analogWrite(motorPin1A, speedValue);
    analogWrite(motorPin2A, 0);

    setDirectionLeds(true, false, false, false);
  } else if (btCommand == 'B') {
    direction = "Backward";

    analogWrite(motorPin1B, speedValue);
    analogWrite(motorPin2B, 0);
    analogWrite(motorPin1A, 0);
    analogWrite(motorPin2A, speedValue);

    setDirectionLeds(false, false, false, true);
  } else if (btCommand == 'L') {
    direction = "Left";

    analogWrite(motorPin1B, 0);
    analogWrite(motorPin2B, speedValue);
    analogWrite(motorPin1A, 0);
    analogWrite(motorPin2A, speedValue);

    setDirectionLeds(false, true, false, false);
  } else if (btCommand == 'R') {
    direction = "Right";

    analogWrite(motorPin1B, speedValue);
    analogWrite(motorPin2B, 0);
    analogWrite(motorPin1A, speedValue);
    analogWrite(motorPin2A, 0);

    setDirectionLeds(false, false, true, false);
  } else {
    stopMotors();
    setDirectionLeds(false, false, false, false);
  }

  if (speedValue < 85) {
    analogWrite(ledPinSpeed, 0);
  } else if (speedValue < 170) {
    analogWrite(ledPinSpeed, 128);
  } else {
    analogWrite(ledPinSpeed, 255);
  }

  digitalWrite(ledPinStatus, HIGH);

  Serial.print("Bluetooth app character code: ");
  Serial.print(btCommand);
  Serial.print(" | Mode: Normal | Direction: ");
  Serial.print(direction);
  Serial.print(" | Speed: ");
  Serial.println(speedValue);

  delay(100);
}
