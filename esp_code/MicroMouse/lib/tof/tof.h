#ifndef TOF_H
#define TOF_H

#include <Adafruit_VL6180X.h>
#include <VL53L1X.h>
#include <VL53L0X.h>

#define SHUT_PIN_1 19
#define SHUT_PIN_2 23
#define SHUT_PIN_3 18

#define TOF1_ADDR 0x28
#define TOF2_ADDR 0x29
#define TOF_FRONTAL_ADDR 0x30 

void tof_init();
float tof_reading(int i);
float frontal_tof_reading();
void i2cScanner();
 

#endif