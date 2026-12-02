#pragma once
#include "board.h"
#include "snake.h"
#include "food.h"

#ifndef CLION_GAME_H
#define CLION_GAME_H

#define FOOD_POINTS 10


typedef struct {
    Snake *snake;
    Food *food;
    int gameOver;
    int points;
    int paused;

}Game;

void startGame(char board[HEIGHT][WIDTH], Game *game);

int hasEatenFood(const Snake *snake, const Food *food);

void updateGame(Game *game);

void drawGame(char board[HEIGHT][WIDTH], Game *game);

void growSnake(Snake *snake);

void printGameOver(const Game *game);

void handleInput(Game *game);

void printPause(Game *game);

void resetCursor(void);

void hideCursor(void);

void clearScreen(void);
 






#endif //CLION_GAME_H
