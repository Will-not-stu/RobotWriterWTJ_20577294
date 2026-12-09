#include <stdio.h>
#include "../RobotWriterWTJ_20577294/GamePlay.h"

void TestValidation(int Board[3][3], int CurrentPlayer, int *x, int *y);

void TestValidateMove(void)
{
    int Board[3][3] = {0}, CurrentPlayer = 1, x = 0, y = 0;

    printf("Test 1 - Valid box selection, x = 1, y = 3\n");
    TestValidation(Board, CurrentPlayer, &x, &y);

    printf("Test 2 - Below range box selection, x = 0, y = 0, x = 1, y = 3\n");
    TestValidation(Board, CurrentPlayer, &x, &y);

    printf("Test 3 - Above range box selection, x = 4, y = 4, x = 1, y = 3\n");
    TestValidation(Board, CurrentPlayer, &x, &y);

    printf("Test 4 - Box selected already drawn in, x = 1, y = 3, x = 1, y = 3, x = 2, y = 3\n");
    TestValidation(Board, CurrentPlayer, &x, &y);

    printf("Test 5 - 3 invalid box selections in a row, x = 0, y = 0, x = 0, y = 0, x = 0, y = 0\n");
    TestValidation(Board, CurrentPlayer, &x, &y);

    printf("Test 6 - Invalid input, x = abc, y = zxy, x = 1, y = 3\n");
    TestValidation(Board, CurrentPlayer, &x, &y);
  ;

}

void TestValidation(int Board[3][3], int CurrentPlayer, int *x, int *y)
{
    int i = 0, j = 0;
    int Result = ValidateMove(Board, CurrentPlayer, x, y);

    if (Result == 0)
    {
        printf("Test PASSED\n");
    }
    else
    {
        printf("Test FAILED\n");
    }
}