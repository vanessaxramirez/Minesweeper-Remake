#include "game.h"
#include <stdio.h>

static void reveal_cell(struct Board *b, int r, int c)
{
    if (!in_bounds(b, r, c))
        return;

    struct Cell *cell = &b->cells[r][c];

    if (cell->is_revealed || cell->is_flagged || cell->is_mine)
        return;

    cell->is_revealed = 1;

    //Reveal empty neighbor cells
    if (cell->adjacent == 0)
    {
        for (int dr = -1; dr <= 1; dr++)
        {
            for (int dc = -1; dc <= 1; dc++)
            {
                if (dr != 0 || dc != 0)
                    reveal_cell(b, r + dr, c + dc);
            }
        }
    }
}

static int has_won(const struct Board *b)
{
    for (int r = 0; r < b->rows; r++)
    {
        for (int c = 0; c < b->cols; c++)
        {
            const struct Cell *cell = &b->cells[r][c];

            if (!cell->is_mine && !cell->is_revealed)
                return 0;
        }
    }

    return 1;
}

void game_init(struct Game *game, enum Difficulty difficulty)
{
    board_init(&game->board, difficulty);
    game->mines_placed = 0;
    game->game_over = 0;
    game->won = 0;
}

int game_apply_move(struct Game *game, struct Move move)
{
    struct Board *b = &game->board;

    if (game->game_over)
        return 1;

    if (move.action == ACTION_QUIT)
    {
        game->game_over = 1;
        return 1;
    }

    if (!in_bounds(b, move.row, move.col))
        return 0;

    struct Cell *cell = &b->cells[move.row][move.col];

    if (move.action == ACTION_FLAG)
    {
        if (cell->is_revealed)
            return 0;

        if (cell->is_flagged)
        {
            cell->is_flagged = 0;
            b->flags_left++;
        }
        else if (b->flags_left > 0)
        {
            cell->is_flagged = 1;
            b->flags_left--;
        }

        return 0;
    }

    if (move.action == ACTION_REVEAL)
    {
        if (cell->is_revealed || cell->is_flagged)
            return 0;

        if (!game->mines_placed)
        {
            place_mines(b, move.row, move.col);
            count_adjacent(b);
            game->mines_placed = 1;
        }

        if (cell->is_mine)
        {
            game->game_over = 1;
            game->won = 0;
            return 1;
        }

        reveal_cell(b, move.row, move.col);

        if (has_won(b))
        {
            game->game_over = 1;
            game->won = 1;
            return 1;
        }
    }

    return 0;
}

void game_run(struct Game *game)
{
    while (!game->game_over)
    {
        display_board(&game->board, 0);

        struct Move move = input_get_move(&game->board);
        game_apply_move(game, move);
    }

    display_board(&game->board, 1);

    if (game->won)
        printf("You win!\n");
    else
        printf("Game over.\n");
}
