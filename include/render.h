#ifndef RENDER_H
#define RENDER_H
#include <stdio.h>
#include "game.h"

#define BG_COLOR1 162, 209, 73
#define BG_COLOR2 170, 215, 81
#define SNAKE_COLOR 17, 119, 238
#define APPLE_COLOR 231, 71, 29

void printColorSquare(int r, int g, int b);

void render(const GAME *game);

#endif // RENDER_H