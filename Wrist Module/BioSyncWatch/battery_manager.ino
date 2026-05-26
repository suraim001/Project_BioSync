void initBattery()
{
    analogSetPinAttenuation(
        WATCH_BATTERY_PIN,
        ADC_11db);

    analogReadResolution(12);
}

void updateBattery()
{
    static unsigned long lastRead = 0;

    if(millis() - lastRead < 5000)
        return;

    int raw =
        analogRead(
            WATCH_BATTERY_PIN);

    float adcVoltage =
        raw * 3.3 / 4095.0;

    status.watchVoltage =
        adcVoltage * 2.0;

    status.watchPercent =
        map(
            status.watchVoltage * 100,
            330,
            420,
            0,
            100);

    status.watchPercent =
        constrain(
            status.watchPercent,
            0,
            100);

    lastRead = millis();
}