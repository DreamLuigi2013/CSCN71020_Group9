#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void printWelcome();

void printShapeMenu();
void getShapeMenuInput(int* menuChoice);

void printTriangleAngles(double* angles);

void exitMenuAction(bool* continueProgram);
int triangleMenuAction();
int quadrilateralMenuAction();

#ifdef __cplusplus
}
#endif