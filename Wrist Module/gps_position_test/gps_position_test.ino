#include <TinyGPSPlus.h>

TinyGPSPlus gps;

#define GPS_RX 18
#define GPS_TX 19

HardwareSerial GPS(1);

void setup() {
  Serial.begin(115200);

  GPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  Serial.println("Waiting for GPS Fix...");
}

void loop() {
  while (GPS.available()) {
    gps.encode(GPS.read());
  }

  if (gps.location.isUpdated()) {

    Serial.println("----- GPS DATA -----");

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());

    Serial.print("Altitude: ");
    Serial.print(gps.altitude.meters());
    Serial.println(" m");

    Serial.print("Speed: ");
    Serial.print(gps.speed.kmph());
    Serial.println(" km/h");

    Serial.println();
  }
}