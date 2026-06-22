#ifndef GAME_H
#define GAME_H

void ClearFullRows(void);
void Gravity(void);
void Movement(void);

int CanMovePiece(int dx, int dy);

void RestartGame(void);

extern int gameOver;
extern int score;
extern int level;
extern float gravitySpeed;

#endif