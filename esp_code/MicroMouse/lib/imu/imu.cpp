#include "imu.h"


Adafruit_MPU6050 mpu_sensor;

unsigned long time_prev = 0;
unsigned long time_curr = 0;
float yaw = 0.00;


bool imu_init()
{   
    if(!mpu_sensor.begin())
    {
        Serial.println("Can't find MPU6050 sensor");
        while (1) 
        {
            delay(10);
        }
    }
    
    else
        {
            Serial.println("MPU6050 sensor found!");
            Wire.beginTransmission(IMU_ADDR);
            Wire.write(0x38);
            Wire.write(0x01);
            Wire.endTransmission();
        }

    return true;
}



float imu_reading()
{   
    time_curr = millis();
    sensors_event_t a, g,temp;
    mpu_sensor.getEvent(&a, &g,&temp);
    float dt = time_curr - time_prev;
    float yaw_rate = (g.gyro.z * 180 / PI);
    yaw += yaw_rate *(dt/1000);
    yaw = reduce_noise(yaw, 2.0);
    time_prev = time_curr;
    return yaw;
}
