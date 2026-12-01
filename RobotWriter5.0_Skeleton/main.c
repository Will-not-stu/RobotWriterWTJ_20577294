#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "rs232.h"
#include "serial.h"

/* Student written functions*/
#include "ShapeData.h"
#include "GameSetup.h"
#include "Drawing.h"
#include "GamePlay.h"


int main()
{
    const char *FileName = "ShapeStrokeData.txt"; // const char * is a pointer to read-only data, so the string literally cannot be modified
    Shape *shapes = NULL;           // Pointer to an array of Shape structures, no memory allocated yet, so nothing to point to
    int numShapes = 0;              // Number of shapes read from the file

/* Read the shape data file */
    int ReadFile = ReadShapesFile(FileName, &shapes, &numShapes);
        if (ReadFile != 0)
        {
            printf("Error: Unable to load shapes file, error specified above!\n");
            return 1;
        }
    printf("Success: %d shapes loaded from %s\n", numShapes, FileName);

/* Identify players and their shapes */
    int player1Shape = -1, player2Shape = -1;             // -1 shows that players have not selected a shape, 0 is an array index
    if (ShapeSelection(shapes, numShapes, &player1Shape, &player2Shape) != 0)
        {
            printf("Error: There was an issue when the players were selecting their shapes\n");
            FreeShapeData(&shapes, &numShapes);
            return 1;
        }
    int PlayerShapes [2] = {player1Shape, player2Shape};  
    printf("Player 1 has selected: %s\n", shapes[player1Shape].shapeName);
    printf("Player 2 has selected: %s\n", shapes[player2Shape].shapeName);

/* Selection of the size of the playing grid */
    float GridSize;
    if (GridSizeSelection(&GridSize) != 0)
        {
            printf("Error: There was an issue when the grid size was being selected\n");
            FreeShapeData(&shapes, &numShapes);
            return 1;
        }

/* Shapes to be scaled according to the grid size */
    float BoxSize = GridSize/3.0f;          // 3.0f affirms that 3 is a float
    float ScaleFactor [2], offsetX [2], offsetY [2], Xmin [2], Ymax [2]; // array of 2 as each players shape might be of different bounding dimensions
    int i;

    /* Loop for each players shape to be scaled */
    for (i = 0; i < 2; i++)                                             
        {
            if (ShapeScale(BoxSize, &shapes[PlayerShapes[i]], &ScaleFactor[i], &offsetX[i], &offsetY[i], &Xmin[i], &Ymax[i]) != 0)
                {
                    printf("Error: There was an issue with the scaling of player %d's shape\n", i + 1);
                    FreeShapeData(&shapes, &numShapes);
                    return 1;
                }
        }

/* Start up the robot before any drawing occurs */
    char buffer [100];
    // If we cannot open the port then give up immediatly
    if ( CanRS232PortBeOpened() == -1 )
    {
        printf("Error: Unable to open the COM port\n");
        FreeShapeData(&shapes, &numShapes);
        return 1;
    }

    // Time to wake up the robot
    printf ("\nAbout to wake up the robot\n");

    // We do this by sending a new-line
    sprintf (buffer, "\n");
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    Sleep(100);

    // This is a special case - we wait  until we see a dollar ($)
    WaitForDollar();

    printf ("\nThe robot is now ready to draw\n");

    //These commands get the robot into 'ready to draw mode' and need to be sent before any writing commands
    sprintf (buffer, "G1 X0 Y0 F1000\n");
    SendCommands(buffer);
    sprintf (buffer, "M3\n");
    SendCommands(buffer);
    sprintf (buffer, "S0\n");
    SendCommands(buffer);

/* Draw the grid */
    GridDrawing(GridSize, BoxSize);
    sprintf(buffer, "S0\n");
    SendCommands(buffer);
    sprintf(buffer, "G0 X0 Y0\n");                    // Return pen to the origin
    SendCommands(buffer);

/* Play game function to control the flow of the game */
    printf("The game will now begin\n");
    int GameResult = PlayGame(shapes, PlayerShapes, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax);
    if (GameResult != 0)
        {
            printf("Error: There was an issue during the game\n");
            printf("GAME OVER\n");
            printf("The robot will now reset if you would like to try playing again\n");
        }
    else
        {
            printf("Success: GAME OVER, the system will now reset if you would like to play again\n");
        }
/* As stated in the brief return the pen to the grid origin */
    sprintf(buffer, "S0\n");
    SendCommands(buffer);
    sprintf(buffer, "G0 X0 Y0\n");
    SendCommands(buffer);

    // Before we exit the program we need to close the COM port
    CloseRS232Port();
    printf("Com port now closed\n");
    
/* A final check to make sure all memory has been freed */
    FreeShapeData(&shapes, &numShapes);
    printf("Success: All shape data has now been successfully released into the abyss\n");
    printf("If you would like to play again please remove and replace the paper\n");
/* GameResult is returned here to make sure main is not cancelled before robot is reset */
    return (GameResult);
}

// Send the data to the robot - note in 'PC' mode you need to hit space twice
// as the dummy 'WaitForReply' has a getch() within the function.
void SendCommands (char *buffer )
{
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    WaitForReply();
    Sleep(100); // Can omit this when using the writing robot but has minimal effect
    // getch(); // Omit this once basic testing with emulator has taken place
}
