#include <TinyGPSPlus.h>

TinyGPSPlus gps;

#define GPS_RX 18
#define GPS_TX 19

HardwareSerial GPS(1);

void setup() {
  Serial.begin(115200);

  GPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  Serial.println("GPS Test Started");
  Serial.println("Waiting for GPS data...");
}

void loop() {
  while (GPS.available()) {
    char c = GPS.read();

    Serial.write(c);     // Raw NMEA data

    gps.encode(c);
  }
}