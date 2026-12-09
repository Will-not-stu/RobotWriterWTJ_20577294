#include <stdio.h>
#include <stdlib.h>

#include "ShapeData.h"

void TestFreeShapeData(void)
{
    Shape *shapes = NULL;
    int numShapes = 0;

    printf("Test 1: Fully allocated shape data for 2 shapes memory release\n");
    numShapes = 2;
    shapes = calloc(numShapes, sizeof(Shape));
    if (shapes == NULL)
        {
            printf("Shape allocation failed before test could proceed\n\n");
            return;
        }

    shapes[0].numPoints = 60;
    shapes[1].numPoints = 4;
    shapes[0].points = calloc(60, sizeof(Point));
    shapes[1].points = calloc(4, sizeof(Point));

    if (shapes[0].points == NULL || shapes[1].points == NULL)
        {
            FreeShapeData(&shapes, &numShapes);
            printf("Stroke allocation failed before test could proceed\n\n");
            return;
        }

    FreeShapeData(&shapes, &numShapes);
    if (shapes == NULL && numShapes == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    printf("Test 2: Partially allocated shape data released\n");
    numShapes = 2;
    shapes = calloc(numShapes, sizeof(Shape));
    if (shapes == NULL)
        {
            printf("Shape allocation failed before test could proceed\n\n");
            return;
        }

    shapes[0].numPoints = 60;
    shapes[0].points = calloc(60, sizeof(Point));
    shapes[1].points = NULL;
    if (shapes[0].points == NULL)
        {
            FreeShapeData(&shapes, &numShapes);
            printf("Stroke allocation failed before test could proceed\n\n");
            return;
        }

    FreeShapeData(&shapes, &numShapes);
    if (shapes == NULL && numShapes == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    printf("Test 3: NULL allocated shape data release\n");
    numShapes = 2;
    shapes = calloc(numShapes, sizeof(Shape));
    if (shapes == NULL)
        {
            printf("Shape allocation failed before test could proceed\n\n");
            return;
        }

    shapes[0].points = NULL;
    shapes[1].points = NULL;

    FreeShapeData(&shapes, &numShapes);
    if (shapes == NULL && numShapes == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    printf("Test 4: Repeated call of FreeShapeData function\n");
    numShapes = 1;
    shapes = calloc(numShapes, sizeof(Shape));
    if (shapes == NULL)
        {
            printf("Shape allocation failed before test could proceed\n\n");
            return;
        }

    shapes[0].numPoints = 60;
    shapes[0].points = calloc(60, sizeof(Point));

    if (shapes[0].points == NULL)
        {
            FreeShapeData(&shapes, &numShapes);
            printf("Stroke allocation failed before test could proceed\n\n");
            return;
        }

    FreeShapeData(&shapes, &numShapes);
    FreeShapeData(&shapes, &numShapes);
    if (shapes == NULL && numShapes == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }
}