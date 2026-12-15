#include "game.h"
#include "render.h"
#include "input.h"

int main(void) {
    inputInit();
    GAME game;
    gameInit(&game);
    render(&game);
    //yeaaaa all this clock shi is all gpt, i mean it is pretty simple but i didn't write it
    struct timespec lastTick;
    clock_gettime(CLOCK_MONOTONIC, &lastTick);
    char pendingTurn = '\0';
    while (1)
    {
        // Keep only one turn queued until the next movement tick.
        char turn = inputRead();
        if (pendingTurn == '\0')
            pendingTurn = turn;

        // Check elapsed time
        struct timespec now;
        clock_gettime(CLOCK_MONOTONIC, &now);

        long long elapsed =
            (now.tv_sec - lastTick.tv_sec) * 1000000000LL +
            (now.tv_nsec - lastTick.tv_nsec);

        // Update game every 90 ms
        if (elapsed >= 90000000LL)
        {
            inputApply(&game, pendingTurn);
            pendingTurn = '\0';
            if (gameUpdate(&game) == 'l')
                break;

            render(&game);
            lastTick = now;
        }
    }
    endwin();
    return 0;
}