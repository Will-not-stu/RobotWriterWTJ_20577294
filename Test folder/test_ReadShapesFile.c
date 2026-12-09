#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../RobotWriterWTJ_20577294/ShapeData.h"

void ReadTest1(void);
void ReadTest2(void);
void ReadTest3(void);
void ReadTest4(void);
void ReadTest5(void);
void ReadTest6(void);
void ReadTest7(void);
void ReadTest8(void);
void ReadTest9(void);
void ReadTest10(void);
void ReadTest11(void);
void ReadTest12(void);
void ReadTest13(void);



void TestReadShapesFile(void)
{
    ReadTest1();
    ReadTest2();
    ReadTest3();
    ReadTest4();
    ReadTest5();
    ReadTest6();
    ReadTest7();
    ReadTest8();
    ReadTest9(); 
    ReadTest10();
    ReadTest11();
    ReadTest12();
    ReadTest13();                          
}

void ReadTest1(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/ShapeStrokeData.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    ReadShapesFile(FileName, &shapes, &numShapes);

    printf("Expected number of shapes is 5\n");
    printf("Actual number of shapes = %d\n", numShapes);
    if (numShapes == 5 && shapes != NULL)
    {
        printf("Valid file test PASSED\n");
    }
    else
    {
        printf("Valid file test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest2(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/1hape3Str0keDa7a.png"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Wrong filename test PASSED\n");
    }
    else
    {
        printf("Wrong filename test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest3(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/Empty.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0; 

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Empty file test PASSED\n");
    }
    else
    {
        printf("Empty file test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest4(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/WrongHeader.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0; 

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Wrong header test PASSED\n");
    }
    else
    {
        printf("Wrong header test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest5(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/CustomShape.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;    

    ReadShapesFile(FileName, &shapes, &numShapes);

    printf("Expected number of shapes is 6\n");
    printf("Actual number of shapes = %d\n", numShapes);
    if (numShapes == 6 && shapes != NULL && strcmp(shapes[5].shapeName, "CUSTOM_SHAPE") == 0)
    {
        printf("Custom shape test PASSED\n");
    }
    else
    {
        printf("Custom shape test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest6(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/InvalidCoordinate.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Invalid coordinate test PASSED\n");
    }
    else
    {
        printf("Invalid coordinate test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest7(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/InvalidPenState.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Invalid pen state test PASSED\n");
    }
    else
    {
        printf("Invalid pen state test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest8(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/WrongNumberPoints.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0; 

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Wrong number of points test PASSED\n");
    }
    else
    {
        printf("Wrong number of points test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest9(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/WrongShapesNumber.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0; 

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Wrong number of shapes test PASSED\n");
    }
    else
    {
        printf("Wrong number of shapes test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest10(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/UnexpectedEOF.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Unexpected EOF test PASSED\n");
    }
    else
    {
        printf("Unexpected EOF test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest11(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/InsufficientPoints.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Insufficient points test PASSED\n");
    }
    else
    {
        printf("Insufficient points test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest12(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/InsufficientShapes.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Insufficient shapes test PASSED\n");
    }
    else
    {
        printf("Insufficient shapes test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}

void ReadTest13(void)
{
    const char *FileName = "Test folder/Test inputs/Read file tests/AdditionalData.txt"; 
    Shape *shapes = NULL;           
    int numShapes = 0;              

    if(ReadShapesFile(FileName, &shapes, &numShapes) != 0)
    {
        printf("Additional data test PASSED\n");
    }
    else
    {
        printf("Additional data test FAILED\n");
    }

/* Release dynamically stored array */
    if (shapes != NULL)
    {
        FreeShapeData(&shapes, &numShapes);
    }
}
