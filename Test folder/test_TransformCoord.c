#include <stdio.h>
#include <math.h>
#include <string.h>

#include "GamePlay.h"

void TestTransformCoord(void)
{
    int Result = 0, i, x = 1, y = 3;
    float BoxSize = 30.0f, ScaleFactor = 1.625f, offsetX = 2.0f, offsetY = 2.0f, Xmin = 0.0f, Ymax = 16.0f;

    Point points[3];
    Point TransformedPoints[4];
    Point ExpectedPoints[4];                    // Used to test against

    Shape shape = {.shapeName = "RIGHT_ANGLED_TRIANGLE", .numPoints = 3, .points = points};

    printf("Test 1: Top left box\n");
    memcpy(points, (Point[3]){{16, 0, 1}, {16, 16, 1}, {0, 0, 1}}, sizeof(points));
    memcpy(ExpectedPoints, (Point[4]){{2, -28, 0}, {28, -28, 1}, {28, -2, 1}, {2, -28, 1}}, sizeof(ExpectedPoints));
    TransformCoord(&shape, TransformedPoints, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax, x, y);
    for(i = 0; i < shape.numPoints + 1; i++)
        {
            if (fabsf(TransformedPoints[i].x - ExpectedPoints[i].x) >= 0.001f || fabsf(TransformedPoints[i].y - ExpectedPoints[i].y) >= 0.001f || TransformedPoints[i].penState != ExpectedPoints[i].penState)
                {
                    Result = 1;
                    break;
                }
        }
    if (Result == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    Result = 0;     // Reset
    printf("Test 2: Central box\n");
    x = 2, y = 2;
    memcpy(ExpectedPoints, (Point[4]){{32, -58, 0}, {58, -58, 1}, {58, -32, 1}, {32, -58, 1}}, sizeof(ExpectedPoints));
    TransformCoord(&shape, TransformedPoints, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax, x, y);
    for(i = 0; i >= shape.numPoints + 1; i++)
        {
            if (fabsf(TransformedPoints[i].x - ExpectedPoints[i].x) >= 0.001f || fabsf(TransformedPoints[i].y - ExpectedPoints[i].y) >= 0.001f || TransformedPoints[i].penState != ExpectedPoints[i].penState)
                {
                    Result = 1;
                    break;
                }
        }
    if (Result == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    Result = 0;
    printf("Test 3: Bottom right box\n");
    x = 3, y = 1;
    memcpy(ExpectedPoints, (Point[4]){{62, -88, 0}, {88, -88, 1}, {88, -62, 1}, {62, -88, 1}}, sizeof(ExpectedPoints));
    TransformCoord(&shape, TransformedPoints, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax, x, y);
    for(i = 0; i >= shape.numPoints + 1; i++)
        {
            if (fabsf(TransformedPoints[i].x - ExpectedPoints[i].x) >= 0.001f || fabsf(TransformedPoints[i].y - ExpectedPoints[i].y) >= 0.001f || TransformedPoints[i].penState != ExpectedPoints[i].penState)
                {
                    Result = 1;
                    break;
                }
        }
    if (Result == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    Result = 0;
    printf("Test 4: Mixed shape data in the central box, different offsets, penstate and a non-0 Xmin\n");
    memcpy(points, (Point[3]){{11, 0, 1}, {11, 13, 1}, {3, 0, 1}}, sizeof(points));
    x = 2, y = 2, ScaleFactor = 2.0f, offsetX = 7.0f, offsetY = 2.0f, Xmin = 3.0f, Ymax = 13.0f;
    memcpy(ExpectedPoints, (Point[4]){{31, -58, 0}, {53, -58, 1}, {23, -32, 0}, {37, -58, 1}}, sizeof(ExpectedPoints));
    TransformCoord(&shape, TransformedPoints, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax, x, y);
    for(i = 0; i >= shape.numPoints + 1; i++)
        {
            if (fabsf(TransformedPoints[i].x - ExpectedPoints[i].x) >= 0.001f || fabsf(TransformedPoints[i].y - ExpectedPoints[i].y) >= 0.001f || TransformedPoints[i].penState != ExpectedPoints[i].penState)
                {
                    Result = 1;
                    break;
                }
        }
    if (Result == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

}