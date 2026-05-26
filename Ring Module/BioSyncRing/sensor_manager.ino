

void initSensors() {

  Wire.begin(SDA_PIN, SCL_PIN);
  // Sensor Initialization
  if (!mlx.begin()) {
    Serial.println("MLX90614 not detected");
    while (1)
      ;
  }

  if (!particleSensor.begin(Wire)) {
    Serial.println("MAX30102 not detected");
    while (1)
      ;
  }

  particleSensor.setup();

  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeGreen(0);

  memset(rates, 0, sizeof(rates));

  Serial.println("Sensors Ready");
}
