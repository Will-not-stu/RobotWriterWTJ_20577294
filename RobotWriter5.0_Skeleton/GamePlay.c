#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GamePlay.h"
#include "Drawing.h"

int PlayGame(const Shape *shapes, const int PlayerShapes [2], float BoxSize, const float ScaleFactor [2], const float offsetX [2], const float offsetY [2], const float Xmin [2], const float Ymax [2])
{
    int Board [3][3] = {0}, numTurns = 0, x, y; // x, y stores grid coordinates of the box selected by the current player
    int StartRow, EndRow, StartColumn, EndColumn, i, j;
    srand(time(NULL));                                              // Initialises the rand function with a seed, the seed time(NULL) means the same sequence of random numbers generated is not the same every time

/* Establish which player goes first using a random number generator to avoid more user input validation */
    int CurrentPlayer = (rand() %2) + 1;                             // Randomly generates either 0 or 1 then adds 1 to make sure it is either player 1 or player 2
    printf("Player %d will go first\n", CurrentPlayer);

/* Display grid coordinate system */
    printf("The grid coordinates are set out as (x, y)/n");
    printf("The grid coordinate system is shown below:\n\n");
    for (y = 3; y >= 1; y--)                                  // According to the brief, bottom left of the grid = 1,1 and top right = 3,3
        {
            for (x = 1; x <= 3; x++)
                {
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
    printf("Please enter your co-ordinates in the format: x y\n");
    printf("You will be given 3 attempts to select a valid box\n");

/* Game loop setup 9 turns for a full game and 5 turns minimum until a winner can be checked for */
    while(numTurns < 9)
        {
            /* Obtain and validate the current players coordinate selection */
            if (ValidateMove(Board, CurrentPlayer, &x, &y) != 0)
                {
                    printf("Error: There was an issue when validating player %d box selection\n", CurrentPlayer);
                    return 1;
                }
            
            /* Transform coordinates of the current players shape, according to their selected coordinates */
            Point *TransformedPoints = NULL;
            int NumPoints = shapes[PlayerShapes[CurrentPlayer - 1]].numPoints + 1;    // NumPoints is number of points of TRANSFORMED shape to distinguish from numPoints
            TransformedPoints = calloc(NumPoints, sizeof(Point));                         
                                                                        
            if (TransformedPoints == NULL)
                {
                    printf("Error: Transformed shape memory allocation failed\n");
                    return 1;
                }

            TransformCoord(&shapes[PlayerShapes[CurrentPlayer - 1]], TransformedPoints, BoxSize, ScaleFactor[CurrentPlayer - 1], offsetX[CurrentPlayer - 1], offsetY[CurrentPlayer - 1], Xmin[CurrentPlayer - 1], Ymax[CurrentPlayer - 1], x, y);

            /* Draw the shape */
            DrawShape(TransformedPoints, NumPoints);
            free(TransformedPoints);                        // Free the memory allocated for transformed points so that it can be reallocated for the 
            TransformedPoints = NULL;                       // Reset pointer back to pointing at nothing

            /* Update the board array and increment numTurns then display the current board */
            Board[3 - y][x - 1] = CurrentPlayer;
            numTurns++;

            printf("After %d turns the board currently looks like this:\n", numTurns);
            for (i = 0; i < 3; i++)
                {
                    for (j = 0; j < 3; j++)
                        {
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
                            printf("---+---+---\n");                      // Horizontal grid lines
                        }
                }

            /* If numTurns >=5 then check for winner begins */
            if (numTurns >= 5)
                {
                    if(CheckForWinner(Board, CurrentPlayer, &StartRow, &StartColumn, &EndRow, &EndColumn) == 1)        // i.e. a winner is found
                        {
                            /* Implement Draw winning line */
                            DrawWinningLine(BoxSize, StartRow, StartColumn, EndRow, EndColumn);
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
            printf("Player %d's turn over, switching to Player %d's turn\n", CurrentPlayer, 3 - CurrentPlayer);
            CurrentPlayer = 3 - CurrentPlayer;                                           // 3-2 = 1 and 3-1 = 2 so will always switch to the next player
        }
    return 0;
}

int ValidateMove(const int Board[3][3], int CurrentPlayer, int *x, int *y)
{
    int InvalidInput, Result, character;                  // User input validation variables used in previous functions
    int attempts = 0;

/* User input validation loop */
    while(1)
        {
            InvalidInput = 0;
            printf("Player %d please enter your selected box co-ordinates 'x y': ", CurrentPlayer);
            Result = scanf("%d %d", x, y);

            if (Result == EOF)                                          // No more input available not a user input error, tends to keep returning EOF, look at manpage for more info on why we complete this check
                {
                    return 1;
                }
                    
            while((character = getchar()) != '\n' && character != EOF)  // Checking remaining characters in the input as long as it is not a space and the end of the input
                {
                    if(character != ' ' && character != '\t')           // If the remaining characters are not spaces or tabs then it is an invalid input
                        {
                            InvalidInput++;
                        }
                }
                    
            if (Result == 2 && InvalidInput == 0 && *x >=1 && *x <= 3 && *y <= 3 && *y >= 1 && Board[3 - *y][*x - 1] == 0) // x, y in valid range and box in board array is empty
                {
                    return 0;
                }

            printf("This is an invalid input!\n");
            attempts++;
            if (attempts >= 3)
                {
                    printf("Error: You have made too many attempts to select a valid box\n");
                    return 1;
                }
        }


}

void TransformCoord(const Shape *shape, Point *TransformedPoints, float BoxSize, const float ScaleFactor, const float offsetX, const float offsetY, const float Xmin, const float Ymax, int x, int y)
{
    int Column = x - 1, Row = 3 - y, i;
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

    for (i = 0; i <=2; i++)
        {
        /* Check rows for a winner */
            if (Board[i][0] == CurrentPlayer && Board[i][1] == CurrentPlayer && Board[i][2] == CurrentPlayer)
                {
                    /* Store winning coordinates */
                    *StartRow = i, *EndRow = i, *StartColumn = 0, *EndColumn = 2;
                    printf("Success: Player %d has completed 3 in a row on row %d and is the winner!!\n", CurrentPlayer, 3 - i);
                    return 1;
                }
            
        /* Check columns for a winner */
             else if (Board[0][i] == CurrentPlayer && Board[1][i] == CurrentPlayer && Board[2][i] == CurrentPlayer)
                {
                    /* Store winning coordinates */
                    *StartRow = 0, *EndRow = 2, *StartColumn = i, *EndColumn = i;
                    printf("Success: Player %d has completed 3 in a row down column %d and is the winner!!\n", CurrentPlayer, i + 1);
                    return 1;
                }
        }
    
    /* Check leading diagonal for a winner outside of for loop as the diagonals are fixed combinations */
    if (Board[0][0] == CurrentPlayer && Board[1][1] == CurrentPlayer && Board[2][2] == CurrentPlayer)
        {
            /* Store winning coordinates */
            *StartRow = 0, *EndRow = 2, *StartColumn = 0, *EndColumn = 2;
            printf("Success: Player %d has completed 3 in a row on the leading diagonal and is the winner!!\n", CurrentPlayer);
            return 1;
        }
    
    /* Check alternate diagonal for a winner */
    if (Board[0][2] == CurrentPlayer && Board[1][1] == CurrentPlayer && Board[2][0] == CurrentPlayer)
        {
            /* Store winning coordinates */
            *StartRow = 0, *EndRow = 2, *StartColumn = 2, *EndColumn = 0;
            printf("Success: Player %d has completed 3 in a row on the alternate diagonal and is the winner!!\n", CurrentPlayer);
            return 1;
        }
    
    return 0;               // 0 means no winner, a draw will now be detected outside of check for winner after all 9 turns have happened
}