#ifndef GamePlay_H
#define GamePlay_H

#include "ShapeData.h"


/* Controls the game logic, switching player turns until a winner is identified, a draw occurs or an error is detected, 0 is returned on successful game completion and 1 is returned on failure*/
int PlayGame(const Shape *shapes, const int PlayerShapes [2], float BoxSize, const float ScaleFactor [2], const float offsetX [2], const float offsetY [2], const float Xmin [2], const float Ymax [2]);

/* Obtains and validates the current players grid co-ordinate selection ensuring that the selected box is not occupied and within the range given, 0 is returned on success and 1 is returned on failure */
int ValidateMove(const int Board [3][3], int CurrentPlayer, int *x, int *y);

/* Scales and translates the original shape co-ordinates into the selected box without modififying any of the source data, hence the const data declarations */
void TransformCoord(const Shape *shape, Point *TransformedPoints, float BoxSize, const float ScaleFactor, const float offsetX, const float offsetY, const float Xmin, const float Ymax, int x, int y);

/* Checks all rows, columns and diagonals for 3 of the same shape, the endpoints of the winning line are stored, 0 is returned on success and 1 is returned on failure */
int CheckForWinner(const int Board [3][3], int CurrentPlayer, int *StartRow, int *StartColumn, int *EndRow, int *EndColumn);


#endif