#ifndef IMU_H
#define IMU_H

#include "filter.h"
#include <Adafruit_MPU6050.h>

#define IMU_ADDR 0x68


float imu_reading();
bool imu_init();

#endif