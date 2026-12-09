/* File: main.c
* Author: William Jenner
* 
* Source file description:
*   Controls the overall program, co-ordinates the shape data extraction, the game setup, the robot waking up,
*   the game logic loop and any file and memory cleanup. All error handling is appropriately handled between 
*   various files and allows for appropriate program termination.   
*/

#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "rs232.h"
#include "serial.h"

/* Student written functions*/
#include "ShapeData.h"
#include "GameSetup.h"
#include "Drawing.h"
#include "GamePlay.h"


int main(void)
{
    char PlayAgain, ExtraData, Input[100];
    int FirstGame = 1, GameResult = 0, attempts = 0;

/* Play again loop, preventing the program terminating upon any error and allowing the users to try again */
    while (1)
    {

        /* Prevent try again option being displayed on first game */
        if (FirstGame == 0)
            {

                /* Validate try again selection before allowing game to restart */
                while (1)
                {
                    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));    // Windows function, COMMENT OUT IF USING A MAC, discards any previous input before next prompt
                    
                    printf("\nWould you like to play again? (y/n):");
                    fflush(stdout);                                             // The previous printf statement must be displayed before the program looks for input

                    if (fgets(Input, sizeof(Input), stdin) == NULL)
                        {
                            return GameResult;
                        }

                    if (sscanf(Input, " %c %c", &PlayAgain, &ExtraData) == 1)           // Extract a single character and checks for any additional unwanted input
                        {
                            if (PlayAgain == 'y' || PlayAgain == 'Y')
                                {
                                    printf("\nPlease move or replace the paper if require before beginning the next game\n\n");
                                    break;                                              // break leaves the input validation loop and begins a new game
                                }
                            else if (PlayAgain == 'n' || PlayAgain == 'N')
                                {
                                    printf("\n[SUCCESS]: GAME OVER - Thank you for playing :)\n\n");
                                    return GameResult;
                                }
                        }
                    
                    printf("\n\n[ERROR]: Please enter either y/Y or n/N\n");
                    attempts++;
                    
                    /* Terminate the program after 3 attempts have been had */
                    if (attempts >= 3)
                        {
                            printf("\n\n[ERROR]: You have made too many attempts trying to enter y/n\n");
                            return 1;
                        }
                    
                    printf("Attempts remaining: %d\n", 3 - attempts);
                }
            }
        FirstGame = 0, GameResult = 1, attempts = 0;

/* Initialise file reading variables */
        const char *FileName = "ShapeStrokeData.txt"; // Path to the shape stroke data file
        Shape *shapes = NULL;           // Pointer to the dynamically allocated array of shapes
        int numShapes = 0;              // Number of shapes read from the file
        

    /* Read the shape data file */
        int ReadFile = ReadShapesFile(FileName, &shapes, &numShapes);
            if (ReadFile != 0)
            {
                continue;
            }

        printf("[SUCCESS]: %d shapes loaded from %s\n\n", numShapes, FileName);
        Sleep(1500);                                                                // The sleep function is used throughout to create the effect of a classic computer loading frame by frame
        printf("The game setup will now commence\n");

    /* Identify players and their shapes */
        int player1Shape = -1, player2Shape = -1;             // -1 shows that no shape has been selected
        if (ShapeSelection(shapes, numShapes, &player1Shape, &player2Shape) != 0)
            {
                FreeShapeData(&shapes, &numShapes);
                continue;
            }

        int PlayerShapes [2] = {player1Shape, player2Shape};  
        printf("Player 1 has selected: %s\n", shapes[player1Shape].shapeName);
        printf("Player 2 has selected: %s\n\n", shapes[player2Shape].shapeName);
        Sleep(500);

    /* Selection of the size of the playing grid */
        float GridSize;
        if (GridSizeSelection(&GridSize) != 0)
            {
                FreeShapeData(&shapes, &numShapes);
                continue;
            }

    /* Shapes to be scaled according to the grid size */
        float BoxSize = GridSize/3.0f;          // Calculate the side length of each grid square
        float ScaleFactor [2], offsetX [2], offsetY [2], Xmin [2], Ymax [2];    // Arrays to store independent scaling and centering parameters for each player
        int i;

        /* Loop for each players shape to be scaled */
        for (i = 0; i < 2; i++)                                             
            {
                if (ShapeScale(BoxSize, &shapes[PlayerShapes[i]], &ScaleFactor[i], &offsetX[i], &offsetY[i], &Xmin[i], &Ymax[i]) != 0)
                    {
                        break;
                    }
            }
        
        /* Check that both shapes were scaled */
        if (i != 2)
            {
                FreeShapeData(&shapes, &numShapes);
                continue;
            }

    /* Start up the robot before any drawing occurs */
        char buffer [100];
        // If we cannot open the port then give up immediatly
        if ( CanRS232PortBeOpened() == -1 )
        {
            printf("\n\n[ERROR]: Unable to open the COM port\n");
            printf("Please check that the robot is on and you have the correct COM port number\n");
            FreeShapeData(&shapes, &numShapes);
            continue;
        }

        // Time to wake up the robot
        printf ("\nAbout to wake up the robot");

        // We do this by sending a new-line
        sprintf (buffer, "\n");
        // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
        PrintBuffer (&buffer[0]);
        Sleep(100);

        // This is a special case - we wait  until we see a dollar ($)
        WaitForDollar();

        printf ("The robot is now ready to draw\n");

        //These commands get the robot into 'ready to draw mode' and need to be sent before any writing commands
        sprintf (buffer, "G1 X0 Y0 F1000\n");
        SendCommands(buffer);
        sprintf (buffer, "M3\n");
        SendCommands(buffer);
        sprintf (buffer, "S0\n");
        SendCommands(buffer);
        Sleep(500);

    /* Draw the grid */
        printf("\nThe grid is now being drawn\n\n");
        GridDrawing(GridSize, BoxSize);
        sprintf(buffer, "S0\n");
        SendCommands(buffer);
        sprintf(buffer, "G0 X0 Y0\n");                    // Return pen to the origin
        SendCommands(buffer);

    /* Play game function to control the flow of the game */
        Sleep(500);
        /* Small animation for user engagement */
        printf("Initialising gameplay");
        for (i =0; i < 3; i++)
            {
                Sleep(300);
                printf(".");
            }
        printf("\n\n[SUCCESS]: Game ready to play");

        GameResult = PlayGame(shapes, PlayerShapes, BoxSize, ScaleFactor, offsetX, offsetY, Xmin, Ymax);
        Sleep(500);

        if (GameResult != 0)
            {
                printf("\n\n[ERROR]: GAME OVER, please wait for the robot to reset\n\n");
            }
        else
            {
                printf("[SUCCESS]: GAME OVER, please wait for the robot to reset\n\n");
            }
        
        printf("The robot will now reset!\n\n");
        Sleep(1000);

    /* As stated in the brief return the pen to the grid origin */
        sprintf(buffer, "S0\n");
        SendCommands(buffer);
        sprintf(buffer, "G0 X0 Y0\n");
        SendCommands(buffer);

        // Before we exit the program we need to close the COM port
        CloseRS232Port();
        printf("Com port now closed\n\n");
        
    /* Release all dynamically allocated memory */
        FreeShapeData(&shapes, &numShapes);
        printf("[SUCCESS]: All shape data has now been successfully released into the abyss\n\n");
        
    }   // Returns to the beginning of the program if the players would like to continue
    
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
