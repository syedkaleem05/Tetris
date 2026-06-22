#include "tetromino.h"
#include "board.h"
#include "raylib.h"
#include "game.h"

struct Tetromino currentPiece;

int tetrominoes[7][4][4] =
{
    // I
    {
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // O
    {
        {1,1,0,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // T
    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // L
    {
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // J
    {
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // S
    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    // Z
    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    }
};

Color GetPieceColor(int type)
{
    switch(type)
    {
        case 0: return SKYBLUE;
        case 1: return YELLOW;
        case 2: return PURPLE;
        case 3: return ORANGE;
        case 4: return BLUE;
        case 5: return GREEN;
        case 6: return RED;
    }

    return WHITE;
}

void InitPiece(void)
{
    SpawnPiece();
}

void SpawnPiece(void)
{
    currentPiece.type = GetRandomValue(0, 6);
    currentPiece.x = 3;
    currentPiece.y = 0;
    currentPiece.rotation = 0;
}

void LockPiece(void)
{
    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 4; column++)
        {
            if(GetCell(row, column))
            {
                int boardRow = currentPiece.y + row;
                int boardColumn = currentPiece.x + column;

                board[boardRow][boardColumn] =
                    currentPiece.type + 1;
            }
        }
    }
}

void DrawPiece(int boardX, int boardY)
{
    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 4; column++)
        {
            if(GetCell(row, column))
            {
                int x =
                    boardX +
                    ((currentPiece.x + column) * CELL_SIZE);

                int y =
                    boardY +
                    ((currentPiece.y + row) * CELL_SIZE);

                DrawRectangle(
                    x,
                    y,
                    CELL_SIZE,
                    CELL_SIZE,
                    GetPieceColor(currentPiece.type)
                );

                DrawRectangleLines(
                    x,
                    y,
                    CELL_SIZE,
                    CELL_SIZE,
                    BLACK
                );
            }
        }
    }
}

void RotatePiece(void)
{
    if(currentPiece.type == 1)
    {
        return;
    }

    int oldRotation = currentPiece.rotation;

    currentPiece.rotation =
        (currentPiece.rotation + 1) % 4;

    if(!CanMovePiece(0, 0))
    {
        currentPiece.rotation = oldRotation;
    }
}

int GetCell(int row, int column)
{
    switch(currentPiece.rotation)
    {
        case 0:
            return tetrominoes[currentPiece.type][row][column];

        case 1:
            return tetrominoes[currentPiece.type][3 - column][row];

        case 2:
            return tetrominoes[currentPiece.type][3 - row][3 - column];

        case 3:
            return tetrominoes[currentPiece.type][column][3 - row];
    }

    return 0;
}