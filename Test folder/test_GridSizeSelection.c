#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../RobotWriter5.0_Skeleton/ShapeData.h"
#include "../RobotWriter5.0_Skeleton/GameSetup.h"

void SelectionTests(float ExpectedGrid);

void TestGridSelection()
{

    printf("Test 1 - Valid grid selection, size = 35\n");
    SelectionTests(35);

    printf("Test 2 - Below allowed range grid selection, size = 29, size = 30\n");
    SelectionTests(30);

    printf("Test 3 - Above allowed range grid selection, size = 101, size = 30\n");
    SelectionTests(30);

    printf("Test 4 - Invalid grid selection, size = abc, size = 30\n");
    SelectionTests(30);

    printf("Test 5 - Valid grid selection, size = 0, size = 0, size = 0\n");
    SelectionTests(0);
    printf("A failed test here is actually successful\n");

}

void SelectionTests(float ExpectedGrid)
{
    float GridSize = 0;
    int Result = GridSizeSelection(&GridSize);
    if (Result == 0 && GridSize == ExpectedGrid)
    {
        printf("Test PASSED\n");
    }
    else
    {
        printf("Test FAILED\n");
    }

    printf("Expected grid size = %f\n", ExpectedGrid);
    printf("Actual grid size = %f\n", GridSize);
}