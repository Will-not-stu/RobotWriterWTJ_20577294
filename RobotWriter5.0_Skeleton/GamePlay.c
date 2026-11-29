#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GamePlay.h"

int PlayGame(const Shape *shapes, const int PlayerShapes, float BoxSize, const float ScaleFactor, const float offsetX, const float offsetY, const float Xmin, const float Ymax)
{
    int Board [3][3] = {0}, numTurns = 0, x, y; // x, y stores grid coordinates of the box selected by the current player
    int InvalidInput, Result, attempts, character;                  // User input validation variables used in previous functions
    srand(time(NULL));                                              // Initialises the rand function with a seed, the seed time(NULL) means the same sequence of random numbers generated is not the same every time

/* Establish which player goes first using a random number generator to avoid more user input validation */
    int CurrentPlayer = (rand() %2) + 1;                             // Randomly generates either 0 or 1 then adds 1 to make sure it is either player 1 or player 2

/* Display grid coordinate system */
    printf("The grid coordinate system is shown below:\n\n");
    for (y = -1; y >= -3; y--)
        {
            for (x = 1; x <= 3; x++)
                {
                    printf(" (%d,%d) ", x, y);
                    if (x < 3)
                        {
                            printf("|");
                        }
                }
            printf("\n");
            if (y > -3)
                {
                    printf("-------+-------+-------\n");
                }
        }
    printf("Please enter your coordinates in the format: x y\n");
    printf("It is inportant to note that the y-coordinate is negative, please include the negative!\n");
    printf("You will be given 3 attempts to select a valid box\n");

/* Game loop setup 9 turns for a full game and 5 turns minimum until a winner can be checked for */
    while(numTurns < 9)
        {
            /* Obtain and validate the current players coordinate selection */

            /* Transform coordinates of the current players shape, according to their selected coordinates */

            /* Draw the shape */

            /* Update the board and array and increment numTurns */

            /* If numTurns >=5 then check for winner begins */

            /* If a winner is returned draw the winning line */

            /* Switch player */
        }
    return 0;
}