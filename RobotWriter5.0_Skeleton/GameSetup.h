#ifndef GameSetup_H
#define GameSetup_H

#include "ShapeData.h"


/* Displays available shapes and validates each players selection, ensuring that both players select different shapes, 0 is returned on success and 1 is returned on failure */
int ShapeSelection(Shape *shapes, int numShapes, int *player1Shape, int *player2Shape);

/* Obtains and validates a grid size between 30 and 100 [mm], 0 is returned on success and 1 is returned on failure*/
int GridSizeSelection(float *GridSize);

/* Calculates the scale factor and centering offsets required to fit a shape in a box with 2 [mm] padding, 0 is returned on success and 1 is returned on failure */
int ShapeScale(float BoxSize, const Shape *shape, float *ScaleFactor, float *offsetX, float *offsetY, float *Xmin, float *Ymax);


#endif