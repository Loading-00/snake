#include "game.h"

void gameInit(GAME *game)
{
    //sets default values

    game->xV = 1;
    game->yV = 0;
    game->score = 0;
    game->snakeLength = START_SIZE;
    for (int i = 0; i < (HEIGHT * WIDTH); i++)
        game->snake[i] = NULL;


    // sets all cells to blank
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++) 
        {
            game->grid[i][j].state = 'b';
            game->grid[i][j].value = 0;
        }
    
    // sets the snake at the length with the head at the middle pointing right
    for(int i = 0; i < START_SIZE; i++)
    {
        game->grid[HEIGHT/2][(WIDTH/2) - i].state = 's';
        game->grid[HEIGHT/2][(WIDTH/2) - i].value = i;
        game->snake[START_SIZE-1-i] = &game->grid[HEIGHT/2][(WIDTH/2) - i];
    }
    game->sh = (SNAKE_HEAD){(HEIGHT/2),(WIDTH/2)};
    
     // generates apple not on the snake
    genApple(game);

    
}

char gameUpdate(GAME *game)
{
    char state = moveHead(game);
    // r means regular movement
    // a means apple
    // l means lose


    if (state == 'r')
    {
        // sets last snake cell to bg
        game->snake[0]->state = 'b';
        game->snake[0]->value = 0;

        // loops through every cell in the snake and decays the value, then moves all the snake cells up by one
        for(int i = 0; i < game->snakeLength - 1; i++)
        {
            game->snake[i + 1]->value--;
            game->snake[i] = game->snake[i+1];
        }
        game->snake[game->snakeLength - 1] = &game->grid[game->sh.y][game->sh.x]; // sets head of the snake to pointing to the right cell
    }
    else if (state == 'a')
    {
        game->snake[game->snakeLength - 1] = &game->grid[game->sh.y][game->sh.x]; // sets head of the snake to pointing to the right cell
        genApple(game);
    }
    else 
    {
        return 'l';
    }    

    return '1';
}

// Moves the snake's head in the current direction and updates the grid.
// Returns 'r' for regular movement, 'a' if an apple is eaten, 'l' if the snake collides with itself, and '\0' for any other case.
char moveHead(GAME *game)
{
    int nextCellX = (game->sh.x + game->xV + WIDTH) % WIDTH;
    int nextCellY = (game->sh.y - game->yV + HEIGHT) % HEIGHT;

    switch (game->grid[nextCellY][nextCellX].state)
    {
        case 'b':
            game->sh.y = nextCellY;
            game->sh.x = nextCellX;
            game->grid[nextCellY][nextCellX].state = 's';
            game->grid[nextCellY][nextCellX].value = game->snakeLength;
            return 'r';
        case 's':
            return 'l';
        case 'a':
            game->sh.y = nextCellY;
            game->sh.x = nextCellX;
            game->grid[nextCellY][nextCellX].state = 's';
            game->grid[nextCellY][nextCellX].value = ++game->snakeLength; //increments the len by 1 and sets the head cell's value to that len
            return 'a';
        default:
            return '\0';
    }
}

void genApple(GAME *game)
{
    srand(time(NULL));
    int r1 = rand() % HEIGHT;
    int r2 = rand() % WIDTH;

    while (game->grid[r1][r2].state == 's')
    {
        r1 = rand() % HEIGHT;
        r2 = rand() % WIDTH; 
    }
    game->grid[r1][r2].state = 'a';
    game->grid[r1][r2].value = -1;
}