#include "input.h"
#include "game.h"
#include "board.h"
#include <stdio.h>
#include <ctype.h>

void print_welcome(void)
{
    printf("Welcome to Minesweeper!\n");
    printf("Instructions:\n");
    printf("1. The board consists of hidden mines and safe cells.\n");
    printf("2. Your goal is to reveal all safe cells without hitting a mine.\n");
    printf("3. You can flag cells you suspect contain mines.\n");
    printf("4. To make a move, enter the action (r for reveal, f for flag) followed by\n");
    printf("   the row number and column letter (e.g., 'r 3 B').\n");
    printf("5. To quit the game, enter 'q'.\n\n");

    printf("press Enter to start...\n");
    getchar();

    printf("Difficulty Levels:\n");
    printf("1. SMALL:  9x9 board with 10 mines.\n");
    printf("2. MEDIUM: 16x16 board with 40 mines.\n");
    printf("3. LARGE:  24x24 board with 99 mines.\n");

}

enum Difficulty input_get_difficulty(void)
{
    char line[64];
    int choice = 0;

    while (1)
    {
        printf("Select a difficulty level (1-3): ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            return SMALL;

        if (sscanf(line, "%d", &choice) == 1 && choice >= 1 && choice <= 3)
            return (enum Difficulty)(choice - 1);   /* SMALL=0, MEDIUM=1, LARGE=2 */

        printf("Invalid choice.\n");
    }
}

struct Move input_get_move(const struct Board *b)
{
    char line[64];

    while (1)
    {
        printf("Enter your move (e.g., 'r 3 B'): ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            return (struct Move){ACTION_QUIT, 0, 0};

        char action = 0, col_letter = 0;
        int row_num = 0;
        int n = sscanf(line, " %c %d %c", &action, &row_num, &col_letter);

        if (n < 1)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        action = (char)tolower((unsigned char)action);

        if (action == 'q')
            return (struct Move){ACTION_QUIT, 0, 0};

        if (n == 3 && (action == 'r' || action == 'f'))
        {
            int row = row_num - 1;
            int col = toupper((unsigned char)col_letter) - 'A';

            if (in_bounds(b, row, col))
            {
                struct Move m;
                if(action == 'r') {
                    m.action = ACTION_REVEAL;
                } else {
                    m.action = ACTION_FLAG;
                }
                m.row = row;
                m.col = col;
                return m;
            }
            else
            {   
            printf("That tile is off the board.\n");
            }
        }
        else
        {
            printf("Invalid input. Use.\n");
        }
    }
}
