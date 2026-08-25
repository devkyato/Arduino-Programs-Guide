constexpr uint8_t kHeartbeatPin = LED_BUILTIN;
constexpr uint32_t kHeartbeatIntervalMs = 500;
constexpr uint32_t kCommandTimeoutMs = 3000;
uint32_t lastHeartbeatAt = 0;
uint32_t lastCommandAt = 0;
bool heartbeatOn = false;

void setup() {
  Serial.begin(9600);
  pinMode(kHeartbeatPin, OUTPUT);
  lastCommandAt = millis();
}

void loop() {
  const uint32_t now = millis();
  if (now - lastHeartbeatAt >= kHeartbeatIntervalMs) {
    lastHeartbeatAt = now;
    heartbeatOn = !heartbeatOn;
    digitalWrite(kHeartbeatPin, heartbeatOn ? HIGH : LOW);
  }
  if (Serial.available() > 0) {
    Serial.read();
    lastCommandAt = now;
  }
  if (now - lastCommandAt >= kCommandTimeoutMs) {
    digitalWrite(kHeartbeatPin, LOW);
    heartbeatOn = false;
  }
}
