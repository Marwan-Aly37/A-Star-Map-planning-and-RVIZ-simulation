#include "log.h" 

void log()
{
    // bt.println("Yaw: ");
    // bt.println(imu_reading());

    // bt.print("Distance1: ");
    // bt.println(tof_reading(0));
    
    // bt.print("Front Distance: ");
    // bt.println(frontal_tof_reading());

    Serial.print("Yaw: ");
    Serial.println(imu_reading());

    Serial.print("Distance1: ");
    Serial.println(tof_reading(0));

    Serial.print("Distance2: ");
    Serial.println(tof_reading(1));

    Serial.print("Front Distance: ");
    Serial.println(frontal_tof_reading());
    //move_forward();
    //delay(5000);
    // move_backward();
    // delay(1000);
    // turn_left(100);
    // delay(1000);
    // turn_right(100);
    // delay(1000);
    // stop();
    // delay(2000);
}