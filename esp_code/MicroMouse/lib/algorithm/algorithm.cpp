#include "algorithm.h"

float distances[4];
stack<int> visited;


float distance(int current, int* goal)
{
    return sqrt(pow((goal[0] - current/8),2) + pow((goal[1] - current%8),2));
}


float sum(float* arr , int n)
{
    float summation = 0.00;
    for (int i = 0; i<n; i++)
        {
            summation += arr[i];
        } 
    return summation;
}


float min(float* arr , int n)
{
    float output = arr[0];
    for(int i =1; i < n; i++)
    {
        if(arr[i] < output)
        {
            output = arr[i];
        }
    }
    return output;
}


void move(int current , int goal)
{
    int current_pos[2] = {current/8, current%8};
    int goal_pos[2] = {goal/8, goal%8};

    maze[current_pos[0]][current_pos[1]].cell_lock_flag = true;

    for (int i = 0; i < 4; i++)
    {
        if ((mouse.neighbor_tiles_id[i] != 255) and (maze[mouse.neighbor_tiles_id[i]/8][mouse.neighbor_tiles_id[i]%8].cell_lock_flag == false) and (maze[mouse.neighbor_tiles_id[i]/8][mouse.neighbor_tiles_id[i]%8].cell_lock_pred_flag == false))
        {
            distances[i] = distance(maze[current_pos[0]][current_pos[1]].neighbors[i], goal_pos);
        }

        else
        {
            distances[i] = 1000.00;
        }

    }

    if (sum(distances,4) == 4000.00)
    {
        int last = visited.top();
        visited.pop();
        maze[last/8][last%8].cell_lock_flag = false;
        maze[last/8][last%8].cell_lock_pred_flag = false;
        return;
    }

    else
        {
        float tile_to_move = min(distances, 4);

        for (int i = 0; i<4; i++)
        {
            if (distances[i] == tile_to_move)
            {
                while(true)
                {
                    if(i == mouse.direction)
                    {
                        move_oneTile();
                        break;
                    }

                    else if (i == (mouse.direction + 1) % 4)
                    {
                        turn(0);
                    }

                    else if (i == (mouse.direction + 3) % 4)
                    {
                        turn(1);
                    }

                    else if (i == (mouse.direction + 2) % 4)
                    {
                        turn(1);
                        turn(1);
                    }
                }
            }
        }
    }
}






void algorithm()
{
    while(true)
    
    {
        if (mouse.current_tile_id == maze[8][8].id)
        {
            break;
        }

        update_position();
        update_maze();
        
        visited.push(mouse.current_tile_id);

        move(mouse.current_tile_id, maze[8][8].id);
}
}
 

