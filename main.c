#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "board.h"
#include "input.h"

int main(void)
{
    srand((unsigned)time(NULL));

    print_welcome();
    enum Difficulty d = input_get_difficulty();

    struct Game game;
    game_init(&game, d);
    game_run(&game);

    return 0;
}
