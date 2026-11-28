#include <stdio.h>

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