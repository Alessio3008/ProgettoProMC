cmake_minimum_required(VERSION 4.4)
project(Snake C)

set(CMAKE_C_STANDARD 11)

add_executable(Snake main.c
        board.h
        board.c
        snake.h
        snake.c
        food.c
        food.h
        game.c
        game.h)
