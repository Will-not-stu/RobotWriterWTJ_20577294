#include <stdio.h>
#include <math.h>
#include <string.h>

#include "GameSetup.h"

void TestShapeScale(void)
{
    float BoxSize = 30.0f, ScaleFactor, offsetX, offsetY, Xmin, Ymax;
    int Result;

    Point points [4];

    Shape shape = {.shapeName = "SQUARE", .numPoints = 4, .points = points};

    memcpy(points, (Point[4]){{16, 0, 1}, {16, 16, 1}, {0, 16, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 1: Square\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);               // returned results wil be floating points
    if (Result == 0 && fabsf(ScaleFactor - 1.625f) < 0.001f && fabsf(offsetX - 2.0f) < 0.001f && fabsf(offsetY - 2.0f) < 0.001f && fabsf(Xmin - 0.0f) < 0.001 && fabsf(Ymax - 16.0f) < 0.001f)
        {
            printf("Test PASSED\n\n");
        }                             
    else
        {
            printf("Test FAILED\n\n");
        }                                                                 // == applies to int, a tolerance using fabs must be applied

    memcpy(points, (Point[4]){{16, 0, 1}, {16, 8, 1}, {0, 8, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 2: Wide rectangle\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);
    if (Result == 0 && fabsf(ScaleFactor - 1.625f) < 0.001f && fabsf(offsetX - 2.0f) < 0.001f && fabsf(offsetY - 8.5f) < 0.001f && fabsf(Xmin - 0.0f) < 0.001 && fabsf(Ymax - 8.0f) < 0.001f)
        {
            printf("Test PASSED\n\n");
        }  
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(points, (Point[4]){{8, 0, 1}, {8, 16, 1}, {0, 16, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 3: Tall rectangle\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);
    if (Result == 0 && fabsf(ScaleFactor - 1.625f) < 0.001f && fabsf(offsetX - 8.5f) < 0.001f && fabsf(offsetY - 2.0f) < 0.001f && fabsf(Xmin - 0.0f) < 0.001 && fabsf(Ymax - 16.0f) < 0.001f)
        {
            printf("Test PASSED\n\n");
        }  
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(points, (Point[4]){{0, 0, 1}, {0, 16, 1}, {0, 8, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 4: 0 width\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);
    if (Result == 1 )
        {
            printf("Test PASSED\n\n");
        }  
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(points, (Point[4]){{16, 0, 1}, {8, 0, 1}, {4, 0, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 5: 0 height\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);
    if (Result == 1 )
        {
            printf("Test PASSED\n\n");
        }  
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(points, (Point[4]){{0, 0, 1}, {0, 0, 1}, {0, 0, 1}, {0, 0, 1}}, sizeof(points));
    printf("Test 6: 0 dimensions\n");
    Result = ShapeScale(BoxSize, &shape, &ScaleFactor, &offsetX, &offsetY, &Xmin, &Ymax);
    if (Result == 1)
        {
            printf("Test PASSED\n\n");
        }  
    else
        {
            printf("Test FAILED\n\n");
        }

}