#include "config.h"
#include "function_prototypes.h"
#include "data_types.h"
#include <Wire.h>
#include <ArduinoJson.h>
#include <Adafruit_MLX90614.h>
#include <spo2_algorithm.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#include "MAX30105.h"
#include "heartRate.h"

HealthData health;
BatteryData battery;
SystemData systemData;

BLECharacteristic *pCharacteristic;

MAX30105 particleSensor;
Adafruit_MLX90614 mlx;


void setup() {
  Serial.begin(115200);

  Serial.println("BioSync Ring V1");

  initSensors();

  initBLE();

  initBattery();
  
}

void loop() {

  updateHeartRate();

  updateSpo2();

  updateTemperature();

  updateBattery();

  systemData.uptime = millis();

  sendJson();

}