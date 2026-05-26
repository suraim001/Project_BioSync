#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

BLECharacteristic *pCharacteristic;

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcdefab-1234-5678-1234-abcdefabcdef"

void setup()
{
  Serial.begin(115200);

  BLEDevice::init("BioSync-Ring");

  BLEServer *server = BLEDevice::createServer();

  BLEService *service =
    server->createService(SERVICE_UUID);

  pCharacteristic =
    service->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ |
      BLECharacteristic::PROPERTY_NOTIFY
    );

  pCharacteristic->addDescriptor(new BLE2902());

  service->start();

  BLEAdvertising *advertising =
    BLEDevice::getAdvertising();

  advertising->start();

  Serial.println("Advertising...");
}

void loop()
{
  static int counter = 0;

  String msg = "BioSync Test " + String(counter++);

  pCharacteristic->setValue(msg.c_str());
  pCharacteristic->notify();

  Serial.println(msg);

  delay(1000);
}