#ifndef ShapeData_H                  // Checks function has not already been defined
#define ShapeData_H                  

    typedef struct                  // Stroke data of one movement instruction
    {
        float x, y;
        int penState;
    } Point;

    typedef struct                  // Shape data of one shape
    {
        char shapeName[47];         // 47 Characters covers names up to a 65,537 sided polygon
        int numPoints;              // Number of strokes in the shape data
        Point *points;              // Pointer to a dynamically allocated array of Point structures
    } Shape;
    

    /* Reads, validates and dynamically stores shape data from a text file, 0 is returned on success and 1 is returned on failure */
    int ReadShapesFile(const char *FileName, Shape **shapes, int *numShapes); // Function prototype

    /* Releases all dynamically allocated shape and stroke data, resetting the shape pointer and shape count */
    void FreeShapeData(Shape **shapes, int *numShapes);
    
#endif