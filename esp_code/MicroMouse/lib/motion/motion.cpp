#include "motion.h"

bool stop_flag = false;
unsigned char motor_start_speed = 0;

void motion_init()
{
    pinMode(MOTOR1_1, OUTPUT);
    pinMode(MOTOR1_2, OUTPUT);
    pinMode(MOTOR2_1, OUTPUT);
    pinMode(MOTOR2_2, OUTPUT);
}

void move_forward()
{
    //steady_start();
    // analogWrite(MOTOR1_1, 200);
    // analogWrite(MOTOR1_2, 0);
    // analogWrite(MOTOR2_1, 200);
    // analogWrite(MOTOR2_2, 0);

    digitalWrite(MOTOR1_1, HIGH);
    digitalWrite(MOTOR1_2, LOW);
    digitalWrite(MOTOR2_1, HIGH);
    digitalWrite(MOTOR2_2, LOW);
}

void move_backward()
{
    //steady_start();
    digitalWrite(MOTOR1_1, LOW);
    digitalWrite(MOTOR1_2, HIGH);
    digitalWrite(MOTOR2_1, LOW);
    digitalWrite(MOTOR2_2, HIGH);
}

void turn_left(float val)
{
    //steady_start();
    digitalWrite(MOTOR1_1, LOW);
    analogWrite(MOTOR1_2, val);
    analogWrite(MOTOR2_1, val);
    digitalWrite(MOTOR2_2, LOW);
}

void turn_right(float val)
{
    //steady_start();
    analogWrite(MOTOR1_1, val);
    digitalWrite(MOTOR1_2, LOW);
    digitalWrite(MOTOR2_1, LOW);
    analogWrite(MOTOR2_2, val);
}

void stop()
{
    digitalWrite(MOTOR1_1, LOW);
    digitalWrite(MOTOR1_2, LOW);
    digitalWrite(MOTOR2_1, LOW);
    digitalWrite(MOTOR2_2, LOW);
    stop_flag = true;
}

// void steady_start()
// {
//     if(stop_flag)
//     {
//         analogWrite(MOTOR_SPEED_CONTROL1, motor_start_speed);
//         analogWrite(MOTOR_SPEED_CONTROL2, motor_start_speed);
//         motor_start_speed += 51;
//         if (motor_start_speed == 255)
//         {
//             motor_start_speed = 0;
//             stop_flag = false;
//         }
//     }

//     else
//     {
//         analogWrite(MOTOR_SPEED_CONTROL1, 255);
//         analogWrite(MOTOR_SPEED_CONTROL2, 255);
//     }
//}