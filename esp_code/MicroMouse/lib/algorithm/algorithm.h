#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "movement.h"
#include "mapping.h"
#include <stack>
using namespace std;

void algorithm();
void move(int current , int goal);
float distance(int* current, int* goal);
float min(float* arr , int n);
float sum(float* arr , int n);


#endif