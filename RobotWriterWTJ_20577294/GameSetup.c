/* File: GameSetup.c
* Author: William Jenner
* 
* Source file description:
*   Manages the game configuration, which includes player shape selection and grid
*   size selection. The scaling factors and centering offsets are calculated in order 
*   to position each shape with 2[mm] within a selected box.
*/




#include <stdio.h>
#include <math.h>
#include <windows.h>

#include "GameSetup.h"

int ShapeSelection(Shape *shapes, int numShapes, int *player1Shape, int *player2Shape)
{
    int i, j;
    int selection, attempts = 0, Result;
    char Input[100], ExtraData;

/* Display list of shapes */
    printf("A list of shapes will be presented to each player.\n");
    Sleep(500);
    printf("Please select the corresponding number of the shape you would like to select.\n");
    Sleep(500);
    printf("You will each get 3 turns at selecting a valid shape.\n\n");
    Sleep(500);

    for (i = 1; i <= 2; i++)
        {
            printf("Player %d, please select your shape:\n", i);
            for(j = 0; j < numShapes; j++)
                {
                    if (j != *player1Shape)                                     // Allows for previously selected shapes to be removed
                        {
                            Sleep(500);
                            printf("[%d] %s\n", j + 1, shapes[j].shapeName);
                        }
                }

/* Validate player selection */
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));            // Function from the windows.h library discards pending input before requesting a selection, COMMENT OUT IF USING A MAC
            while(1)
                {
                printf("\nSelection:");
                fflush(stdout);                                                 // The previous printf statement must be displayed before the program looks for input

                if(fgets(Input, sizeof(Input), stdin) == NULL)                  // Read one input line so empty or incomplete entries can be rejected
                    {
                        printf("\n\n[ERROR]: Unable to read shape selection\n");
                        return 1;
                    }

                Result = sscanf(Input, "%d %c", &selection, &ExtraData);        // Extracts required data and then checks for any trailing characters, an advantage over scanf
                printf("\n");

                /* Specific error checking of user input*/
                if (Result == EOF)                                             
                    {
                        printf("\n\n[ERROR]: No selection entered\n");
                    }
                else if (Result == 0)
                    {
                        printf("\n\n[ERROR]: Enter a whole number\n");
                    }
                else if (Result > 1)
                    {
                        printf("\n\n[ERROR]: Enter only 1 whole number\n");
                    }
                else if (selection < 1 || selection > numShapes)
                    {
                        printf("\n\n[ERROR]: Enter a valid selection between 1 and %d\n", numShapes);
                    }
                else if (selection - 1 == *player1Shape)
                    {
                        printf("\n\n[ERROR]: This shape was already selected by player 1\n");
                    }
                else
                    {
                        break;                                  // Valid shape selection
                    }

                attempts++;

                if (attempts >= 3)
                    {
                        printf("\n\n[ERROR]: You have made too many attempts to select a valid shape\n");
                        return 1;
                    }
                
                printf("Attempts remaining: %d\n", 3 - attempts);
                }
            attempts = 0;  // Reset attempts to 0 before next player selects their shape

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
    float InputSize;                    // Temp variable to validate the users input, stops the GridSzie being changed accidentally
    int Result, attempts = 0;
    char Input[100], ExtraData;

/* Setting out the GridSizeSelection rules */
    printf("The grid you will be playing on is square in dimensions.\n");
    Sleep(1000);
    printf("The allowable range of sizes is 30 to 100 [mm] inclusive.\n");
    Sleep(1000);
    printf("Please input your grid size in [mm] and within the allowable range.\n");
    Sleep(1000);
    printf("You will be given 3 attempts to correctly input the grid size before the game ends.\n\n");
    Sleep(500);

/* Validating user input */
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));                                // Windows function, COMMENT OUT IF USING A MAC
    while(1)                            // Using same validation method as ShapeSelection()
        {
            printf("Please enter a valid grid size in [mm]:");
            fflush(stdout);                                                                 
            
            if(fgets(Input, sizeof(Input), stdin) == NULL)
                {
                    printf("\n\n[ERROR]: Unable to read grid size selection\n");
                    return 1;
                }

            Result = sscanf(Input, "%f %c", &InputSize, &ExtraData);
            printf("\n");
                
            /* Specific error checking of user input*/
            if (Result == EOF)                                              
                {
                    printf("\n\n[ERROR]: No grid size entered\n");
                }
            else if (Result == 0)
                {
                    printf("\n\n[ERROR]: Enter a numerical grid size\n");
                }
            else if (Result > 1)
                {
                    printf("\n\n[ERROR]: Enter only 1 numerical value\n");
                }
            else if (!isfinite(InputSize))
                {
                    printf("\n\n[ERROR]: Grid size must have a finite value\n");
                }
            else if (InputSize < 30.0f || InputSize > 100.0f)
                {
                    printf("\n\n[ERROR]: Grid size must be between 30 and 100 [mm]\n");
                }
            else
                {
                    break;
                }
            
            attempts++;

            if (attempts >= 3)
                {
                    printf("\n\n[ERROR]: You have made too many attempts to select a valid grid size\n");
                    return 1;
                }

            printf("Attempts remaining: %d\n", 3 - attempts);
        }

/* All checks successfully completed */
    printf("[SUCCESS]: Grid size was selected successfully\n");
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

/* Start looping to determine the minimum and maximum stroke co-ordinates */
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

/* Check that bounding dimensions are non-0 and not infinite*/
    if (Width <=0 || Height <= 0)
        {
            printf("\n\n[ERROR]: The bounding dimensions of '%s' are 0\n", shape->shapeName);
            printf("Width: %.3f and Height: %.3f\n", Width, Height);
            return 1;
        }

/* Determine the scale factor */
    *ScaleFactor = BoxSizeAvailable / fmaxf(Width, Height);

/* Check that the scale factor is not infinite */
    if (!isfinite(*ScaleFactor))
        {
            printf("\n\n[ERROR]: Scale factor for '%s' is infinite\n", shape->shapeName);
            return 1;
        }
/* Determine padding offsets to centre the scaled shape within the selected box */
    *offsetX = (BoxSize - (Width * *ScaleFactor)) / 2;
    *offsetY = (BoxSize - (Height * *ScaleFactor)) / 2;

/* Return bounding dimensions for shape transformation later */
    *Xmin = minX;                                               
    *Ymax = maxY;
    return 0;
}