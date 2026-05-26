#ifndef DATA_TYPES_H
#define DATA_TYPES_H

struct RingData
{
    bool fingerPresent = false;

    float temperature = 0.0;

    int heartRate = 0;

    int spo2 = 0;

    float batteryVoltage = 0;

    int batteryPercent= 0;

    int signalQuality = 0;

    String quality = "UNKNOWN";

    unsigned long uptime = 0;
};

struct GPSData
{
    double latitude = 0;

    double longitude = 0;

    int satellites = 0;

    float hdop = 99.9;

    float speed = 0;

    bool valid = false;
};

struct MotionData
{
    float ax = 0;
    float ay = 0;
    float az = 0;

    float gx = 0;
    float gy = 0;
    float gz = 0;

    float totalAccel = 0;

    bool fallDetected = false;
};

struct SystemStatus
{
    bool bleConnected = false;

    bool gpsConnected = false;

    bool imuConnected = false;

    bool phoneConnected = false;
    
    float watchVoltage = 0;

    int watchPercent = 0;

    unsigned long uptime = 0;
};

extern RingData ring;
extern GPSData gps;
extern MotionData motion;
extern SystemStatus status;


#endif