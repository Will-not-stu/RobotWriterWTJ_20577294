void TestReadShapesFile(void);
void TestShapeSelection(void);
void TestGridSelection(void);
void TestValidateMove(void);
void TestCheckForWinner(void);
void TestShapeScale(void);
void TestTransformCoord(void);
void TestFreeShapeData(void);

void SendCommands(char *buffer)                 // Dummy function for testing purposes
{
    (void)buffer;
}


int main(void)
{
    /* To run a testing function simply uncomment it, all functions can be tested at once if required */
    //TestReadShapesFile();                     
    //TestShapeSelection();
    //TestGridSelection();
    //TestValidateMove();
    //TestCheckForWinner();
    //TestShapeScale();
    //PlayGame function tested in actual main, outputs retained within the test folder
    //TestTransformCoord();
    //TestFreeShapeData();
    
    return 0;
}