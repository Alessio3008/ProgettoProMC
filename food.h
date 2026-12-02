#pragma once
#include "board.h"
#include "snake.h"
#include <stdlib.h>

#ifndef CLION_FOOD_H
#define CLION_FOOD_H

typedef struct {
    Position position;
}Food;


int isPositionOccupied(const Snake *snake, Position pos);

void generateFood(Food *food,const Snake *snake);

void drawFood(char board[HEIGHT][WIDTH], const Food *food);



#endif //CLION_FOOD_H
