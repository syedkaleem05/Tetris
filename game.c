#include "game.h"
#include "board.h"
#include "tetromino.h"
#include "raylib.h"

int gameOver = 0;

int score = 0;
int level = 1;

float gravitySpeed = 0.5f;

void RestartGame(void)
{
    InitBoard();

    score = 0;
    level = 1;
    gravitySpeed = 0.5f;

    gameOver = 0;

    SpawnPiece();
}

void CheckGameOver(void)
{
    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 4; column++)
        {
            if(GetCell(row, column))
            {
                int boardRow = currentPiece.y + row;
                int boardColumn = currentPiece.x + column;

                if(board[boardRow][boardColumn] != 0)
                {
                    gameOver = 1;
                    return;
                }
            }
        }
    }
}

void ClearFullRows(void)
{
    int linesCleared = 0;

    for(int row = 0; row < BOARD_HEIGHT; row++)
    {
        int full = 1;

        for(int column = 0; column < BOARD_WIDTH; column++)
        {
            if(board[row][column] == 0)
            {
                full = 0;
                break;
            }
        }

        if(full)
        {
            linesCleared++;

            for(int r = row; r > 0; r--)
            {
                for(int c = 0; c < BOARD_WIDTH; c++)
                {
                    board[r][c] = board[r - 1][c];
                }
            }

            for(int c = 0; c < BOARD_WIDTH; c++)
            {
                board[0][c] = 0;
            }

            row--;
        }
    }

    switch(linesCleared)
    {
        case 1: score += 100; break;
        case 2: score += 300; break;
        case 3: score += 500; break;
        case 4: score += 800; break;
    }

    level = (score / 1000) + 1;

    gravitySpeed = 0.5f - ((level - 1) * 0.04f);

    if(gravitySpeed < 0.08f)
    {
        gravitySpeed = 0.08f;
    }
}

void Gravity(void)
{
    static float fallTimer = 0.0f;

    fallTimer += GetFrameTime();

    if(fallTimer >= gravitySpeed)
    {
        if(CanMovePiece(0, 1))
        {
            currentPiece.y++;
        }
        else
        {
            LockPiece();
            ClearFullRows();
            SpawnPiece();
            CheckGameOver();
        }

        fallTimer = 0.0f;
    }
}

void Movement(void)
{
    if(IsKeyPressed(KEY_LEFT))
    {
        if(CanMovePiece(-1, 0))
        {
            currentPiece.x--;
        }
    }

    if(IsKeyPressed(KEY_RIGHT))
    {
        if(CanMovePiece(1, 0))
        {
            currentPiece.x++;
        }
    }

    if(IsKeyPressed(KEY_DOWN))
    {
        if(CanMovePiece(0, 1))
        {
            currentPiece.y++;
        }
    }

    if(IsKeyPressed(KEY_UP))
    {
        int oldRotation = currentPiece.rotation;

        RotatePiece();

    if(!CanMovePiece(0, 0))
    {
        currentPiece.rotation = oldRotation;
    }
}

    if(gameOver && IsKeyPressed(KEY_R))
    {
        RestartGame();
    }
}

int CanMovePiece(int dx, int dy)
{
    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 4; column++)
        {
            if(GetCell(row, column))
            {
                int newRow = currentPiece.y + row + dy;
                int newColumn = currentPiece.x + column + dx;

                if(newColumn < 0 || newColumn >= BOARD_WIDTH)
                {
                    return 0;
                }

                if(newRow >= BOARD_HEIGHT)
                {
                    return 0;
                }

                if(newRow >= 0 &&
                   board[newRow][newColumn] != 0)
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}