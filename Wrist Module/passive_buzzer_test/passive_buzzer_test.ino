#define BUZZER_PIN 20

void setup() {
  ledcAttach(BUZZER_PIN, 2000, 8); // ESP32 Arduino Core 3.x
}

void loop() {
  ledcWrite(BUZZER_PIN, 128);  // 50% duty cycle
  delay(1000);

  ledcWrite(BUZZER_PIN, 0);
  delay(1000);
}