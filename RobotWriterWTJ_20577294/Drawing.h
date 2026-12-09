#ifndef Drawing_H
#define Drawing_H

#include "ShapeData.h"

/* SendCommands is a void function so no way to error check the drawing functions */

/* Generates and outputs g code for the 4 internal lines of the playing grid */
void GridDrawing(float GridSize, float BoxSize);

/* Converts the transformed stroke data and produces the g code movement and pen state instructions */
void DrawShape(const Point *TransformedPoints, int NumPoints);      

/* Generates the g code using the supplied winning line co-ordinates and produces the line from the centre of the start and end shape */
void DrawWinningLine(float BoxSize, int StartRow, int StartColumn, int EndRow, int EndColumn, float offsetX, float offsetY);



#endif