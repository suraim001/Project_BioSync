float getFilteredTemperature() {
  float sum = 0;

  for (int i = 0; i < 5; i++) {
    sum += mlx.readObjectTempC();

    delay(5);
  }

  return sum / 5.0;
}

void updateTemperature() {
  static unsigned long lastRead = 0;

  if (millis() - lastRead < 1000)
    return;

  if (health.fingerPresent) {
    health.temperature =
      getFilteredTemperature();
  }

  lastRead = millis();
}