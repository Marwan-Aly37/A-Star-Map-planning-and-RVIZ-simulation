#ifndef MAPPING_H
#define MAPPING_H

#include <stdint.h>
#include <stdbool.h>
#include "movement.h"
#include "tof.h"
#include "motion.h"
#include <Arduino.h>
#include <stdlib.h> 

typedef struct tile {
    bool wall_u_flag;
    bool wall_d_flag;
    bool wall_l_flag;
    bool wall_r_flag;
    bool cell_lock_flag;
    bool cell_lock_pred_flag;
    uint8_t neighbors[4]; //0-up, 1-right, 2-down, 3-left
    uint8_t id;

} tile;

typedef struct robot{
    uint8_t current_tile_id = 0;
    uint8_t direction = 0;  //0-up, 1-right, 2-down, 3-left
    uint8_t neighbor_tiles_id[4]; //0-up, 1-right, 2-down, 3-left
    
} robot;

extern tile maze[8][8];
extern robot mouse;

#define WALL_THRESHOLD 2.00

void init_maze();
void update_maze();
void update_position();
void print_maze();
void generate_maze();
#endif