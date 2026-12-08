#include <stdio.h>
#include <string.h>
#include "GamePlay.h"

void TestCheckForWinner(void)
{
    int StartRow, StartColumn, EndRow, EndColumn, CurrentPlayer = 1;
    int Board [3][3];

    memcpy(Board, (int[3][3]){{1, 1, 1}, {2, 2, 0}, {0, 0, 0}}, sizeof(Board));
    printf("Test 1: Horizontal winning line\n\n");
    int Result = CheckForWinner(Board, CurrentPlayer,&StartRow, &StartColumn, &EndRow, &EndColumn);
    if (Result == 1 && StartRow == 0 && EndRow == 0 && StartColumn == 0 && EndColumn == 2)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(Board, (int[3][3]){{1, 2, 0}, {1, 2, 0}, {1, 0, 0}}, sizeof(Board));
    printf("Test 2: Vertical winning line\n\n");
    Result = CheckForWinner(Board, CurrentPlayer,&StartRow, &StartColumn, &EndRow, &EndColumn);
    if (Result == 1 && StartRow == 0 && EndRow == 2 && StartColumn == 0 && EndColumn == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(Board, (int[3][3]){{1, 0, 0}, {2, 1, 0}, {0, 2, 1}}, sizeof(Board));
    printf("Test 3: Leading diagonal winning line\n\n");
    Result = CheckForWinner(Board, CurrentPlayer,&StartRow, &StartColumn, &EndRow, &EndColumn);
    if (Result == 1 && StartRow == 0 && EndRow == 2 && StartColumn == 0 && EndColumn == 2)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(Board, (int[3][3]){{0, 2, 1}, {0, 1, 0}, {1, 2, 2}}, sizeof(Board));
    printf("Test 4: Alternate diagonal winning line\n\n");
    Result = CheckForWinner(Board, CurrentPlayer,&StartRow, &StartColumn, &EndRow, &EndColumn);
    if (Result == 1 && StartRow == 0 && EndRow == 2 && StartColumn == 2 && EndColumn == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }

    memcpy(Board, (int[3][3]){{2, 1, 1}, {1, 2, 2}, {1, 2, 1}}, sizeof(Board));
    printf("Test 5: Draw\n\n");
    Result = CheckForWinner(Board, CurrentPlayer,&StartRow, &StartColumn, &EndRow, &EndColumn);
    if (Result == 0)
        {
            printf("Test PASSED\n\n");
        }
    else
        {
            printf("Test FAILED\n\n");
        }   

}


