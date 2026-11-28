#include <stdio.h>
#include "GameSetup.h"

int ShapeSelection(Shape *shapes, int numShapes, int *player1Shape, int *player2Shape)
{
    int i, j;
    int selection, attempts, InvalidInput, Result, character;
/* Display list of shapes */
    printf("A list of shapes will be presented to each player.\n Please select the corresponding number of the shape you would like to select.\nYou will each get 3 turns at selecting a valid shape.\n");
    for (i = 1; i <= 2; i++)
        {
            printf("Player %d, please select your shape:\n", i);
            for(j = 0; j < numShapes; j++)
                {
                    if (j != *player1Shape)                                     // Allows for previously selected shapes to be removed
                        {
                            printf("%d. %s\n", j + 1, shapes[j].shapeName);
                        }
                }

/* Validate player selection */
            printf("Selection: ");
            while (1)
                {
                InvalidInput = 0;
                Result = scanf("%d", &selection);

                if (Result == EOF)                      // Input has ended or a reading error has occurred
                    {
                        return 1;                       // Loop starts again
                    }

                while((character = getchar()) != '\n' && character != EOF)  // Checking remaining characters in the input as long as it is not a space and the end of the input
                    {
                        if(character != ' ' && character != '\t')           // If the remaining characters are not spaces or tabs then it is an invalid input
                            {
                                InvalidInput++;
                            }
                    }

                if (Result == 1 && InvalidInput == 0 && selection >= 1 && selection <= numShapes && selection - 1 != *player1Shape)  // Selection is in valid range available and no input erros
                    {
                        break;
                    }

                printf("This is an invalid input!\n");
                attempts++;
                if (attempts >= 3)
                    {
                        printf("Error: You have made too many attempts to select a valid shape");
                        return 1;
                    }
                printf("Selection: ");
                }
            attempts = 0;  // Reset attempts to 0 before next player selects their shape, ask about location of this?

/* Store player selection */
            if (i == 1)
                {
                    *player1Shape = selection - 1;              // Array index is 1 less than numbers displayed
                }
            else
                {
                    *player2Shape = selection - 1;
                }
        }
    return 0;
}