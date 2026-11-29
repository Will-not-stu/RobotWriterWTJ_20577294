#ifndef Drawing_H
#define Drawing_H

#include "ShapeData.h"

void GridDrawing(float GridSize, float BoxSize);
void DrawShape(const Point *TransformedPoints, int NumPoints);      // SendCommands is a void function so no way to error check


#endif