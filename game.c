#include "board.h"
#include "snake.h"
#include "food.h"
#include "game.h"

#include <stdio.h>
#include <conio.h>
#include <windows.h>




void resetCursor(void){

    COORD position = {0,0};

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),position);
}

void hideCursor(void){

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(console, &cursorInfo);

    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(console, &cursorInfo);

}

void clearScreen(void) {
    system("cls");
    fflush(stdout);
}


void drawGame(char board[HEIGHT][WIDTH], Game *game) {
    /* stampa e porta cursore all'inizio
     * printf("\x1b[H\x1b[2J");
     * @argm
     * fflush(stdout);
     */

    resetCursor();

    initBoard(board);
    drawSnake(board, game->snake);
    drawFood(board, game->food);
    printf("---SNAKE---\tSCORE: %d\n", game->points);
    printBoard(board);
    printf("x: %d|y: %d|Snake length: %d\n", game->snake->body[0].x, game->snake->body[0].y, game->snake->length);
    int speed = 250 - 15 * (game->points / 50);
    speed = speed < 115 ? 115 : speed;
    printf("Speed: %d\n",speed);
    fflush(stdout); 
}

void printGameOver(const Game *game) {
    resetCursor();
    printf("##################################\n");
    printf("##################################\n");
    printf("#                                #\n");
    printf("#           GAME OVER            #\n");
    printf("#                                #\n");
    printf("##################################\n");
    printf("##################################\n");
    printf("         |FINAL SCORE: %d|\n", game->points);
    fflush(stdout); 
}

void printPause(Game *game) {
    clearScreen();

    printf("##################################\n");
    printf("##################################\n");
    printf("#                                #\n");
    printf("#              PAUSE             #\n");
    printf("        PRESS 'P' to continue    #\n");
    printf("##################################\n");
    printf("##################################\n");
    printf("         | SCORE: %d|\n", game->points);

    ShowCursor(1);
    fflush(stdout);
}



void startGame(char board[HEIGHT][WIDTH], Game *game) {
    game->gameOver = 0;
    game->points = 0;
    game->paused = 0;

    initBoard(board);
    initSnake(game->snake);
    generateFood(game->food, game->snake);

    //primo
    drawSnake(board, game->snake);
    drawFood(board, game->food);
    printBoard(board);

    system("cls");
    hideCursor();

    while (!game->gameOver) {
        handleInput(game);

        if (!game->paused) {
            updateGame(game);
            drawGame(board, game);
        } else {
            printPause(game);
        }

        int speed=250 - 15 * (game->points / 50);
        speed = speed < 115 ? 115 : speed;
        //aspetta 250 millisecondi
        Sleep(speed);
    }
}

void updateGame(Game *game) {
    if (!wallCollision(game->snake)) {
        game->gameOver = 1;
        printGameOver(game);
        return;
    }

    int eat = hasEatenFood(game->snake, game->food);

    if (eat) {
        game->points = game->points + FOOD_POINTS;
        growSnake(game->snake);
        generateFood(game->food, game->snake);
    } else {
        moveSnake(game->snake);
    }

    if (bodyCollision(game->snake)) {
        game->gameOver = 1;
        clearScreen();
        printGameOver(game);
    }
}

int hasEatenFood(const Snake *snake, const Food *food) {
    Position headNextPos = nextPosition(snake);

    if (headNextPos.x == food->position.x && headNextPos.y == food->position.y) {
        return 1;
    }

    return 0;
}

void growSnake(Snake *snake) {
    int length = snake->length + 1;

    Position headNextPos = nextPosition(snake);
    snake->length = length;

    for (int i = length - 1; i > 0; i--) {
        snake->body[i] = snake->body[i - 1];
    }
    snake->body[0] = headNextPos;
}

void handleInput(Game *game) {
    //rileva un input
    if (_kbhit()) {
        //trasforma l'input da tastiera a char
        char input = (char) _getch();


        if (input == 'q' || input == 'Q') {
            game->gameOver = 1;
            return;
        }

        if (input == 'p' || input == 'P') {
            game->paused = !game->paused;
            clearScreen();
        }
        changeDirection(game->snake, input);
    }
}
