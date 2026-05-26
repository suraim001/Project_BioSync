void initBattery() {
  analogSetPinAttenuation(
    BATTERY_PIN,
    ADC_11db);

  analogReadResolution(12);
}

void updateBattery() {
  static unsigned long lastRead = 0;

  if (millis() - lastRead < 5000)
    return;

  int raw =
    analogRead(BATTERY_PIN);

  float adcVoltage =
    raw * 3.3 / 4095.0;

  battery.voltage =
    adcVoltage * 2.0 * BATTERY_CALIBRATION;

  battery.percentage =
    map(
      battery.voltage * 100,
      330,
      420,
      0,
      100);

  battery.percentage =
    constrain(
      battery.percentage,
      0,
      100);

  lastRead = millis();
}