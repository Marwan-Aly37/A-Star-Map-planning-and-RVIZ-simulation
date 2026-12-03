#include "mapping.h"

tile maze[8][8];
robot mouse;
float wall_distance[3];
bool init_check = true;

void init_maze()
{
    for(int i=0; i<8; i++)
    {
        for(int j=0; j<8; j++)
        {   
            if(i == 0)
            {
                maze[i][j].wall_u_flag = true;
                maze[i][j].neighbors[0] = 255;
            }
            
            else
            {
                maze[i][j].wall_u_flag = false;
                maze[i][j].neighbors[0] = maze[i - 1][j].id;
            }
            
            if(i == 7)
            {
                maze[i][j].wall_d_flag = true;
                maze[i][j].neighbors[2] = 255;
            }
            
            else
            {
                maze[i][j].wall_d_flag = false;
                maze[i][j].neighbors[2] = maze[i +1][j].id;
            }
            if (j == 0)
            {
                maze[i][j].wall_l_flag = true;
                maze[i][j].neighbors[3] = 255;
            }
            
            else
            {
                maze[i][j].wall_l_flag = false;
                maze[i][j].neighbors[3] = maze[i][j - 1].id;
            }
            
            if (j == 7)
            {
                maze[i][j].wall_r_flag = true;
                maze[i][j].neighbors[1] = 255;
            }
            
            else
            {
                maze[i][j].wall_r_flag = false;
                maze[i][j].neighbors[1] = maze[i][j + 1].id;
            }

            maze[i][j].cell_lock_flag = false;
            maze[i][j].cell_lock_pred_flag = false;
            maze[i][j].id = (i*8) + j;
        }
    }
}



void update_position()
{
    maze[mouse.current_tile_id/8][mouse.current_tile_id%8].cell_lock_flag = true;
    
    if(mouse.direction == 0) //up
    {    
        mouse.current_tile_id -= 8;
    }

    else if(mouse.direction  == 1) //down
    {
        mouse.current_tile_id += 8;
    }

    else if(mouse.direction == 2) //left
    {
        mouse.current_tile_id -= 1;

        if(init_check)
        {
            mouse.current_tile_id = 63 - mouse.current_tile_id;
            init_check = false;
        }
 
    }

    else if(mouse.direction == 3) //right
    {
        mouse.current_tile_id += 1;
        init_check = false;
    }

    if(mouse.current_tile_id > 7)
        {
            mouse.neighbor_tiles_id[0] = mouse.current_tile_id - 8;
        }
    else
        {
            mouse.neighbor_tiles_id[0] = 255;
        }
    
    if(mouse.current_tile_id%8 != 7)
        {
            mouse.neighbor_tiles_id[1] = mouse.current_tile_id + 1;
        }
    else
        {
            mouse.neighbor_tiles_id[1] = 255;
        }
    
    if(mouse.current_tile_id < 56)
        {
            mouse.neighbor_tiles_id[2] = mouse.current_tile_id + 8;
        }
    else
        {
            mouse.neighbor_tiles_id[2] = 255;
        }
    
    if(mouse.current_tile_id%8 != 0)
        {
            mouse.neighbor_tiles_id[3] = mouse.current_tile_id - 1;
        }
    
    else
        {
            mouse.neighbor_tiles_id[3] = 255;
        }
    
    
    
}

void update_maze()
{
    wall_distance[0] = tof_reading(0);
    wall_distance[1] = frontal_tof_reading();
    wall_distance[2] = tof_reading(1);

    if (wall_distance[0] <= WALL_THRESHOLD and mouse.current_tile_id > 7)
    {
        mouse.neighbor_tiles_id[0] = 0;
        maze[mouse.current_tile_id/8][mouse.current_tile_id%8].wall_u_flag = true;
        maze[(mouse.current_tile_id/8) + 1][mouse.current_tile_id%8].wall_d_flag = true;
    }
    
    if (wall_distance[1] <= WALL_THRESHOLD  and mouse.current_tile_id%8 != 7)
    {
        mouse.neighbor_tiles_id[1] = 0;
        maze[mouse.current_tile_id/8][mouse.current_tile_id%8].wall_r_flag = true;
        maze[mouse.current_tile_id/8][(mouse.current_tile_id%8) + 1].wall_l_flag = true;
    }
    
    if (wall_distance[2] <= WALL_THRESHOLD and mouse.current_tile_id < 56)
    {
        mouse.neighbor_tiles_id[3] = 0;
        maze[mouse.current_tile_id/8][mouse.current_tile_id%8].wall_l_flag = true;
        maze[mouse.current_tile_id/8][(mouse.current_tile_id%8) - 1].wall_r_flag = true;
    }
    {
        mouse.neighbor_tiles_id[2] = 0;
        maze[mouse.current_tile_id/8][mouse.current_tile_id%8].wall_d_flag = true;
        maze[(mouse.current_tile_id/8) + 8][mouse.current_tile_id%8].wall_u_flag = true;
    }
    
    for(int i =0; i<64; i++) 
    {
        if((maze[i/8][i%8].wall_u_flag == true) and (maze[i/8][i%8].wall_d_flag == true) and (maze[i/8][i%8].wall_r_flag == true))
            {
                maze[i/8][i%8].cell_lock_pred_flag = true;
                maze[(i/8) + 1][i%8].wall_u_flag = true;
                maze[(i/8) - 1][i%8].wall_d_flag = true;
                maze[i/8][(i%8) + 1].wall_l_flag = true;
                maze[i/8][(i%8) - 1].wall_r_flag = true;
                try
                {
                    i = maze[(i/8) - 1][i%8].id;
                }
                catch(...)
                {
                    i = 0;
                }
            }
    }
}

void print_maze() {
    for (int i = 0; i < 8; i++) {
        // Print top walls for this row
        for (int j = 0; j < 8; j++) {
            Serial.print("+");
            if (maze[i][j].wall_u_flag) Serial.print("---");
            else Serial.print("   ");
        }
        Serial.println("+");

        // Print cell contents and vertical walls
        for (int j = 0; j < 8; j++) {
            if (maze[i][j].wall_l_flag) Serial.print("|");
            else Serial.print(" ");

            // Robot position
            if (mouse.current_tile_id == maze[i][j].id) {
                Serial.print(" R ");
            } else {
                Serial.print("   ");
            }
        }

        // Right wall of last cell
        if (maze[i][7].wall_r_flag) Serial.println("|");
        else Serial.println(" ");
    }

    // Print bottom border
    for (int j = 0; j < 8; j++) {
        Serial.print("+");
        if (maze[7][j].wall_d_flag) Serial.print("---");
        else Serial.print("   ");
    }
    Serial.println("+");
}



void generate_maze()
{
    static bool visited[8][8];

    // Directions: up, right, down, left
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};

    // Reset maze and visited
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            maze[i][j].wall_u_flag = (i == 0);
            maze[i][j].wall_d_flag = (i == 7);
            maze[i][j].wall_l_flag = (j == 0);
            maze[i][j].wall_r_flag = (j == 7);
            maze[i][j].cell_lock_flag = false;
            maze[i][j].id = (i * 8) + j;
            visited[i][j] = false;
        }
    }

    // Recursive lambda (DFS)
    std::function<void(int,int)> carve = [&](int r, int c) {
        visited[r][c] = true;

        // Shuffle directions
        for (int i = 0; i < 4; i++) {
            int j = rand() % 4;
            std::swap(dr[i], dr[j]);
            std::swap(dc[i], dc[j]);
        }

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && !visited[nr][nc]) {
                // Knock down wall
                if (dr[i] == -1) { // up
                    maze[r][c].wall_u_flag = false;
                    maze[nr][nc].wall_d_flag = false;
                } else if (dr[i] == 1) { // down
                    maze[r][c].wall_d_flag = false;
                    maze[nr][nc].wall_u_flag = false;
                } else if (dc[i] == -1) { // left
                    maze[r][c].wall_l_flag = false;
                    maze[nr][nc].wall_r_flag = false;
                } else if (dc[i] == 1) { // right
                    maze[r][c].wall_r_flag = false;
                    maze[nr][nc].wall_l_flag = false;
                }

                carve(nr, nc);
            }
        }
    };

    // Start carving at (0,0)
    carve(0, 0);

    Serial.println("Generated perfect DFS maze.");
}
