#include "filter.h"

float difference = 0.0;

float reduce_noise(float reading,float threshold)
{   
    static float prev_reading = 0.0;
    difference = fabs(reading-prev_reading);
    if (difference <= threshold)
    {
        return prev_reading;
    }

    else
    {
        prev_reading = reading;
        return reading;
    }
}
