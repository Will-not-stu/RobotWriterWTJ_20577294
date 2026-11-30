#ifndef GameSetup_H
#define GameSetup_H

#include "ShapeData.h"

int ShapeSelection(Shape *shapes, int numShapes, int *player1Shape, int *player2Shape);
int GridSizeSeleciton(float *GridSize);
int ShapeScale(float BoxSize, const Shape *shape, float *ScaleFactor, float *offsetX, float *offsetY, float *Xmin, float *Ymax);
#endif