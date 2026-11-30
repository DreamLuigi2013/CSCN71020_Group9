#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

double* findTriangleLengthsFromRectanglePoints(double* points, double* triangleSideLengths);

double convertToDegreesRect(double rad);
double convertToRadiansRect(double deg);
double* rectangleTriangleAngleFinder(double side1, double side2, double side3, double* angles);
bool isARectangle(double* rectangleTriangleSideLengths);

#ifdef __cplusplus
}
#endif