#ifndef BOARD_H
#define BOARD_H

#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define CELL_SIZE 25

extern int board[BOARD_HEIGHT][BOARD_WIDTH];

void InitBoard(void);
void ClearFullRows(void);
void DrawBoard(int boardX, int boardY);

#endif