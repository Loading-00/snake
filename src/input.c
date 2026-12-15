#include "input.h"
#include "game.h"

//ok ok this is the only ai written code ish because idk how to use ncurses and i had to ask chat...

void inputInit(void) {
    // Initialize ncurses
    initscr();

    // Configure keyboard input
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    wtimeout(stdscr, 10);
}
char inputRead(GAME *game)
{
    int key = getch();
    switch (key)
    {
        case KEY_UP:
            if (game->yV != -1)
            {
                game->yV = 1;
                game->xV = 0;
            }       
            clearInputBuffer();
            return 't';
        case KEY_DOWN:
            if (game->yV != 1)
            {
                game->yV = -1;
                game->xV = 0;
            }
            clearInputBuffer();
            return 't';
        case KEY_LEFT:
            if (game->xV != 1)
            {
                game->xV = -1;
                game->yV = 0;
            }
            clearInputBuffer();
            return 't';
        case KEY_RIGHT:
            if (game->xV != -1)
            {
                game->xV = 1;
                game->yV = 0;
            }
            clearInputBuffer();
            return 't';
    }
    return 'f';
}

void clearInputBuffer(void)
{
    while (getch() != ERR);
}