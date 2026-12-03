//#ifndef MOTION_H
#define MOTION_H

#include <Arduino.h>

#define MOTOR1_1 12
#define MOTOR1_2 13
#define MOTOR2_1 27
#define MOTOR2_2 14
#define MOTOR_FAULT 26

void motion_init();
void move_forward();
void move_backward();
void turn_left(float val);
void turn_right(float val);
void stop();
//void steady_start();



//#endif