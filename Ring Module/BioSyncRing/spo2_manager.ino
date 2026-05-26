uint32_t irBuffer[BUFFER_SIZE];
uint32_t redBuffer[BUFFER_SIZE];

int32_t hrFromSpo2;
int8_t validHRFromSpo2;

unsigned long lastSpo2Calc = 0;

void updateSpo2() {
  //----------------------------------
  // SpO2 Calculation Every 4 Seconds
  //----------------------------------

  if (millis() - lastSpo2Calc > 4000) {
    if (health.fingerPresent) {
      for (byte i = 0; i < BUFFER_SIZE; i++) {
        while (!particleSensor.available()) {
          particleSensor.check();
        }

        redBuffer[i] = particleSensor.getRed();
        irBuffer[i] = particleSensor.getIR();

        particleSensor.nextSample();
      }

      maxim_heart_rate_and_oxygen_saturation(
        irBuffer,
        BUFFER_SIZE,
        redBuffer,
        &health.spo2,
        &health.spo2Valid,
        &hrFromSpo2,
        &validHRFromSpo2);
    }

    lastSpo2Calc = millis();
  }
}