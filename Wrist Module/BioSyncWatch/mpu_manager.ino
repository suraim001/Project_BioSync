unsigned long stillnessStart = 0;


void detectFall()
{
    if(motion.totalAccel >
       FALL_ACCEL_THRESHOLD)
    {
        stillnessStart =
            millis();
    }

    if(stillnessStart != 0)
    {
        bool noMotion =
            fabs(motion.gx) < 0.2 &&
            fabs(motion.gy) < 0.2 &&
            fabs(motion.gz) < 0.2;

        if(noMotion &&
           millis()-stillnessStart >
           FALL_STILLNESS_TIME)
        {
            motion.fallDetected = true;
        }
        else
        {
            motion.fallDetected = false;
        }
    }
}

void printMotion()
{
    Serial.print("AX:");
    Serial.print(motion.ax);

    Serial.print(" AY:");
    Serial.print(motion.ay);

    Serial.print(" AZ:");
    Serial.println(motion.az);

    Serial.print("G=");
    Serial.println(
        motion.totalAccel);
}


void initMPU()
{
    if(!mpu.begin())
    {
        Serial.println(
            "MPU6050 FAIL");
        
        status.imuConnected = false;

        // while(true);
        return;
    }

    mpu.setAccelerometerRange(
        MPU6050_RANGE_8_G);

    mpu.setGyroRange(
        MPU6050_RANGE_500_DEG);

    mpu.setFilterBandwidth(
        MPU6050_BAND_21_HZ);

    status.imuConnected = true;

    Serial.println(
        "MPU6050 Ready");
}

void updateMPU()
{
    sensors_event_t accel;

    sensors_event_t gyro;

    sensors_event_t temp;

    mpu.getEvent(
        &accel,
        &gyro,
        &temp);

    motion.ax =
        accel.acceleration.x;

    motion.ay =
        accel.acceleration.y;

    motion.az =
        accel.acceleration.z;

    motion.gx =
        gyro.gyro.x;

    motion.gy =
        gyro.gyro.y;

    motion.gz =
        gyro.gyro.z;

    motion.totalAccel =
        sqrt(
          motion.ax*motion.ax +
          motion.ay*motion.ay +
          motion.az*motion.az
        ) / 9.81;

    detectFall();
}