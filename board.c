#include <stdio.h>
#include "board.h"

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"

void initBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                board[i][j] = '#';
            } else if (j == 0 || j == WIDTH - 1) {
                board[i][j] = '#';
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

void printBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == '*') {
                printf("%s",ANSI_COLOR_RED);
                printf("%c", board[i][j]);
                printf("%s",ANSI_COLOR_RESET);
                continue;
            } else if (board[i][j] == 'o' || board[i][j] == '0') {
                printf("%s",ANSI_COLOR_GREEN);
                printf("%c", board[i][j]);
                printf("%s",ANSI_COLOR_RESET);
                continue;
            } else if (board[i][j] == '#') {
                printf("%s",ANSI_COLOR_YELLOW);
                printf("%c", board[i][j]);
                printf("%s",ANSI_COLOR_RESET);
            } else {
                printf("%c", board[i][j]);
            }
        }
        printf("\n");
    }
}
