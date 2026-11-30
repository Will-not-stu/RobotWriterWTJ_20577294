#ifndef GamePlay_H
#define GamePlay_H

#include "ShapeData.h"

int PlayGame(const Shape *shapes, const int PlayerShapes [2], float BoxSize, const float ScaleFactor [2], const float offsetX [2], const float offsetY [2], const float Xmin [2], const float Ymax [2]);
int ValidateMove(const int Board [3][3], int CurrentPlayer, int *x, int *y);
void TransformCoord(const Shape *shape, Point *TransformedPoints, float BoxSize, const float ScaleFactor, const float offsetX, const float offsetY, const float Xmin, const float Ymax, int x, int y);
int CheckForWinner(const int Board [3][3], int CurrentPlayer, int *StartRow, int *StartColumn, int *EndRow, int *EndColumn);


#endif