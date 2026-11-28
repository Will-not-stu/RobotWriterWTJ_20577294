#include <stdio.h>
#include <string.h>

#ifndef SERIAL_H_INCLUDED
#define SERIAL_H_INCLUDED

#define cport_nr    3                /* COM number minus 1 */
#define bdrate      115200              /* 115200  */

int PrintBuffer (char *buffer);                 //JIB: Needed to match the function
int WaitForReply (void);                        // Wait for OK function
int WaitForDollar (void);                       // Wait for '$' function (for startup)
int CanRS232PortBeOpened ( void );              // Port open check
void CloseRS232Port (void);
void SendCommands(char *buffer);                // Making SendCommands available to other functions

#endif // SERIAL_H_INCLUDED
