#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "main.h"

#include "triangle.h"
#include "triangleSolver.h"

#include "rectangle.h"
#include "rectangleSolver.h"

#define ERROR -1
#define SUCCESS 0

#define MIN_SHAPE_MENU_VALUE 0
#define MAX_SHAPE_MENU_VALUE 2

#define X_COORD 0
#define Y_COORD 1
#define SIZE_OF_POINT 2

#define NUM_RECT_POINTS 4

// ====================================== DISPLAY FUNCTIONS =======================================
void printWelcome() {
	printf_s("\n");
	printf_s("\t\t\t\t\t__________                            /\\\n");
	printf_s("\t\t\t\t\t|        |        Welcome to         /  \\\n");
	printf_s("\t\t\t\t\t|________|   The Polygon Checker!   /____\\\n");
	printf_s("\n");
}

// ===================== MENU INPUT GATHERING AND DISPLAY =====================
void printShapeMenu() {
	printf_s("Shape Menu:\n");
	printf_s("0. Exit\n");
	printf_s("1. Triangle\n");
	printf_s("2. Rectangle\n"); // Will change to quadrilateral later
}

void getShapeMenuInput(int* menuChoice) {
	bool valid;
	int scanfValue;
	int invalidInputBufferClearer;

	do {
		valid = false;

		printf_s("Enter a number: ");
		scanfValue = scanf_s("%d", menuChoice);
		
		if (scanfValue == 0 || scanfValue == EOF) {
			printf("Error, input invalid. Input must be an integer.\n\n");

			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);
			
			continue;
		}

		if (MIN_SHAPE_MENU_VALUE > *menuChoice || *menuChoice > MAX_SHAPE_MENU_VALUE) {
			printf("Error, input must be between %d and %d.\n\n", MIN_SHAPE_MENU_VALUE, MAX_SHAPE_MENU_VALUE);

			continue;
		}

		valid = true;
	} while (!valid);
}

// ========================== TRIANGLE ANGLE DISPLAY ==========================
void printTriangleAngles(double* angles) {
	printf("\nThe angles of the inputted triangle:\n");

	printf("Angle 1: %.2lf\n", angles[0]);
	printf("Angle 2: %.2lf\n", angles[1]);
	printf("Angle 3: %.2lf\n", angles[2]);
}

// ========================== RECTANGLE POINT DISPLAY =========================
void displayRectanglePoints(double* rectanglePoints) {
	// Displays the quadrilateral points
	for (int point = 0; point < NUM_RECT_POINTS; point++) {
		double rectPointX = rectanglePoints[point * SIZE_OF_POINT + X_COORD];
		double rectPointY = rectanglePoints[point * SIZE_OF_POINT + Y_COORD];
		char* possibleComma = (point != 3) ? ",\n" : "";

		printf("(%.2lf, %.2lf)%s", rectPointX, rectPointY, possibleComma);
	}
}

// ===================================== MENU DEPENDANT LOGIC =====================================
void exitMenuAction(bool* continueProgram) {
	*continueProgram = false;
}

int triangleMenuAction() {
	printf_s("Triangle selected.\n\n");

	double triangleSidesArr[3] = { 0, 0, 0 };
	double* triangleSides = getTriangleSides(triangleSidesArr);
	if (triangleSides == NULL) return ERROR;

	char* triangleSidesResult = analyzeTriangle(triangleSides[0], triangleSides[1], triangleSides[2]);

	printf_s("%s\n", triangleSidesResult);

	if (strcmp(triangleSidesResult, "Not a triangle") != 0) {
		double triangleAnglesArr[3] = { 0,0,0 };
		double* triangleAngles = triangleAngleFinder(triangleSides[0], triangleSides[1], triangleSides[2], triangleAnglesArr);
		if (triangleAngles == NULL) return ERROR;

		printTriangleAngles(triangleAngles);
	}

	return SUCCESS;
}

int quadrilateralMenuAction() {
	printf_s("Quadrilateral Selected.\n\n");

	double rectanglePointsArr[4][2] =
	{
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 }
	};
	double* rectanglePoints = pointsCoordinates(rectanglePointsArr);
	if (rectanglePoints == NULL) return ERROR;

	double rectangleTriangleSideLengthsArr[4][3] =
	{
		{ 0, 0, 0 },
		{ 0, 0, 0 },
		{ 0, 0, 0 },
		{ 0, 0, 0 }
	};
	double* rectangleTriangleSideLengths = findTriangleLengthsFromRectanglePoints(
		rectanglePoints, rectangleTriangleSideLengthsArr);

	if (rectangleTriangleSideLengths == NULL) return ERROR;

	// Example Points 1: Not a Rectangle
	// [  0.0   0.0 ]
	// [  4.0   0.0 ]
	// [  2.0   2.0 ]
	// [  0.8   1.6 ]
	// Example Points 2: Rectangle
	// [  0.0   0.0 ]
	// [  4.0   4.0 ]
	// [  4.0   0.0 ]
	// [  0.0   4.0 ]
	// Example Points 3: Rotated Rectangle
	// [  0.0  0.0 ]
	// [  3.0  3.0 ]
	// [ -2.0  2.0 ]
	// [  1.0  5.0 ]
	// Example Points 4: Rotated Rectangle 2
	// [  0.0  0.0 ]
	// [  3.0  4.0 ]
	// [ -1.0  2.0 ]
	// [  4.0  2.0 ]

	bool isRectangle = isARectangle(rectangleTriangleSideLengths);

	printf("The quadrilateral given by these points:\n");
	displayRectanglePoints(rectanglePoints);
	printf("\n\n");

	char* rectangleResultMessage = (isRectangle) ? "" : " not";

	printf("Is%s a rectangle", rectangleResultMessage);

	return SUCCESS;
}

// ============================================= MAIN =============================================
int main() {
	bool continueProgram = true;
	int shapeChoice = -1;
	int* shapeChoicePtr = &shapeChoice;
	int success_val = 0;

	while (continueProgram) {
		success_val = SUCCESS;

		printWelcome();

		printShapeMenu();
		getShapeMenuInput(shapeChoicePtr);

		switch (shapeChoice) {
			case 0:
				exitMenuAction(&continueProgram);
				break;
			case 1:
				printf("\n");
				success_val = triangleMenuAction();
				break;
			case 2:
				printf("\n");
				success_val = quadrilateralMenuAction();
				break;
			default:
				printf_s("Invalid value entered.\n");
				break;
		}
		if (success_val == ERROR) {
			printf("Unfortunately, there has been an error somewhere in the program.\n");
			printf("Please try again.\n");
			printf("Apologies for the inconvience.\n");
		}
	}

	printf("\n\n");
	return SUCCESS;
}