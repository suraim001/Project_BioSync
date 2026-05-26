
void initGPS()
{
    GPSSerial.begin(
        9600,
        SERIAL_8N1,
        GPS_RX,
        GPS_TX);

    Serial.println("GPS Ready");
}

void updateGPS()
{
    while (GPSSerial.available())
    {
        gpsParser.encode(
            GPSSerial.read());
    }

    gps.valid =
        gpsParser.location.isValid();

    status.gpsConnected = gps.valid;

    if(gps.valid)
    {
        gps.latitude =
            gpsParser.location.lat();

        gps.longitude =
            gpsParser.location.lng();

        gps.satellites =
            gpsParser.satellites.value();

        gps.hdop =
            gpsParser.hdop.hdop();

        gps.speed =
            gpsParser.speed.kmph();
    }
}

void printGPS()
{
    Serial.println("GPS");

    Serial.print("Lat: ");
    Serial.println(gps.latitude,6);

    Serial.print("Lon: ");
    Serial.println(gps.longitude,6);

    Serial.print("Sat: ");
    Serial.println(gps.satellites);

    Serial.print("HDOP: ");
    Serial.println(gps.hdop);
}