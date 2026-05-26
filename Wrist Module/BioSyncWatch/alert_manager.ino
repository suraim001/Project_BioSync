void initAlerts()
{
    pinMode(
        BUZZER_PIN,
        OUTPUT);

    pinMode(
        MOTOR_PIN,
        OUTPUT);

    digitalWrite(
        BUZZER_PIN,
        LOW);

    digitalWrite(
        MOTOR_PIN,
        LOW);
}

void beepShort()
{
    digitalWrite(
        BUZZER_PIN,
        HIGH);

    delay(100);

    digitalWrite(
        BUZZER_PIN,
        LOW);
}

void beepEmergency()
{
    for(int i=0;i<3;i++)
    {
        digitalWrite(
            BUZZER_PIN,
            HIGH);

        delay(150);

        digitalWrite(
            BUZZER_PIN,
            LOW);

        delay(150);
    }
}

void vibrateShort()
{
    digitalWrite(
        MOTOR_PIN,
        HIGH);

    delay(300);

    digitalWrite(
        MOTOR_PIN,
        LOW);
}

void vibrateLong()
{
    digitalWrite(
        MOTOR_PIN,
        HIGH);

    delay(1000);

    digitalWrite(
        MOTOR_PIN,
        LOW);
}

void updateAlerts()
{
    static unsigned long lastAlert = 0;

    if(millis()-lastAlert < 10000)
        return;

    if(motion.fallDetected)
    {
        beepEmergency();

        vibrateLong();

        lastAlert = millis();

        return;
    }

    if(ring.fingerPresent)
    {
        if(ring.spo2 > 0 &&
           ring.spo2 < 92)
        {
            beepShort();

            vibrateShort();

            lastAlert = millis();

            return;
        }

        if(ring.heartRate > 130)
        {
            beepShort();

            vibrateShort();

            lastAlert = millis();
        }
    }
}