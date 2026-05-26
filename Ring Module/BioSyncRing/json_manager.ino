void sendJson() {
  static unsigned long lastSend = 0;

  if (millis() - lastSend < 1000)
    return;

  StaticJsonDocument<256> doc;

  doc["device"] =
    "biosync_ring";

  doc["finger_present"] =
    health.fingerPresent;

  doc["temperature"] =
    health.temperature;

  doc["heart_rate"] =
    health.heartRate;

  if (health.spo2Valid)
    doc["spo2"] =
      health.spo2;
  else
    doc["spo2"] =
      nullptr;

  doc["signal_quality"] =
    health.signalQuality;

  doc["quality"] =
    health.quality;

  doc["battery_voltage"] =
    round(battery.voltage * 100)/100.0;

  doc["battery_percent"] =
    battery.percentage;

  doc["uptime_ms"] =
    systemData.uptime;

  String json;

  serializeJson(doc, json);

  Serial.println(json);

  sendBLE(json);

  lastSend = millis();
}