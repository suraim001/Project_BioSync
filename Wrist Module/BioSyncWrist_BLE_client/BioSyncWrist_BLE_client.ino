#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <BLERemoteCharacteristic.h>
#include <ArduinoJson.h>

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcdefab-1234-5678-1234-abcdefabcdef"

BLEAdvertisedDevice* myDevice;
BLERemoteCharacteristic* pRemoteCharacteristic;

bool doConnect = false;
bool connected = false;

void notifyCallback(
  BLERemoteCharacteristic* pBLERemoteCharacteristic,
  uint8_t* pData,
  size_t length,
  bool isNotify)
{
  String jsonData = "";

  for (size_t i = 0; i < length; i++)
  {
    jsonData += (char)pData[i];
  }

  Serial.println("==============");
  Serial.println("RAW JSON:");
  Serial.println(jsonData);

  StaticJsonDocument<512> doc;

  DeserializationError error =
      deserializeJson(doc, jsonData);

  if (error)
  {
    Serial.println("JSON Parse Failed");
    return;
  }

  bool fingerPresent =
      doc["finger_present"];

  float temperature =
      doc["temperature"];

  int heartRate =
      doc["heart_rate"];

  int spo2 =
      doc["spo2"] | 0;

  int quality =
      doc["signal_quality"];
  
  String qualityLabel =
      doc["quality"];
  
  long uptime = 
      doc["uptime_ms"];

  Serial.println("Parsed Data:");

  Serial.print("Finger: ");
  Serial.println(fingerPresent);

  Serial.print("Temp: ");
  Serial.println(temperature);

  Serial.print("HR: ");
  Serial.println(heartRate);

  Serial.print("SpO2: ");
  Serial.println(spo2);

  Serial.print("SignalQuality: ");
  Serial.println(quality);

  Serial.print("QualityLabel: ");
  Serial.println(qualityLabel);

  Serial.print("Uptime_ms: ");
  Serial.println(uptime);

}

class MyAdvertisedDeviceCallbacks:
  public BLEAdvertisedDeviceCallbacks
{
  void onResult(BLEAdvertisedDevice device)
  {
    if (device.getName() == "BioSync-Ring")
    {
      Serial.println("BioSync Ring Found");

      myDevice =
        new BLEAdvertisedDevice(device);

      doConnect = true;

      BLEDevice::getScan()->stop();
    }
  }
};

bool connectToServer()
{
  BLEClient* pClient =
      BLEDevice::createClient();

  Serial.println("Connecting...");

  if (!pClient->connect(myDevice))
  {
    return false;
  }

  pClient->setMTU(247);

  Serial.print("MTU = ");
  Serial.println(pClient->getMTU());

  BLERemoteService* pRemoteService =
      pClient->getService(SERVICE_UUID);

  if (pRemoteService == nullptr)
  {
    return false;
  }

  pRemoteCharacteristic =
      pRemoteService->getCharacteristic(
          CHARACTERISTIC_UUID);

  if (pRemoteCharacteristic == nullptr)
  {
    return false;
  }

  pRemoteCharacteristic->registerForNotify(
      notifyCallback);

  connected = true;

  Serial.println("Connected!");
  return true;
}

void setup()
{
  Serial.begin(115200);

  BLEDevice::init("");

  BLEScan* pBLEScan =
      BLEDevice::getScan();

  pBLEScan->setAdvertisedDeviceCallbacks(
      new MyAdvertisedDeviceCallbacks());

  pBLEScan->setActiveScan(true);

  pBLEScan->start(0, false);

  Serial.println("Scanning...");
}

void loop()
{
  if (doConnect)
  {
    if (connectToServer())
    {
      Serial.println("Ready");
    }

    doConnect = false;
  }
}