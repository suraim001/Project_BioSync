bool deviceConnected = false;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *) {
    deviceConnected = true;
  }

  void onDisconnect(BLEServer *server) {
    deviceConnected = false;

    server->startAdvertising();

    Serial.println("Client Disconnected");
  }
};

void initBLE() {
  // BLE Initialization
  BLEDevice::init("BioSync-Ring");
  BLEDevice::setMTU(247);

  BLEServer *server =
    BLEDevice::createServer();

  BLEService *service =
    server->createService(SERVICE_UUID);

  server->setCallbacks(
    new MyServerCallbacks());

  pCharacteristic =
    service->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);

  pCharacteristic->addDescriptor(
    new BLE2902());

  service->start();

  BLEAdvertising *advertising =
    BLEDevice::getAdvertising();

  advertising->start();

  Serial.println("BLE Ready");
}

void sendBLE(String payload) {
  if (!deviceConnected)
    return;

  pCharacteristic->setValue(
    payload.c_str());

  pCharacteristic->notify();
}