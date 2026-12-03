#include "init.h"
#include "log.h"

void setup() 
{
    init();
    i2cScanner();
    //generate_maze();
    //print_maze();
}


void loop() 
{
    log();
    // move_backward();
    // delay(2000);
    // turn_right(200);
    // delay(1000);
    // stop();
    // delay(1000);

    
}