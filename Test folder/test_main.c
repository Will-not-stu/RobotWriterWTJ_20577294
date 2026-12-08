void TestReadShapesFile(void);
void TestShapeSelection(void);
void TestGridSelection(void);
void TestValidateMove(void);
void TestCheckForWinner(void);
void TestShapeScale(void);

void SendCommands(char *buffer)                 // Dummy function for testing purposes
{
    (void)buffer;
}


int main(void)
{
    //TestReadShapesFile();                     // Each test must be commented out when a new one is implemented
    //TestShapeSelection();
    //TestGridSelection();
    //TestValidateMove();
    //TestCheckForWinner();
    TestShapeScale();
    return 0;
}