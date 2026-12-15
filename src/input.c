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
char inputRead(void)
{
    int key = getch();
    switch (key)
    {
        case KEY_UP:
            return 'u';
        case KEY_DOWN:
            return 'd';
        case KEY_LEFT:
            return 'l';
        case KEY_RIGHT:
            return 'r';
        default:
            return '\0';
    }
}

void inputApply(GAME *game, char direction)
{
    switch (direction)
    {
        case 'u':
            if (game->yV != -1)
            {
                game->xV = 0;
                game->yV = 1;
            }
            break;
        case 'd':
            if (game->yV != 1)
            {
                game->xV = 0;
                game->yV = -1;
            }
            break;
        case 'l':
            if (game->xV != 1)
            {
                game->xV = -1;
                game->yV = 0;
            }
            break;
        case 'r':
            if (game->xV != -1)
            {
                game->xV = 1;
                game->yV = 0;
            }
            break;
    }
}