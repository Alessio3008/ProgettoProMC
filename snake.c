#include "board.h"
#include "snake.h"
#include <stdio.h>
#include <ctype.h>

void initSnake(Snake *snake) {
    snake->length = 5;

    Position initPos;
    initPos.x = WIDTH / 2;
    initPos.y = HEIGHT / 2;


    for (int i = 0; i < snake->length; i++) {
        Position snakePos;
        snakePos.x = initPos.x - i;
        snakePos.y = initPos.y;

        snake->body[i] = snakePos;
    }
    snake->direction = RIGHT;
}

void drawSnake(char board[HEIGHT][WIDTH], const Snake *snake) {
    for (int i = 0; i < snake->length; i++) {
        if (i == 0) {
            board[snake->body[i].y][snake->body[i].x] = '0';
        } else {
            board[snake->body[i].y][snake->body[i].x] = 'o';
        }
    }
}

int wallCollision(const Snake *snake) {
    if (snake->direction == UP && snake->body[0].y == 1) {
        return 0;
    }
    if (snake->direction == DOWN && snake->body[0].y == HEIGHT - 2) {
        return 0;
    }
    if (snake->direction == LEFT && snake->body[0].x == 1) {
        return 0;
    }
    if (snake->direction == RIGHT && snake->body[0].x == WIDTH - 2) {
        return 0;
    }

    return 1;
}

Position nextPosition(Snake *snake) {
    Position newPosition;

    switch (snake->direction) {
        case UP:
            newPosition.y = snake->body[0].y - 1;
            newPosition.x = snake->body[0].x;
            break;

        case DOWN:
            newPosition.y = snake->body[0].y + 1;
            newPosition.x = snake->body[0].x;
            break;

        case RIGHT:
            newPosition.y = snake->body[0].y;
            newPosition.x = snake->body[0].x + 1;
            break;
        case LEFT:
            newPosition.y = snake->body[0].y;
            newPosition.x = snake->body[0].x - 1;
            break;
        default:
            newPosition.y = snake->body[0].y;
            newPosition.x = snake->body[0].x;
            break;
    }

    return newPosition;
}

void moveSnake(Snake *snake) {
    if (wallCollision(snake)) {
        //aggiorna posizione corpo
        for (int i = snake->length - 1; i > 0; i--) {
            snake->body[i] = snake->body[i - 1];
        }
        //aggiornamento testa
        snake->body[0] = nextPosition(snake);
    } else {
        printf("non puoi andare in questa direzione!\n\n");
    }
}

int validateDirectionInput(const Snake *snake, char input) {
    if (snake->direction == UP && input == 's') {
        return 0;
    }
    if (snake->direction == DOWN && input == 'w') {
        return 0;
    }
    if (snake->direction == RIGHT && input == 'a') {
        return 0;
    }
    if (snake->direction == LEFT && input == 'd') {
        return 0;
    }

    return 1;
}


void changeDirection(Snake *snake, char input) {
    input = (char) tolower((unsigned char) input);

    if (validateDirectionInput(snake, input)) {
        switch (input) {
            case 'w':
                snake->direction = UP;
                break;
            case 's':
                snake->direction = DOWN;
                break;
            case 'a':
                snake->direction = LEFT;
                break;
            case 'd':
                snake->direction = RIGHT;
                break;
            default:
                break;
        }
    } else {
        printf("cambio di direzione non consentito!\n\n");
    }
}

int bodyCollision(Snake *snake) {

    for (int i = snake->length - 1; i > 0; i--) {
        if (snake->body[0].x == snake->body[i].x && snake->body[0].y == snake->body[i].y) {
            return 1;
        }
    }
    return 0;
}
