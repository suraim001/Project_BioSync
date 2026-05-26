#include "config.h"
#include "data_types.h"
#include "function_prototypes.h"

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <BLERemoteCharacteristic.h>

#include <ArduinoJson.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <TinyGPS++.h>

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

HardwareSerial GPSSerial(1);

TinyGPSPlus gpsParser;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1);

RingData ring;
GPSData gps;
MotionData motion;
SystemStatus status;


void setup() {
  Serial.begin(115200);

  initDisplay();

  initBLE();

  initPhoneBLE();

  initGPS();

  initMPU();

  initAlerts();

  initBattery();

  // initWiFi();

  // initBackend();
}

void loop() {
  updateBLE();

  updateGPS();
  // printGPS();

  updateMPU();
  // printMotion();

  updateAlerts();

  updateBattery();

  sendSystemData();

  status.uptime = millis();

  updateDisplay();



  // updateBackend();
}