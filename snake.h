#pragma once
#include "board.h"
#include <stdlib.h>

#ifndef CLION_SNAKE_H


#define CLION_SNAKE_H
#define MAX_SNAKE_LENGTH ((WIDTH - 2) * (HEIGHT - 2))

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
}Direction;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int length;
    Direction direction;
    Position body[MAX_SNAKE_LENGTH];
} Snake;

void initSnake(Snake *snake);

void drawSnake(char board[HEIGHT][WIDTH], const Snake *snake);

void changeDirection(Snake *snake, char input);

void moveSnake(Snake *snake);

int validateDirectionInput(const Snake *snake, char input);

int wallCollision(const Snake *snake);

Position nextPosition(Snake *snake);

int bodyCollision(Snake *snake);


#endif //CLION_SNAKE_H
