#include <stdio.h>
#include <math.h>
#include "GameSetup.h"

int ShapeSelection(Shape *shapes, int numShapes, int *player1Shape, int *player2Shape)
{
    int i, j;
    int selection, attempts = 0, InvalidInput, Result, character;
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
            while (1)
                {
                InvalidInput = 0;
                printf("Selection: \n");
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
                        printf("Error: You have made too many attempts to select a valid shape\n");
                        return 1;
                    }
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

int GridSizeSelection(float *GridSize)
{
    float InputSize;                    // Temp variable to validate the users input, stops the GridSzie being changed
    int InvalidInput, Result, character, attempts = 0;

/* Setting out the GridSizeSelection rules */
    printf("The grid you will be playing on is square in dimensions.\n");
    printf("The allowable range of sizes is 30 to 100 [mm] inclusive.\n");
    printf("Please input your grid size in [mm] and within the allowable range.\n");
    printf("You will be given 3 attempts to correctly input the grid size before the game ends.\n");

/* Validating user input */
    while(1)                            // Using same validation method as ShapeSelection()
        {
            printf("Please enter a valid grid size in [mm]:\n");
            InvalidInput = 0;
            Result = scanf("%f", &InputSize);

            if (Result == EOF)
                {
                    printf("Error: Unable to read grid size\n");
                    return 1;
                }
            
            while((character = getchar()) != '\n' && character != EOF)  // Checking remaining characters in the input as long as it is not a space and the end of the input
                {
                    if(character != ' ' && character != '\t')           // If the remaining characters are not spaces or tabs then it is an invalid input
                        {
                            InvalidInput++;
                        }
                }
            
            if (Result == 1 && InvalidInput == 0 && InputSize >= 30.0 && InputSize <= 100.0)  // Selection is in valid range available and no input erros
                {
                    break;
                }

            printf("This is an invalid input!\n");
            attempts++;
            if (attempts >= 3)
                {
                    printf("Error: You have made too many attempts to select a valid grid size\n");
                    return 1;
                }
        }

/* All checks successfully completed */
    printf("Success: Grid size was selected successfully\n");
    *GridSize = InputSize;
    return 0;
}

int ShapeScale(float BoxSize, const Shape *shape, float *ScaleFactor, float *offsetX, float *offsetY, float *Xmin, float *Ymax)
{
    float BoxSizeAvailable = BoxSize - 4.0f, maxY, maxX, minY, minX, Width, Height;
    int i;

/* Set first stroke data to min and max co-ordinates simultaneously */
    maxX = shape->points[0].x;
    maxY = shape->points[0].y;
    minX = shape->points[0].x;
    minY = shape->points[0].y;

/* Start looping through coordinates to find max and min values */
    for (i = 1; i < shape->numPoints; i++)
        {
            if (shape->points[i].x > maxX)
                {
                    maxX = shape->points[i].x;
                }
            if (shape->points[i].x < minX)
                {
                    minX = shape->points[i].x;
                }
            if (shape->points[i].y > maxY)
                {
                    maxY = shape->points[i].y;
                }
            if (shape->points[i].y < minY)
                {
                    minY = shape->points[i].y;
                }
        }

/* Calculate dimensions of bounding box */
    Width = maxX - minX;
    Height = maxY - minY;

/* Check that bounding dimensions are non-0*/
    if (Width <=0 || Height <= 0)
        {
            printf("Error: The bounding dimensions of the shape are invalid\n");
            return 1;
        }

/* Determine the scale factor */
    *ScaleFactor = BoxSizeAvailable / fmaxf(Width, Height);

/* Determine padding offsets */
    *offsetX = (BoxSize - (Width * *ScaleFactor)) / 2;
    *offsetY = (BoxSize - (Height * *ScaleFactor)) / 2;

/* Return bounding dimensions for shape transformation later */
    *Xmin = minX;                                               
    *Ymax = maxY;
    return 0;
}