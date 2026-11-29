#ifndef INPUT_H
#define INPUT_H

#include "board.h"

enum Action { ACTION_REVEAL, ACTION_FLAG, ACTION_QUIT };

struct Move {
    enum Action action;
    int row;
    int col;
};

void print_welcome(void);
enum Difficulty input_get_difficulty(void);
struct Move input_get_move(const struct Board *b);

#endif
