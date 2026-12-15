#ifndef GAME_H
#define GAME_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define HEIGHT 18
#define WIDTH 18
#define START_SIZE 4

typedef struct {
    char state;
    int value;
} CELL;

typedef struct {
    int y;
    int x;
} SNAKE_HEAD;

typedef struct {
    CELL grid[HEIGHT][WIDTH];
    int snakeLength;
    int score;
    int xV;
    int yV;
    SNAKE_HEAD sh;
    CELL *snake[HEIGHT*WIDTH];
} GAME;



void gameInit(GAME *game);
char gameUpdate(GAME *game);
char moveHead(GAME *game);
void genApple(GAME *game);

#endif // RENDER_H