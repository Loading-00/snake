#ifndef INPUT_H
#define INPUT_H
#include <ncurses.h>
#include <stddef.h>
#include "game.h"

void inputInit(void);
char inputRead(void);
void inputApply(GAME *game, char direction);

#endif // INPUT_H