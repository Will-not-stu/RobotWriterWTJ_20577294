/*File: ShapeData.c
* Author: William Jenner
* 
* Source file description:
*   Handles the extracting, validationa and the dynamic storage of the shape
*   stroke data from a specified text file. The file manages the memory allocation 
*   and deallocation for all data structures.   
*/


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>             // For string manipulation functions
#include <windows.h>

#include "ShapeData.h"     // Might want to include stdint.h

int ReadShapesFile(const char *FileName, Shape **shapes, int *numShapes) // The double pointer allows the main() shape pointer to be updated
{                                                                           
    FILE *file = NULL;                                                          // Initialize file pointer to NULL
    char Header [50], ExtraData;                                                // Buffer to hold the header line
    int i, j;      
/* Declare that the file is opening */
    printf("The shapes file is being opened and the data is being extracted\n\n");
    Sleep(500);

/* Opening of the file */   
    file = fopen(FileName, "r");

/* Check that the file opens correctly */
    if (file == NULL)
    {
        printf("\n\n[ERROR]: Unable to open '%s'\n", FileName);
        printf("Please make sure the filename is correct and try again!\n");
        return 1;
    }

/* Checking header of text file */
    int HeaderResult = fscanf(file, "%49s %d", Header, numShapes);      // %49s limits the header input to 49 characters
                                                                        
    switch(HeaderResult)
        {
            case EOF:                                                   
                printf("\n\n[ERROR]: Empty file or file reading failure\n");
                fclose(file);
                return 1;
            case 0:
                printf("\n\n[ERROR]: Unable to read file header\n");
                fclose(file);
                return 1;
            case 1:
                printf("\n\n[ERROR]: Missing header or invalid number of shapes in header\n");
                fclose(file);
                return 1;
            case 2:
                break;
            default:
                printf("\n\n[ERROR]: An unexpected error has occurred while reading the file\n");
                fclose(file);
                return 1;
        }

/* Check that the file header is as expected and that it says there is shapes in the file */    
    if (strcmp(Header, "NumShapes") != 0)
        {
            printf("\n\n[ERROR]: The expected header is 'NumShapes', the header in the file is '%s'\n", Header);
            fclose(file);
            return 1;
        }
    if (*numShapes < 2)                                                 // 2 shapes are required to play tic tac toe
        {
            printf("\n\n[ERROR]: There is an invalid number of shapes in this file, shapes found = '%d'\n", *numShapes);
            fclose(file);
            return 1;
        }  

    printf("[SUCCESS]: File header read correctly\n");
    Sleep(500);

/* Allocate memory for the amount of shapes with the size in bytes of their Shape structure */
    *shapes = calloc(*numShapes, sizeof(Shape));                         
                                                                        // Memory has been made for the shapes but not the stroke data
    if (*shapes == NULL)
        {
            printf("\n\n[ERROR]: Shape memory allocation failed\n");
            FreeShapeData(shapes, numShapes);
            fclose(file);
            return 1;
        }

/* Setting up a loop to extract all the shape names and the number of strokes each shape has */
    for (i = 0; i < *numShapes; i++)
        {
            HeaderResult = fscanf(file, "%46s %d", (*shapes)[i].shapeName, &(*shapes)[i].numPoints); // First one accesses current shape name in the allocated array and the second one accesses the ADDRESS of the number of points for that shape
            switch(HeaderResult)
                {
                    case EOF:                                                   
                        printf("\n\n[ERROR]: No shape data or file reading failure\n");
                        FreeShapeData(shapes, numShapes);
                        fclose(file);
                        return 1;
                    case 0:
                        printf("\n\n[ERROR]: Unable to read shape name\n");
                        FreeShapeData(shapes, numShapes);
                        fclose(file);
                        return 1;
                    case 1:
                        printf("\n\n[ERROR]: Missing or invalid number of points in shape data\n");
                        FreeShapeData(shapes, numShapes);
                        fclose(file);
                        return 1;
                    case 2:
                        break;
                    default:
                        printf("\n\n[ERROR]: An unexpected error has occurred while reading the shape data\n");
                        FreeShapeData(shapes, numShapes);
                        fclose(file);
                        return 1;
                }

/* Check that there is enough points to draw a shape not a line */
            if ((*shapes)[i].numPoints < 3)                                                         // Invalid stroke data will get caught later on by ShapeScale and TransformCoord
                {
                    printf("\n\n[ERROR]: There is not a sufficient amount of points to draw a 2D shape, points found = '%d' for the '%s'\n", (*shapes)[i].numPoints, (*shapes)[i].shapeName);
                    FreeShapeData(shapes, numShapes);
                    fclose(file);
                    return 1;
                }

 /* Allocating an array for the stroke data with numPoint indexes the size of the Point structure */           
            (*shapes)[i].points = calloc((*shapes)[i].numPoints, sizeof(Point));     
            if((*shapes)[i].points == NULL)
                { 
                    printf("\n\n[ERROR]: Stroke data memory allocation failed for the %s\n", (*shapes)[i].shapeName);
                    FreeShapeData(shapes, numShapes);
                    fclose(file);
                    return 1;
                }

/* Setting up a loop to extract the stroke data */
            for (j = 0; j < (*shapes)[i].numPoints; j++)
                {
                    int PointData = fscanf(file, "%f %f %d", &(*shapes)[i].points[j].x, &(*shapes)[i].points[j].y, &(*shapes)[i].points[j].penState);

/* Check that the data exists and is of the correct data type */
                    switch(PointData)
                        {
                            case EOF:
                                printf("\n\n[ERROR]: No stroke data or file reading failure\n");                                              // Unexpected EOF detetcted
                                FreeShapeData(shapes, numShapes);
                                fclose(file);
                                return 1;
                            case 0:
                                printf("\n\n[ERROR]: Invalid x co-ordinate in shape %s, point %d\n", (*shapes)[i].shapeName, j + 1);          // Checking for correct data type and that data is there as expected
                                printf("Please make sure the x-coordinate is a floating point\n");
                                FreeShapeData(shapes, numShapes);
                                fclose(file);
                                return 1;
                            case 1:
                                printf("\n\n[ERROR]: Invalid y co-ordinate in shape %s, point %d\n", (*shapes)[i].shapeName, j + 1);          // Checking for correct data type and that data is there as expected
                                printf("Please make sure the y-coordinate is a floating point\n");
                                FreeShapeData(shapes, numShapes);
                                fclose(file);
                                return 1;
                            case 2:
                                printf("\n\n[ERROR]: Invalid penState in shape %s, point %d\n", (*shapes)[i].shapeName, j + 1);              // Checking for correct data type and that data is there as expected
                                printf("Please make sure the pen state is an integer\n");
                                FreeShapeData(shapes, numShapes);
                                fclose(file);
                                return 1;
                            case 3:                                                                                                     // All data read successfully as expected
                                break;
                            default:
                                printf("\n\n[ERROR]: An unexpected error has occurred while reading the stroke data\n");
                                FreeShapeData(shapes, numShapes);
                                fclose(file);
                                return 1;
                        }

/* Now checking that the data read is within the correct ranges */
                    if ((*shapes)[i].points[j].penState != 0 && (*shapes)[i].points[j].penState != 1)                         // Checking for valid pen state "0" or "1"
                        {
                            printf("\n\n[ERROR]: Invalid pen state (%d) in shape %s, point %d.\n", (*shapes)[i].points[j].penState, (*shapes)[i].shapeName, j + 1);
                            printf("Please make sure the pen state is either 1 or 0\n");
                            FreeShapeData(shapes, numShapes);
                            fclose(file);
                            return 1;
                        }
                    if ((*shapes)[i].points[j].x < 0 || !isfinite((*shapes)[i].points[j].x))                                         // Checking for valid coordinates >= 0 and not infinite
                        {
                            printf("\n\n[ERROR]: Invalid x co-ordinate (%f) in shape %s, point %d\n", (*shapes)[i].points[j].x, (*shapes)[i].shapeName, j + 1);
                            printf("Please make sure the x co-ordinate is > 0 and not infinite\n");
                            FreeShapeData(shapes, numShapes);
                            fclose(file);
                            return 1;
                        }
                    if ((*shapes)[i].points[j].y < 0 || !isfinite((*shapes)[i].points[j].y))                                         // Checking for valid coordinates >= 0 and not infinite
                        {
                            printf("\n\n[ERROR]: Invalid y co-ordinate(%f) in shape %s, point %d\n", (*shapes)[i].points[j].y, (*shapes)[i].shapeName, j + 1);
                            printf("Please make sure your y co-ordinate is > 0 and not infinite\n");
                            FreeShapeData(shapes, numShapes);
                            fclose(file);
                            return 1;
                        }
                }

            printf("[SUCCESS]: Stroke data for %s read successfully!\n", (*shapes)[i].shapeName);
            Sleep(500);
        }

/* Check for any extra data excluding blank lines or file reading errors */
        if (fscanf(file, " %c", &ExtraData) != EOF)             // SPACE %c does not cause an error to be triggered for spaces, white lines or tabs
        {
            printf("\n\n[ERROR]: Unexpected extra data has been detected in the file!\n");
            FreeShapeData(shapes, numShapes);
            fclose(file);
            return 1;
        }

        if (ferror(file))                                       
        {
            printf("\n\n[ERROR]: File reading error has occurred!\n");
            FreeShapeData(shapes, numShapes);                                      
            fclose(file);
            return 1;
        }

    fclose(file);
    printf("[SUCCESS]: File was opened, data was read and data was stored all successfully\n");
    Sleep(500);
    return 0; // Return 0 to indicate success
}



/* Release each stroke array before then releasing the parent shape array, calloc() sets unallocated stroke pointers to NULL which is particularly useful if the array was partially loaded */
void FreeShapeData(Shape **shapes, int *numShapes)
{
    int i;

    /* Check if there is memory to release */
    if (*shapes != NULL)
        {
            for (i = 0; i < *numShapes; i++)
                {
                    free((*shapes)[i].points);              // free the stroke data for each shape
                    (*shapes)[i].points = NULL;             // Make sure pointer is not dangling and points to NULL
                }
            free(*shapes);                                  // free the shapes
        }
    *shapes = NULL;                                 // Set all data to NULL to start again fresh
    *numShapes = 0;                              // numShapes could have a value without *shapes having anything in  
}