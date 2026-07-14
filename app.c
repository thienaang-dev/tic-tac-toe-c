
#include <stdio.h>
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'
#define BOARD_ROWS 10
#define BOARD_COLS 25
#define MAX_NUMBER_OF_MOVES 9

const short FLAG_PLAYING = 1 << 0; // 1  (0x01)
const short FLAG_TURN = 1 << 1;    // 2  (0x01)

void reset_game(short *attributes, int board[3][3], int *board_row,
                int *board_col);
void process_turn(short *attributes, int board[3][3], int *number_of_moves);
void take_user_input(int *row, int *col);
void process_game_over(short *attributes, int board[3][3]);
void print_board(int board[3][3], int *board_row, int *board_col);
void print_board_playing_cell(int board_cell, int *board_col);
void end_game(short *attributes, int number_of_moves);

int main(void) {
  int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int number_of_moves = 0;
  int board_row = 0, board_col = 0;
  short attributes = 0;

  reset_game(&attributes, board, &board_row, &board_col);

  while (attributes & FLAG_PLAYING && number_of_moves < MAX_NUMBER_OF_MOVES) {
    process_turn(&attributes, board, &number_of_moves);
    print_board(board, &board_row, &board_col);
  }

  end_game(&attributes, number_of_moves);

  return 0;
}

/*
 * Reset all game attributes
 */
void reset_game(short *attributes, int board[3][3], int *board_row,
                int *board_col) {
  // Reset game
  *attributes = 0;
  for (*board_row = 0; *board_row < 3; *board_row = *board_row + 1) {
    for (*board_col = 0; *board_col < 3; *board_col = *board_col + 1) {
      board[*board_row][*board_col] = 0;
    }
  }
  *board_row = 0;
  *board_col = 0;

  // Set game flags
  *attributes |= FLAG_PLAYING;
  *attributes |= FLAG_TURN;
}

/*
 * Print the 3x3 board
 * Example of empty board:
 *      *************************
 *      *       |       |       *
 *      *       |       |       *
 *      *_______|_______|_______*
 *      *       |       |       *
 *      *       |       |       *
 *      *_______|_______|_______*
 *      *       |       |       *
 *      *       |       |       *
 *      *       |       |       *
 *      *************************
 */
void print_board(int board[3][3], int *board_row, int *board_col) {
  int row, col;

  printf("*************************\n");

  for (row = 1; row < BOARD_ROWS; row++) {
    if (row == 3 || row == 6) {
      printf("*_______|_______|_______*\n");
      *board_row = *board_row + 1;
      *board_col = 0;
    } else {
      for (col = 0; col < BOARD_COLS; col++) {
        if (col == 0) {
          printf("*");
        } else if (col == BOARD_COLS - 1) {
          printf("*\n");
        } else if (col == 8 || col == 16) {
          printf("|");
        } else if ((col == 4 || col == 12 || col == 20) &&
                   (row == 2 || row == 5 || row == 8)) {
          print_board_playing_cell(board[*board_row][*board_col], board_col);
        } else {
          printf(" ");
        }
      }
    }
  }

  printf("*************************\n");

  // Reset pointers
  *board_row = 0;
  *board_col = 0;
}

void print_board_playing_cell(int board_cell, int *board_col) {
  switch (board_cell) {
  case 0:
    printf(" ");
    break;
  case 1:
    printf("%c", PLAYER_ONE);
    break;
  case 2:
    printf("%c", PLAYER_TWO);
    break;
  }

  *board_col = *board_col + 1;
}

void process_turn(short *attributes, int board[3][3], int *number_of_moves) {
  int row = -1, col = -1;

  if (*attributes & FLAG_TURN) {
    printf("Player 1 turn\n");
  } else {
    printf("Player 2 turn\n");
  }

  take_user_input(&row, &col);

  if (row >= 0 && row <= 2 && col >= 0 && col <= 2) {
    if (*attributes & FLAG_TURN && board[row][col] == 0) {
      board[row][col] = 1;
      *attributes ^= FLAG_TURN;
      *number_of_moves = *number_of_moves + 1;
    } else if (!(*attributes & FLAG_TURN) && board[row][col] == 0) {
      board[row][col] = 2;
      *attributes ^= FLAG_TURN;
      *number_of_moves = *number_of_moves + 1;
    } else {
      printf("Invalid move! Try again\n");
    }
  }

  process_game_over(attributes, board);
}

void take_user_input(int *row, int *col) {
  printf("Choose a row (1-3): ");
  scanf("%d", row);
  *row = *row - 1;

  while (*row < 0 || *row > 2) {
    printf("Invalid row. Please choose again (1-3): ");
    scanf("%d", row);
    *row = *row - 1;
  }

  printf("Choose a col (1-3): ");
  scanf("%d", col);
  *col = *col - 1;

  while (*col < 0 || *col > 2) {
    printf("Invalid col. Please choose again (1-3): ");
    scanf("%d", col);
    *col = *col - 1;
  }
}

void process_game_over(short *attributes, int board[3][3]) {
  int row, col;

  // Check each row
  for (row = 0; row < 3; row++) {
    if (board[row][0] != 0 && board[row][0] == board[row][1] &&
        board[row][1] == board[row][2]) {
      *attributes &= ~FLAG_PLAYING;
    }
  }

  // Check each col
  for (col = 0; col < 3; col++) {
    if (board[0][col] != 0 && board[0][col] == board[1][col] &&
        board[1][col] == board[2][col]) {
      *attributes &= ~FLAG_PLAYING;
    }
  }

  // Check cross
  if ((board[0][0] != 0 && board[0][0] == board[1][1] &&
       board[1][1] == board[2][2]) ||
      (board[0][2] != 0 && board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])) {
    *attributes &= ~FLAG_PLAYING;
  }
}

void end_game(short *attributes, int number_of_moves) {
  printf("Game Over! ");

  if (number_of_moves == MAX_NUMBER_OF_MOVES) {
    printf("Draw!\n");
  } else {
    // NOTE: FLAG_TURN is changed after user moves, so need to check the
    // opposite here
    if (*attributes & FLAG_TURN) {
      printf("Player 2 wins!\n");
    } else {
      printf("Player 1 wins!\n");
    }
  }
}
