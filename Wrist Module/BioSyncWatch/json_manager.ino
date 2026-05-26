String buildSystemJson() {
  StaticJsonDocument<1024> doc;

  // Ring Data
  doc["finger_present"] =
    ring.fingerPresent;

  doc["heart_rate"] =
    ring.heartRate;

  doc["spo2"] =
    ring.spo2;

  doc["temperature"] =
    ring.temperature;

  doc["signal_quality"] =
    ring.signalQuality;

  doc["quality"] =
    ring.quality;

  // Ring Battery
  doc["ring_battery"] =
    ring.batteryPercent;

  doc["ring_voltage"] =
    ring.batteryVoltage;

  // Watch Battery
  doc["watch_battery"] =
    status.watchPercent;

  doc["watch_voltage"] =
    status.watchVoltage;

  // GPS
  doc["gps_valid"] =
    gps.valid;

  doc["latitude"] =
    gps.latitude;

  doc["longitude"] =
    gps.longitude;

  doc["satellites"] =
    gps.satellites;

  doc["speed"] =
    gps.speed;

  doc["hdop"] =
    gps.hdop;

  // Motion
  doc["ax"] =
    motion.ax;

  doc["ay"] =
    motion.ay;

  doc["az"] =
    motion.az;

  doc["gx"] =
    motion.gx;

  doc["gy"] =
    motion.gy;

  doc["gz"] =
    motion.gz;

  doc["accel"] =
    motion.totalAccel;

  doc["fall"] =
    motion.fallDetected;

  // Status
  doc["ble"] =
    status.bleConnected;

  doc["gps"] =
    status.gpsConnected;

  doc["imu"] =
    status.imuConnected;

  // doc["backend"] =
  //     status.backendConnected;

  doc["uptime"] =
    status.uptime;

  String json;

  serializeJson(
    doc,
    json);

  // Serial.print("JSON Length: ");
  // Serial.println(json.length());

  return json;
}

void sendSystemData() {
  static unsigned long lastSend = 0;

  if (millis() - lastSend < 1000)
    return;

  String payload =
    buildSystemJson();

  Serial.println(payload);

  sendToPhone(payload);

  lastSend = millis();
}