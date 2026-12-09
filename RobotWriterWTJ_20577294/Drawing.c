/* File: Drawing.c
* Author: William Jenner
* 
* Source file description:
*   Generates and outputs g code instructions for drawing the playing grid,
*   each players transformed shape and the final winning line, should a  
*   winner be detected. The pen positioning and pen state changes are    
*   handled within loops to ensure intended geometry is drawn.
*/


#include <stdio.h>
#include <math.h>

#include "Drawing.h"
#include "serial.h"                                     // Allows for SendCommands ot be accessed

void GridDrawing(float GridSize, float BoxSize)
{
    char buffer [100];                                  // Temporary storage of G-code instructions
    int i;
    float Y, X;
    
/* Draw horizontal grid lines */
    for (i = 1; i <= 2; i++)
        {
            Y = -i * BoxSize;                     // Robot has inverted y coordinates

            /* Start of line */
            sprintf(buffer, "G0 X0 Y%.3f\n", Y);
            SendCommands(buffer);

            /* Lower the pen */
            sprintf(buffer, "S1000\n");
            SendCommands(buffer);

            /* End of Line */
            sprintf(buffer, "G1 X%.3f Y%.3f\n", GridSize, Y);
            SendCommands(buffer);

            /* Raise the pen */
            sprintf(buffer, "S0\n");
            SendCommands(buffer);
        }

/* Draw vertical grid lines */
    for (i = 1; i <= 2; i++)
        {
            X = i * BoxSize;                     

            /* Start of line */
            sprintf(buffer, "G0 X%.3f Y0\n", X);
            SendCommands(buffer);

            /* Lower the pen */
            sprintf(buffer, "S1000\n");
            SendCommands(buffer);

            /* End of Line */
            sprintf(buffer, "G1 X%.3f Y%.3f\n", X, -GridSize);             // Robots co-ordinates are negative in the Y
            SendCommands(buffer);

            /* Raise the pen */
            sprintf(buffer, "S0\n");
            SendCommands(buffer);
        }

}

void DrawShape(const Point *TransformedPoints, int NumPoints)
{
    int i, PreviousPenState = 0;            // By denoting the previous penstate you are able to send the pen up or down commands accordingly
    char buffer [100];

/* Loop through each transformed stroke to send it the robot */
    for (i = 0; i < NumPoints; i++)
        {
        /* Determine whether or not to send a comman to change the pen state */
            if (TransformedPoints[i].penState != PreviousPenState)
                {
                    if (TransformedPoints[i].penState == 1)
                        {
                            sprintf(buffer, "S1000\n");
                        }
                    else
                        {
                            sprintf(buffer, "S0\n");
                        }
                    SendCommands(buffer);
                    PreviousPenState = TransformedPoints[i].penState;       // Now that penstate has been used it can be set to the previous state for the next loop
                }
        /* Send over current penstate and stroke data [i] to the robot */
            if (TransformedPoints[i].penState == 0)
                {
                    sprintf(buffer, "G0 X%.3f Y%.3f\n", TransformedPoints[i].x, TransformedPoints[i].y);
                }
            else
                {
                    sprintf(buffer, "G1 X%.3f Y%.3f\n", TransformedPoints[i].x, TransformedPoints[i].y);
                }
            SendCommands(buffer);
        }

/* Return the pen to the raised state, no real need to return to the origin after every shape only at the end of the program */
    if (PreviousPenState == 1)
        {
            sprintf(buffer, "S0\n");
            SendCommands(buffer);
        }             

}

void DrawWinningLine(float BoxSize, int StartRow, int StartColumn, int EndRow, int EndColumn, float offsetX, float offsetY)
{
    float StartX, StartY, EndX, EndY, GridSize = 3.0f * BoxSize;        // Re-calculate GridSize
    char buffer [100];
    float DiagOffset = fmaxf(offsetX, offsetY);                         // Allows for diagonal winning line to pass through centres of bounding dimensions

/* Identify start and end coordinates of winning line, this assumes the winning line starts and ends at the extremities of the padded boxes, and the default is a leading diagonal win */
    StartX = DiagOffset;
    StartY = -DiagOffset;
    EndX = GridSize - DiagOffset;
    EndY = -GridSize + DiagOffset;

/* Horizontal win */
    if (StartRow == EndRow)
        {
            StartX = offsetX;
            EndX = GridSize - offsetX;
            StartY = EndY = -(StartRow + 0.5f) * BoxSize;
        }

/* Vertical win */
    else if (StartColumn == EndColumn)
        {
            StartY = -offsetY;
            EndY = -GridSize + offsetY;
            StartX = EndX = (StartColumn + 0.5f) * BoxSize;
        }

/* Alternate diagonal win */
    else if (StartColumn > EndColumn)
        {
            StartX = GridSize - DiagOffset;
            EndX = DiagOffset;
        }

/* Send the Gcode instructions, no loop required as one singular line */
    /* Ensure pen is raised */
    sprintf(buffer, "S0\n");
    SendCommands(buffer);

    /* Move to the starting coordinates of the winning line */
    sprintf(buffer, "G0 X%.3f Y%.3f\n", StartX, StartY);
    SendCommands(buffer);

    /* Lower the pen */
    sprintf(buffer, "S1000\n");
    SendCommands(buffer);

    /* Move to the end of the winning line */
    sprintf(buffer, "G1 X%.3f Y%.3f\n", EndX, EndY);
    SendCommands(buffer);

    /* Raise the pen just to make sure when returning to the origin it doesn't draw a line */
    sprintf(buffer, "S0\n");
    SendCommands(buffer);
    
}