#include "board.h"
#include "snake.h"
#include <stdlib.h>
#include "food.h"


int isPositionOccupied(const Snake *snake, Position pos) {
    int totalCell = (HEIGHT - 2) * (WIDTH - 2);

    if (snake->length == totalCell) {
        return 1;
    }

    for (int i = 0; i < snake->length; i++) {
        if (snake->body[i].x == pos.x && snake->body[i].y == pos.y) {
            return 1;
        }
    }

    return 0;
}

void generateFood(Food *food, const Snake *snake) {
    Position pos;
    
    do {
        pos.x = rand() % (WIDTH - 2) + 1;
        pos.y = rand() % (HEIGHT - 2) + 1;
    } while (isPositionOccupied(snake, pos));

    food->position = pos;
}

void drawFood(char board[HEIGHT][WIDTH], const Food *food) {
    board[food->position.y][food->position.x] = '*';
}
