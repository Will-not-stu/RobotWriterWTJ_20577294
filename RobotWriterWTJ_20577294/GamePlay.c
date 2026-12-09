/* File: GamePlay.c
* Author: William Jenner
* 
* Source file description:
*   Controls the game play logic sequence, which includes player alternation, each players move
*   validation, the updating of the board and winner detection/ draw detection. The co-ordinate
*   transformations for each shape to the respective selected box are handled in this game
*   sequence.
*/


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "GamePlay.h"
#include "Drawing.h"

int PlayGame(const Shape *shapes, const int PlayerShapes [2], float BoxSize, const float ScaleFactor [2], const float offsetX [2], const float offsetY [2], const float Xmin [2], const float Ymax [2])
{
    int Board [3][3] = {0}, numTurns = 0, x, y;                     // x, y stores grid coordinates of the box selected by the current player, Board states: 0 = empty, 1 = player 1 and 2 = player 2
    int StartRow, EndRow, StartColumn, EndColumn, i, j;
    srand(time(NULL));                                              // Seed the random number generator using the current time 

/* Establish which player goes first using a random number generator to avoid more user input validation */
    int CurrentPlayer = (rand() %2) + 1;                             // Randomly generates either 0 or 1 then adds 1 to make sure it is either player 1 or player 2
    printf("\n\nPlayer %d will go first\n\n", CurrentPlayer);

/* Display grid coordinate system */
    Sleep(500);
    printf("The grid coordinates are set out as (x, y)\n");
    Sleep(500);
    printf("The grid coordinate system is shown below:\n\n");
    for (y = 3; y >= 1; y--)                                  // According to the brief, bottom left of the grid = 1,1 and top right = 3,3
        {
            for (x = 1; x <= 3; x++)
                {
                    Sleep(250);                             
                    printf(" (%d,%d) ", x, y);                  // Displays coordinate of the box in the box
                    if (x < 3)
                        {
                            printf("|");                        // Vertical grid border formatting
                        }
                }
            printf("\n");
            if (y > 1)
                {
                    printf("-------+-------+-------\n");        // Horizontal grid border formatting
                }
        }
    printf("\nPlease enter your co-ordinates in the format: x y\n");
    Sleep(500);
    printf("You will be given 3 attempts to select a valid box\n\n");
    Sleep(500);

/* Game loop that runs until a winner is found or all 9 turns are taken */
    while(numTurns < 9)
        {
            /* Obtain and validate the current players coordinate selection */
            if (ValidateMove(Board, CurrentPlayer, &x, &y) != 0)
                {
                    return 1;
                }
            
            /* Transform coordinates of the current players shape, according to their selected coordinates */
            Point *TransformedPoints = NULL;
            int NumPoints = shapes[PlayerShapes[CurrentPlayer - 1]].numPoints + 1;    // Additional pen up movement locates the shape origin
            TransformedPoints = calloc(NumPoints, sizeof(Point));                         
                                                                        
            if (TransformedPoints == NULL)
                {
                    printf("\n\n[ERROR]: Transformed shape memory allocation failed for player %d's shape: '%s'\n", CurrentPlayer, shapes->shapeName);
                    return 1;
                }

            TransformCoord(&shapes[PlayerShapes[CurrentPlayer - 1]], TransformedPoints, BoxSize, ScaleFactor[CurrentPlayer - 1], offsetX[CurrentPlayer - 1], offsetY[CurrentPlayer - 1], Xmin[CurrentPlayer - 1], Ymax[CurrentPlayer - 1], x, y);

            /* Draw the shape */
            DrawShape(TransformedPoints, NumPoints);
            free(TransformedPoints);                        // Free the memory allocated for transformed points so that it can be reallocated for the next turn
            TransformedPoints = NULL;                       // Reset pointer back to pointing at nothing

            /* Update the board array and increment numTurns then display the current board */
            Board[3 - y][x - 1] = CurrentPlayer;
            numTurns++;

            printf("After %d turns the board currently looks like this:\n\n", numTurns);

            /* Start by displaying column coordinates */
            printf("          [1] [2] [3]  (X)\n\n");
            for (i = 0; i < 3; i++)
                {
                    /* Display the row coordinate */
                    printf("     [%d]  ", 3 - i);

                    for (j = 0; j < 3; j++)
                        {
                            Sleep(250);
                            if (Board[i][j] == 0)
                                {
                                    printf(" . ");                  // . indicates a square not selected, neater than 0 or o
                                }
                            else
                                {
                                    printf(" %d ", Board[i][j]);
                                }
                            if (j < 2)
                                {
                                    printf("|");                    // Vertical grid line
                                }
                        }
                    printf("\n");
                    if (i < 2)
                        {
                            printf("          ---+---+---\n");                      // Horizontal grid lines
                        }
                }
                printf("\n     (Y)\n\n");

            /* If numTurns >=5 then check for winner begins */
            if (numTurns >= 5)
                {
                    if(CheckForWinner(Board, CurrentPlayer, &StartRow, &StartColumn, &EndRow, &EndColumn) == 1)        // i.e. a winner is found
                        {
                            /* Implement Draw winning line */
                            DrawWinningLine(BoxSize, StartRow, StartColumn, EndRow, EndColumn, offsetX[CurrentPlayer - 1], offsetY[CurrentPlayer - 1]);
                            return 0;
                        }
                    if (numTurns == 9)
                        {
                            printf("Draw: No winner was found in the 9 turns of the game\n");
                            printf("Shake hands and if you want to play again remember to remove the paper\n");
                            return 0;
                        }
                }

            /* Switch player */
            printf("Player %d's turn is over, switching to Player %d's turn\n\n", CurrentPlayer, 3 - CurrentPlayer);
            CurrentPlayer = 3 - CurrentPlayer;                                           // 3-2 = 1 and 3-1 = 2 so will always switch to the next player
        }
    return 0;
}

int ValidateMove(const int Board[3][3], int CurrentPlayer, int *x, int *y)
{
    int Result;                  // User input validation variables used in previous functions
    int attempts = 0;
    char Input [100], ExtraData;

/* User input validation loop */
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));                                                    // Windows function, COMMENT OUT IF USING A MAC
    while(1)
        {
            printf("Player %d please enter your selected box co-ordinates 'x y': ", CurrentPlayer);
            fflush(stdout);                                                                                     

            if(fgets(Input, sizeof(Input), stdin) == NULL)
                {
                    printf("\n\n[ERROR]: Unable to read player %d's co-ordinates\n", CurrentPlayer);
                    return 1;
                }

            Result = sscanf(Input, "%d %d %c", x, y, &ExtraData);
            printf("\n");
 
            /* Specific error checking of user input*/
            if (Result == EOF)                                              
                {
                    printf("\n\n[ERROR]: No co-ordinates entered\n");
                }
            else if (Result == 0)
                {
                    printf("\n\n[ERROR]: Co-ordinates must be whole numbers\n");
                }
            else if (Result == 1)
                {
                    printf("\n\n[ERROR]: There is a missing or invalid y co-ordinate\n");
                }
            else if (Result > 2)
                {
                    printf("\n\n[ERROR]: Enter only 2 co-ordinates\n");
                }
            else if (*x < 1 || *x > 3)
                {
                    printf("\n\n[ERROR]: The x co-ordinate (%d) must be between 1 and 3\n", *x);
                }
            else if (*y < 1 || *y > 3)
                {
                    printf("\n\n[ERROR]: The y co-ordinate (%d) must be between 1 and 3\n", *y);
                }
            else if (Board[3 - *y][*x - 1] != 0)
                {
                    printf("\n\n[ERROR]: Box (%d, %d) is occupied\n", *x, *y);
                }
            else
                {
                    return 0;
                }
            

            
            attempts++;

            if (attempts >= 3)
                {
                    printf("\n\n[ERROR]: You have made too many attempts to select a valid box\n");
                    return 1;
                }
            
            printf("Attempts remaining: %d\n", 3 - attempts);
        }


}



void TransformCoord(const Shape *shape, Point *TransformedPoints, float BoxSize, const float ScaleFactor, const float offsetX, const float offsetY, const float Xmin, const float Ymax, int x, int y)
{
    int Column = x - 1, Row = 3 - y, i;                                     // Chosen grid co-ordinates must be converted into Board array indices
    float BoxOriginX, BoxOriginY, BoundedOriginX, BoundedOriginY;

/* Find the top left coordinate of the selected box */
    BoxOriginX = Column * BoxSize;
    BoxOriginY = Row * BoxSize * -1;                // Y-coords are negative for the robot

/* Include the offsets to find the top left corner of the scaled bounding box */
    BoundedOriginX = BoxOriginX + offsetX;
    BoundedOriginY = BoxOriginY - offsetY;

/* Find the (0,0) starting origin of the shape stroke data */
    TransformedPoints[0].x = BoundedOriginX - ScaleFactor * Xmin;               // All this does is if the first stroke data has the pen down then it doesnt start drawing from the grids 0,0
    TransformedPoints[0].y = BoundedOriginY - ScaleFactor * Ymax;
    TransformedPoints[0].penState = 0;

/* Instigate a for loop to store each new coordinate in a temporary array */
    for(i = 0; i < shape->numPoints; i++)
        {
            /* Transform the x-coordinate of the current stroke data */
            TransformedPoints[i + 1].x = BoundedOriginX + ScaleFactor*(shape->points[i].x - Xmin);          // i+1 as we now have an extra coordinate at the start

            /* Transform the y-coordinate of the current stroke data */
            TransformedPoints[i + 1].y = BoundedOriginY + ScaleFactor*(shape->points[i].y - Ymax);

            /* Retain the original PenState as this does not change */
            TransformedPoints[i + 1].penState = shape->points[i].penState;
        }
}

int CheckForWinner(const int Board [3][3], int CurrentPlayer, int *StartRow, int *StartColumn, int *EndRow, int *EndColumn)
{
    int i;

    /* Small animation for user engagement */
    printf("Checking for a winner");
    for (i =0; i < 3; i++)
        {
            Sleep(100);
            printf(".");
        }
    Sleep(100);
    printf("\n\n");
    for (i = 0; i <=2; i++)
        {
        /* Check rows for a winner */
            if (Board[i][0] == CurrentPlayer && Board[i][1] == CurrentPlayer && Board[i][2] == CurrentPlayer)
                {
                    /* Store winning coordinates */
                    *StartRow = i, *EndRow = i, *StartColumn = 0, *EndColumn = 2;
                    printf("[SUCCESS]: Player %d has completed 3 in a row on row %d and is the winner!!\n\n", CurrentPlayer, 3 - i);
                    return 1;
                }
            
        /* Check columns for a winner */
             else if (Board[0][i] == CurrentPlayer && Board[1][i] == CurrentPlayer && Board[2][i] == CurrentPlayer)
                {
                    /* Store winning coordinates */
                    *StartRow = 0, *EndRow = 2, *StartColumn = i, *EndColumn = i;
                    printf("[SUCCESS]: Player %d has completed 3 in a row down column %d and is the winner!!\n\n", CurrentPlayer, i + 1);
                    return 1;
                }
        }
    
    /* Check leading diagonal for a winner outside of for loop as the diagonals are fixed combinations */
    if (Board[0][0] == CurrentPlayer && Board[1][1] == CurrentPlayer && Board[2][2] == CurrentPlayer)
        {
            /* Store winning coordinates */
            *StartRow = 0, *EndRow = 2, *StartColumn = 0, *EndColumn = 2;
            printf("[SUCCESS]: Player %d has completed 3 in a row on the leading diagonal and is the winner!!\n\n", CurrentPlayer);
            return 1;
        }
    
    /* Check alternate diagonal for a winner */
    if (Board[0][2] == CurrentPlayer && Board[1][1] == CurrentPlayer && Board[2][0] == CurrentPlayer)
        {
            /* Store winning coordinates */
            *StartRow = 0, *EndRow = 2, *StartColumn = 2, *EndColumn = 0;
            printf("[SUCCESS]: Player %d has completed 3 in a row on the alternate diagonal and is the winner!!\n\n", CurrentPlayer);
            return 1;
        }
    Sleep(1000);
    return 0;               // 0 means no winner, a draw will now be detected outside of check for winner after all 9 turns have happened
}