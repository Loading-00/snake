#include "render.h"

void printColorSquare(int r, int g, int b)
{
    printf("\033[38;2;%d;%d;%dm██", r, g, b);
}

void render(const GAME *game)
{
    //printf("\033[2J\033[3J\033[H");
    printf("\033[H");
    for(int i = 0; i < HEIGHT; i++)
    {    
        for(int j = 0; j < WIDTH; j++)
        {
            if(game->grid[i][j].state == 'b')
            {
                if((i+j) % 2 == 0)    
                {
                    printColorSquare(BG_COLOR1);
                    continue;
                }
                printColorSquare(BG_COLOR2);
            }
            else if(game->grid[i][j].state == 'a')
                printColorSquare(APPLE_COLOR);
            else
                printColorSquare(SNAKE_COLOR);
        }
    printf("\r\n");
    }
    //fflush(stdout);
}