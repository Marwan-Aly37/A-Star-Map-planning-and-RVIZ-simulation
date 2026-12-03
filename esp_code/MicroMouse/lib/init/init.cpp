#include "init.h"

void init()
{
    delay(50);
    Serial.begin(115200);
    Serial.println("Boot reason: " + String(esp_reset_reason()));
    Wire.begin(21,22,100000);
    tof_init();
    imu_init();
    //init_maze();
    motion_init();
    delay(1);
}
