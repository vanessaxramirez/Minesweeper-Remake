#include "board.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void board_init(struct Board *b, enum Difficulty d)
{
    memset(b->cells, 0, sizeof(b->cells));

    switch (d)
    {
    case SMALL:
        b->rows = 9;
        b->cols = 9;
        b->mines = 10;
        break;
    case MEDIUM:
        b->rows = 16;
        b->cols = 16;
        b->mines = 40;
        break;
    case LARGE:
        b->rows = 24;
        b->cols = 24;
        b->mines = 99;
        break;
    }
    b->flags_left = b->mines;
}

int in_bounds(const struct Board *b, int r, int c)
{
    return r >= 0 && r < b->rows && c >= 0 && c < b->cols;
}

void place_mines(struct Board *b, int safe_r, int safe_c)
{
    int placed = 0;

    while (placed < b->mines)
    {
        int r = rand() % b->rows;
        int c = rand() % b->cols;

        // skip the first-click cell and its neighbors
        if (abs(r - safe_r) <= 1 && abs(c - safe_c) <= 1)
            continue;
        if (b->cells[r][c].is_mine)
            continue;

        b->cells[r][c].is_mine = 1;
        placed++;
    }
}

void count_adjacent(struct Board *b)
{
    for (int r = 0; r < b->rows; r++)
    {
        for (int c = 0; c < b->cols; c++)
        {
            if (b->cells[r][c].is_mine)
                continue;

            int count = 0;
            for (int dr = -1; dr <= 1; dr++)
            {
                for (int dc = -1; dc <= 1; dc++)
                {
                    if (dr == 0 && dc == 0)
                        continue;
                    int nr = r + dr;
                    int nc = c + dc;
                    if (in_bounds(b, nr, nc) && b->cells[nr][nc].is_mine)
                    {
                        count++;
                    }
                }
            }
            b->cells[r][c].adjacent = count;
        }
    }
}

void display_board(const struct Board *b, int reveal_all)
{
    printf("\nFlags left: %d\n\n", b->flags_left);

    /* column letters */
    printf("    ");
    for (int c = 0; c < b->cols; c++)
    {
        printf("%c ", 'A' + c);
    }
    printf("\n");

    for (int r = 0; r < b->rows; r++)
    {
        printf("%2d  ", r + 1); /* row numbers start at 1 */

        for (int c = 0; c < b->cols; c++)
        {
            const struct Cell *cell = &b->cells[r][c];
            char ch;

            if (reveal_all && cell->is_mine)
            {
                ch = '*';
            }
            else if (cell->is_flagged)
            {
                ch = 'F';
            }
            else if (cell->is_revealed || reveal_all)
            {
                ch = (cell->adjacent > 0) ? (char)('0' + cell->adjacent) : '.';
            }
            else
            {
                ch = '#';
            }
            printf("%c ", ch);
        }
        printf("\n");
    }
    printf("\n");
}
