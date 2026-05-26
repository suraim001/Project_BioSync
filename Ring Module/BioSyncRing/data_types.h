#ifndef DATA_TYPES_H
#define DATA_TYPES_H

struct HealthData
{
    bool fingerPresent = false;

    float temperature = 0;

    int heartRate = 0;

    int32_t spo2 = 0;

    int8_t spo2Valid =0;

    int signalQuality = 0;

    String quality = "BAD";
};

struct BatteryData
{
    float voltage = 0;

    int percentage = 0;

    bool charging = false;
};

struct SystemData
{
    unsigned long uptime = 0;
};

extern HealthData health;
extern BatteryData battery;
extern SystemData systemData;


extern byte rates[RATE_SIZE];

#endif