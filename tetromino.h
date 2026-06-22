#ifndef TETROMINO_H
#define TETROMINO_H

#include "raylib.h"

struct Tetromino
{
    int type;
    int x;
    int y;
    int rotation;
};

extern struct Tetromino currentPiece;
extern int tetrominoes[7][4][4];

void InitPiece(void);
void SpawnPiece(void);
void LockPiece(void);
void DrawPiece(int boardX, int boardY);

void RotatePiece(void);

int GetCell(int row, int column);

Color GetPieceColor(int type);

#endif