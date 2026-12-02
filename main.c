#include "game.h"
#include "board.h"
#include "snake.h"


#include "food.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>

int main(void) {

    char board[HEIGHT][WIDTH];
    Snake snake;
    Food food;

    Game game;
    game.snake=&snake;
    game.food=&food;

    srand((unsigned int)time(NULL));

    startGame(board,&game);

    return 0;
}
