# Minesweeper Remake

## Purpose

This project is a remake of the classic Minesweeper game written in C. The goal is to reveal every safe cell without revealing a mine.

The project includes:

- A command-line version using `main.c`.
- A Windows graphical version using `gui.c`.
- Separate files for the board, game rules, and input handling.

## How the Game Works

Each board contains hidden mines. Revealed cells show how many mines are touching them. Use those numbers to determine which cells are safe and which cells should be flagged.

You win when every safe cell has been revealed. You lose when you reveal a mine.

Available difficulty levels are:

- Small: 9 by 9 board with 10 mines
- Medium: 16 by 16 board with 40 mines
- Large: 24 by 24 board with 99 mines

The first revealed cell and its surrounding cells are protected from mines.

## Accessing the Project

The repository is available at:

https://github.com/vanessaxramirez/Minesweeper-Remake

Clone the repository with:

```bash
git clone https://github.com/vanessaxramirez/Minesweeper-Remake.git
cd Minesweeper-Remake
```

## Running the Command-Line Version on Linux

Make sure GCC is installed. Compile the program with:

```bash
gcc -Wall -Wextra -o minesweeper main.c input.c board.c game.c
```

Run the game with:

```bash
./minesweeper
```

You can also use the Makefile:

```bash
make
./main
```

## Playing the Command-Line Version

After starting the program:

1. Press Enter to continue.
2. Select a difficulty by entering `1`, `2`, or `3`.
3. Enter moves using a command, row number, and column letter.

To reveal a cell, enter:

```text
r 3 B
```

To flag or unflag a suspected mine, enter:

```text
f 3 B
```

To quit, enter:

```text
q
```

The board uses the following symbols:

- `#` is a hidden cell.
- `.` is a revealed cell with no neighboring mines.
- A number from `1` to `8` shows the number of neighboring mines.
- `F` is a flagged cell.
- `*` represents a mine shown at the end of the game.

## Running the Windows GUI Version

The graphical version uses the native Windows API and must be compiled on Windows with a Windows C compiler such as LLVM Clang.

From Command Prompt, open the project folder:

```cmd
cd /d "C:\Users\macho\OneDrive\Desktop\Minesweeper-Remake-main"
```

Compile the GUI version with:

```cmd
"C:\Program Files\LLVM\bin\clang.exe" -D_CRT_SECURE_NO_WARNINGS -O2 gui.c input.c board.c game.c -Xlinker /SUBSYSTEM:WINDOWS -luser32 -lgdi32 -o minesweeper_gui.exe
```

Run it with:

```cmd
minesweeper_gui.exe
```

## Playing the Windows GUI Version

- Left-click a cell to reveal it.
- Right-click a cell to flag or unflag it.
- Select Small, Medium, or Large to start a new board.
- Select Restart to restart the current difficulty.
- The window title shows the number of flags remaining and the game status.

## Project Files

- `main.c`: Entry point for the command-line version.
- `gui.c`: Entry point and Windows GUI code.
- `board.c` and `board.h`: Board creation, mine placement, adjacent-mine counts, and drawing data.
- `game.c` and `game.h`: Revealing cells, flagging cells, win detection, and loss detection.
- `input.c` and `input.h`: Command-line input and move validation.
- `makefile`: Build instructions for the command-line version.

