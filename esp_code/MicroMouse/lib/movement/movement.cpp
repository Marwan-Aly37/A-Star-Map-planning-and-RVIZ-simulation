#include "movement.h"


float init_yaw;
float new_yaw = 0.00;
float init_distance;
float new_distance = 0.00;
float error;
float previous_error = 0.00;
float integral = 0.00;
float derivative;
float KP,KI,KD; 
double time_prev = 0.00;
double time_curr = 0.00;

void turn(bool dir)
{  
    if(dir == 0)
    {   
        init_yaw = imu_reading();

        while((fabs(init_yaw - new_yaw) < TURN_THRESHOLD))
        {
            turn_right(pid(new_yaw, init_yaw + TURN_THRESHOLD));
            new_yaw = imu_reading();
        }
        mouse.direction = (mouse.direction + 1) % 4;
        float previous_error = 0.00;
        float integral = 0.00;
    }

    
    else if(dir == 1)
    {
        init_yaw = imu_reading();

        while((fabs(init_yaw - new_yaw) < TURN_THRESHOLD))
        {
            turn_left(pid(new_yaw, init_yaw + TURN_THRESHOLD));
            new_yaw = imu_reading();
        }
        mouse.direction = (mouse.direction - 1) % 4;
        float previous_error = 0.00;
        float integral = 0.00;
    }
    stop();
}

void move_oneTile()
{
    init_distance = frontal_tof_reading();

    while((fabs(init_distance - new_distance) < TILE_THRESHOLD))
    {
        move_forward();
        new_distance = frontal_tof_reading();
    }
} 

float pid(float currentpoint, float setpoint)
{
    time_curr = millis();
    error = setpoint - currentpoint;

    integral += (0.5 * (error + previous_error)) / (time_curr - time_prev);
    
    derivative = (error - previous_error) / (time_curr - time_prev);
    
    pid_adapt(error, integral);

    double output = (KP * error) + (KI * integral) + (KD * derivative);

    previous_error = error;
    time_prev = time_curr;
    output = min(max(output, 0.00), 255.00);
    return output;
}


void pid_adapt(float error, float integral)
{
    if(error >= ERROR_THRESHOLD)
    {
        KP *= 1.1;
        KI = 0.00;
    }
    
    else
    {
        KP *= 0.9;
        KI = 2.00;
    }
    

    if (integral >= INTEGRAL_THRESHOLD)
    {
        KD *= 1.1;
        KI *= 0.9;
    }

    else
    {
        KD *= 0.9;
        KI *= 1.1;
    }
}




