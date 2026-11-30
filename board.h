// #include <stdio.h>
#include <stdlib.h>
#include <string.h>

// can't set as int, will cause error in struct
#define MAX_SIZE 24

struct Cell
{
    int is_mine;
    int is_revealed;
    int is_flagged;
    int adjacent; /* number of neighboring mines (0-8) */
};

enum Difficulty
{
    SMALL,
    MEDIUM,
    LARGE
};

struct Board
{
    struct Cell cells[MAX_SIZE][MAX_SIZE];
    int rows;
    int cols;
    int mines;      /* total mines on the board */
    int flags_left; /* starts at mines, decrements per flag placed */
};

// Sets size/mine count for the difficulty and clears every cell.
void board_init(struct Board *b, enum Difficulty d);

// Returns 1 if (r, c) is on the board, 0 otherwise.
int in_bounds(const struct Board *b, int r, int c);

// Randomly places mines, never on (safe_r, safe_c) or its neighbors.
// Call srand() once in main, and call this on the player's first reveal.
void place_mines(struct Board *b, int safe_r, int safe_c);

// Fills in the adjacent number of mines for every non-mine cell.
void count_adjacent(struct Board *b);

// Prints the board. If reveal_all is nonzero, shows every mine (for game over).
void display_board(const struct Board *b, int reveal_all);
