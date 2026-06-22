#include "board.h"
#include "tetromino.h"
#include "raylib.h"

int board[BOARD_HEIGHT][BOARD_WIDTH];

void InitBoard(void)
{
    for(int row = 0; row < BOARD_HEIGHT; row++)
    {
        for(int column = 0; column < BOARD_WIDTH; column++)
        {
            board[row][column] = 0;
        }
    }
}

void DrawBoard(int boardX, int boardY)
{
    for(int row = 0; row < BOARD_HEIGHT; row++)
    {
        for(int column = 0; column < BOARD_WIDTH; column++)
        {
            int x = boardX + (column * CELL_SIZE);
            int y = boardY + (row * CELL_SIZE);

            if(board[row][column] != 0)
            {
                Color color =
                    GetPieceColor(board[row][column] - 1);

                DrawRectangle(
                    x,
                    y,
                    CELL_SIZE,
                    CELL_SIZE,
                    color
                );

                DrawRectangleLines(
                    x,
                    y,
                    CELL_SIZE,
                    CELL_SIZE,
                    BLACK
                );
            }

            DrawRectangleLines(
                x,
                y,
                CELL_SIZE,
                CELL_SIZE,
                DARKGRAY
            );
        }
    }
}