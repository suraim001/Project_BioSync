
BLEAdvertisedDevice* myDevice = nullptr;

BLERemoteCharacteristic* pRemoteCharacteristic = nullptr;

BLECharacteristic* phoneCharacteristic;


bool doConnect = false;


BLEServer* phoneServer;

BLEClient* pClient = nullptr;

void notifyCallback(
  BLERemoteCharacteristic* characteristic,
  uint8_t* pData,
  size_t length,
  bool isNotify) {
  String jsonData = "";

  for (size_t i = 0; i < length; i++) {
    jsonData += (char)pData[i];
  }

  Serial.println(jsonData);

  StaticJsonDocument<512> doc;

  DeserializationError error =
    deserializeJson(doc, jsonData);

  if (error) {
    Serial.println("JSON Parse Error");
    return;
  }

  ring.fingerPresent =
    doc["finger_present"];

  ring.temperature =
    doc["temperature"];

  ring.heartRate =
    doc["heart_rate"];

  ring.spo2 =
    doc["spo2"] | 0;

  ring.batteryVoltage =
    doc["battery_voltage"] | 0.0;

  ring.batteryPercent =
    doc["battery_percent"] | 0;

  ring.signalQuality =
    doc["signal_quality"];

  ring.quality =
    doc["quality"].as<String>();

  ring.uptime =
    doc["uptime_ms"];
}

class PhoneCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    Serial.println(
      "Phone Connected");

    status.phoneConnected = true;
  }

  void onDisconnect(BLEServer* pServer) {
    status.phoneConnected = false;

    Serial.println(
      "Phone Disconnected");

    BLEDevice::startAdvertising();
  }
};

class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice device) {
    if (device.getName() == "BioSync-Ring") {
      Serial.println(
        "BioSync Ring Found");

      myDevice =
        new BLEAdvertisedDevice(device);

      doConnect = true;

      BLEDevice::getScan()->stop();
    }
  }
};


bool connectToRing() {
  Serial.println("Connecting...");

  pClient =
    BLEDevice::createClient();

  if (!pClient->connect(myDevice)) {
    Serial.println("Connection Failed");

    return false;
  }

  pClient->setMTU(247);

  BLERemoteService* service =
    pClient->getService(
      SERVICE_UUID);

  if (service == nullptr) {
    Serial.println(
      "Service Missing");

    return false;
  }

  pRemoteCharacteristic =
    service->getCharacteristic(
      CHARACTERISTIC_UUID);

  if (pRemoteCharacteristic == nullptr) {
    Serial.println(
      "Characteristic Missing");

    return false;
  }

  pRemoteCharacteristic
    ->registerForNotify(
      notifyCallback);

  status.bleConnected = true;

  Serial.println(
    "BLE Connected");

  return true;
}

void initPhoneBLE() {
  BLEDevice::setMTU(517);

  BLEServer* server =
    BLEDevice::createServer();

  server->setCallbacks(
    new PhoneCallbacks());

  BLEService* service =
    server->createService(
      PHONE_SERVICE_UUID);

  phoneCharacteristic =
    service->createCharacteristic(
      PHONE_CHARACTERISTIC_UUID,
      BLECharacteristic::
        PROPERTY_NOTIFY);

  service->start();

  BLEAdvertising* adv =
    BLEDevice::getAdvertising();

  adv->start();
}

void initBLE() {
  BLEDevice::init("BioSyncWatch");

  BLEScan* scan =
    BLEDevice::getScan();

  scan->setAdvertisedDeviceCallbacks(
    new MyAdvertisedDeviceCallbacks());

  scan->setActiveScan(true);

  scan->start(5, true);

  Serial.println("Scanning...");
}

void updateBLE() {
  if (doConnect) {
    connectToRing();

    doConnect = false;
  }

  if (status.bleConnected) {
    if (!pClient->isConnected()) {
      Serial.println(
        "BLE Lost");

      status.bleConnected = false;

      BLEDevice::getScan()
        ->start(5, true);
    }
  }

  else if (!doConnect) {
    static unsigned long lastScanCheck = 0;
    if (millis() - lastScanCheck > 6000) {
      BLEDevice::getScan()->start(5, true);
      lastScanCheck = millis();
    }
  }
}

void sendToPhone(String json) {
  if (!status.phoneConnected)
    return;

  phoneCharacteristic
    ->setValue(
      json.c_str());

  phoneCharacteristic
    ->notify();
}