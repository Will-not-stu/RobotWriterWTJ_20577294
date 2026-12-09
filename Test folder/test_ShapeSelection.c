#include <stdio.h>
#include <string.h>
#include "../RobotWriterWTJ_20577294/ShapeData.h"
#include "../RobotWriterWTJ_20577294/GameSetup.h"


void ShapeSelectionTests(Shape *shapes, int numShapes, int ExpectedShape1, int ExpectedShape2);

void TestShapeSelection(void)
{
    int numShapes = 5;
    Shape shapes[5] = {0};

    strcpy(shapes[0].shapeName, "SQUARE");
    strcpy(shapes[1].shapeName, "CIRCLE");
    strcpy(shapes[2].shapeName, "STAR");
    strcpy(shapes[3].shapeName, "HEXAGON");
    strcpy(shapes[4].shapeName, "CUSTOM_SHAPE");

    printf("Test 1 - Valid shape index selection, P1 = 1, P2 = 3\n");
    ShapeSelectionTests(shapes, numShapes, 0, 2);

    printf("Test 2 - Below the range shape index selection, P1 = -1, P1 = 1 P2 = 2\n");
    ShapeSelectionTests(shapes, numShapes, 0, 1);

    printf("Test 3 - Above the range index selection, P1 = 6, P1 = 5, P2 = 4\n");
    ShapeSelectionTests(shapes, numShapes, 4, 3);

    printf("Test 4 - Duplicate shape index selection, P1 = 1, P2 = 1, P2 = 3\n");
    ShapeSelectionTests(shapes, numShapes, 0, 2);

    printf("Test 5 - Zero shape index selection, P1 = 0, P1 = 1, P2 = 3\n");
    ShapeSelectionTests(shapes, numShapes, 0, 2);

    printf("Test 6 - Non-numerical shape index selection, P1 = abc, P1 = 1, P2 = 3\n");
    ShapeSelectionTests(shapes, numShapes, 0, 2);

    printf("Test 7 - Multiple Invalid inputs, P1 = -1, P1 = -1, P1 = -1\n");
    ShapeSelectionTests(shapes, numShapes, -1, 0);
    printf("A failed test here is actually successful");

    printf("Test 8 - Excess inputs, P1 = 12, P1 = 1, P2 = 3\n");
    ShapeSelectionTests(shapes, numShapes, 0, 2);

    printf("Test 9 - Attempts counter reset, P1 = 0, P1 = 0, P1 =1, P2 = 0, P2 = 0, P2 = 2\n");
    ShapeSelectionTests(shapes, numShapes, 0, 1);
    
    

}

void ShapeSelectionTests(Shape *shapes, int numShapes, int ExpectedShape1, int ExpectedShape2)
{
    int player1Shape = -1, player2Shape = -1;

    int Result = ShapeSelection(shapes, numShapes, &player1Shape, &player2Shape);
    if (player1Shape == ExpectedShape1 && player2Shape == ExpectedShape2 && Result == 0)
    {
        printf("Test PASSED\n");
    }
    else
    {
        printf("Test FAILED\n");
    }

    printf("Expected player 1's shape: %d\n", ExpectedShape1);
    printf("Actual player 1's selected shape: %d\n", player1Shape);

    printf("Expected player 2's shape: %d\n", ExpectedShape2);
    printf("Actual player 2's selected shape: %d\n", player2Shape);
}