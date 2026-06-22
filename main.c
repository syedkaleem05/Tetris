#include "raylib.h"
#include <stdio.h>

#include "board.h"
#include "tetromino.h"
#include "game.h"

int main(void)
{
    InitWindow(900, 600, "Tetris");

    InitBoard();
    InitPiece();

    int boardPixelWidth = BOARD_WIDTH * CELL_SIZE;
    int boardPixelHeight = BOARD_HEIGHT * CELL_SIZE;

    int boardX = 250;
    int boardY = 50;

    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        Movement();

        if(!gameOver)
        {
            Gravity();
        }

        BeginDrawing();

        ClearBackground(BLACK);

        DrawBoard(boardX, boardY);
        DrawPiece(boardX, boardY);

        DrawText("TETRIS", 40, 30, 40, WHITE);

        DrawLine(200, 0, 200, 600, DARKGRAY);

        char scoreText[50];
        sprintf(scoreText, "Score: %d", score);

        DrawText(scoreText, 20, 120, 25, WHITE);

        char levelText[50];
        sprintf(levelText, "Level: %d", level);

        DrawText(levelText, 20, 160, 25, WHITE);

        DrawText("Controls", 20, 240, 25, YELLOW);

        DrawText("Left  - Move", 20, 280, 20, WHITE);
        DrawText("Right - Move", 20, 310, 20, WHITE);
        DrawText("Down  - Drop", 20, 340, 20, WHITE);
        DrawText("Up    - Rotate", 20, 370, 20, WHITE);

        if(gameOver)
        {
            DrawRectangle(
                220,
                180,
                460,
                180,
                Fade(BLACK, 0.85f)
            );

            DrawText(
                "GAME OVER",
                295,
                210,
                50,
                RED
            );

            DrawText(
                "Press R to Restart",
                300,
                280,
                25,
                WHITE
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}