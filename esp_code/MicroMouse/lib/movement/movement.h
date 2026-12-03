#ifndef Motion_H
#define MOTION_H

#include "motion.h"
#include "imu.h"
#include "tof.h"
#include "mapping.h"

#define TURN_THRESHOLD 90.00
#define TILE_THRESHOLD 18.00
#define ERROR_THRESHOLD 100.00
#define INTEGRAL_THRESHOLD 10.00

void turn(bool dir);
void move_oneTile();
float pid(float currentpoint, float setpoint);
void pid_adapt(float error, float integral);

#endif