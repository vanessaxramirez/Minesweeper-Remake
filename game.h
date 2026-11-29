#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "input.h"

struct Game
{
    struct Board board;
    int mines_placed;
    int game_over;
    int won;
};

void game_init(struct Game *game, enum Difficulty difficulty);

//Apply 1 move, return 1 if game over, otherwise return 0
int game_apply_move(struct Game *game, struct Move move);

//Run game until player wins, loses, quits
void game_run(struct Game *game);

#endif
