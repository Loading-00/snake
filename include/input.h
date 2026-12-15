#ifndef INPUT_H
#define INPUT_H
#include <ncurses.h>
#include <stddef.h>
#include "game.h"

void inputInit(void);
char inputRead(GAME *game);
void clearInputBuffer(void);

#endif // INPUT_H