# Tic Tac Toe

Welcome to the game of Tic Tac Toe - played completely from the command line!

## Features

Two-player gameplay
3×3 game board displayed in the terminal
Input validation for row and column selection
Prevents players from overwriting occupied cells
Detects wins across rows, columns, and diagonals
Uses bit flags to manage game state and player turns

## How to Build

Compile the program with GCC:

```bash
gcc -o tic_tac_toe main.c
```

## How to Run

```bash
./tic_tac_toe
```

## How to Play

Player 1 uses X.
Player 2 uses O.
On each turn, enter a row (1–3) and a column (1–3).
Players alternate turns until one player gets three marks in a row, column, or diagonal.
The winning player is announced when the game ends.

### Example

```text
Player 1 turn
Choose a row (1-3): 2
Choose a col (1-3): 2

*************************
*       |       |       *
*       |       |       *
*_______|_______|_______*
*       |       |       *
*       |   X   |       *
*_______|_______|_______*
*       |       |       *
*       |       |       *
*       |       |       *
*************************
```

## Notes

The game currently ends when a player wins or when the game board is filled.
Invalid row and column inputs are rejected and the player is prompted again.
Attempting to place a mark in an occupied cell displays an error message.

## License

Copyright (c) 2026 thienaang. All Rights Reserved.
