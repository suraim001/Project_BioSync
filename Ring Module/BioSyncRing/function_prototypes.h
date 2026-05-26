#ifndef FUNCTION_PROTOTYPES_H
#define FUNCTION_PROTOTYPES_H

void initSensors();
void initBLE();
void initBattery();

void updateHeartRate();
void updateSpo2();
void updateTemperature();
void updateBattery();

void sendJson();
void sendBLE(String payload);

#endif