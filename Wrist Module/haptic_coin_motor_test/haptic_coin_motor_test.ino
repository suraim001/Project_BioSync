#define MOTOR_PIN 21

void setup() {
  pinMode(MOTOR_PIN, OUTPUT);
}

void loop() {
  digitalWrite(MOTOR_PIN, HIGH);
  delay(500);

  digitalWrite(MOTOR_PIN, LOW);
  delay(500);
}