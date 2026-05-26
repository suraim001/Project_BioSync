byte rates[RATE_SIZE];
long irValue = 0;

byte rateSpot = 0;

float avgBPM = 0;
float BPM = 0;

long lastBeat = 0;

float signalQuality(long ir) {
  float q = map(ir,
                20000,
                120000,
                0,
                100);

  return constrain(q, 0, 100);
}

String qualityLabel(int q) {
  if (q >= 80) return "EXCELLENT";
  if (q >= 60) return "GOOD";
  if (q >= 40) return "FAIR";
  return "BAD";
}

void updateHeartRate() {

  irValue = particleSensor.getIR();

  health.signalQuality = signalQuality(irValue);
  health.quality = qualityLabel(health.signalQuality);
  //----------------------------------
  // Finger Detection with Hysteresis
  //----------------------------------

  if (!health.fingerPresent && irValue > 25000) {
    health.fingerPresent = 1;
  } else if (health.fingerPresent && irValue < 15000) {
    health.fingerPresent = 0;
    health.spo2 = 0;
    health.spo2Valid = 0;
    health.heartRate = 0;
    health.temperature = 0;
  }

  //----------------------------------
  // Heart Rate (Example5 Algorithm)
  //----------------------------------

  if (health.fingerPresent) {
    if (checkForBeat(irValue)) {
      long delta = millis() - lastBeat;
      lastBeat = millis();

      BPM = 60.0 / (delta / 1000.0);

      if (BPM > 40 && BPM < 220) {
        rates[rateSpot++] = (byte)BPM;
        rateSpot %= RATE_SIZE;

        avgBPM = 0;

        for (byte i = 0; i < RATE_SIZE; i++) {
          avgBPM += rates[i];
        }

        avgBPM /= RATE_SIZE;

        health.heartRate = round(avgBPM);
      }
    }
  } else {
    avgBPM = 0;
    BPM = 0;
  }
}
