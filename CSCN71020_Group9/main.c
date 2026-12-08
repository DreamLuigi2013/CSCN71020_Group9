#include <stdio.h>
#include <stdlib.h>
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

void printGoodbye() {
	printf_s("========================================================== THE END ====================================================");
}

// ===================== MENU INPUT GATHERING AND DISPLAY =====================
void printShapeMenu() {
	printf_s("Shape Menu:\n");
	printf_s("0. Exit\n");
	printf_s("1. Triangle\n");
	printf_s("2. Quadrilateral\n");
}

void getShapeMenuInput(int* menuChoice) {
	bool valid;
	int scanfValue;
	int invalidInputBufferClearer;
	char secondEnteredInputChar;

	// While the answer is not valid, continue looping through the input
	do {
		valid = false;

		// Get input
		printf_s("Enter a number: ");
		// The character inputted after the menu answer is read to check if 
		// there was something that wasn't a newline character. For example, 2adadsada instead of 2 [ENTER KEY PRESS] (2\n)
		scanfValue = scanf_s("%d%c", menuChoice, &secondEnteredInputChar, sizeof(char));

		// If there was not number inputted and just letters, it will give an error 
		if (scanfValue == 0 || scanfValue == EOF) {
			printf("Error, input invalid. Input must be an integer.\n\n");

			// Consume chars left in the input buffer
			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);
			
			continue;
		}

		// If a number was inputted corrected and the char after the number was read(scnaf value of 2), 
		// and the last inputted character was not a new line, then throw an error and
		// eat the characters left in the buffer
		if (scanfValue == 2 && secondEnteredInputChar != '\n') {
			printf("Error, input invalid. Input must be an integer.\n\n");

			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

			continue;
		}

		// Make sure the menu answer is a whole number 0 <= ans <= 2
		if (MIN_SHAPE_MENU_VALUE > *menuChoice || *menuChoice > MAX_SHAPE_MENU_VALUE) {
			printf("Error, input must be between %d and %d.\n\n", MIN_SHAPE_MENU_VALUE, MAX_SHAPE_MENU_VALUE);

			continue;
		}

		// If all the conditions pass, exit the loop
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
		char* possibleComma = (point != NUM_RECT_POINTS - 1) ? ",\n" : "";

		printf("(%.2lf, %.2lf)%s", rectPointX, rectPointY, possibleComma);
	}
}

// ===================================== MENU DEPENDANT LOGIC =====================================
void exitMenuAction(bool* continueProgram) {
	// Takes in the boolean controlling the
	// program loop and sets it to false so
    // it will break out if the loop before
	//	the next cycle
	*continueProgram = false;
}

// ============================= TRIANGLE CHOSEN ==============================
int triangleMenuAction() {
	printf_s("Triangle selected.\n\n");

	// Get user input for the 3 triangke side lengths
	double triangleSidesArr[3] = { 0, 0, 0 };
	double* triangleSides = getTriangleSides(triangleSidesArr);
	if (triangleSides == NULL) return ERROR;

	// Get the result of the type of triangle based on the side lengths
	char* triangleSidesResult = analyzeTriangle(triangleSides[0], triangleSides[1], triangleSides[2]);

	// Display the type of triangle
	printf_s("Type of Triangle:\n");
	printf_s("%s\n", triangleSidesResult);

	// If the trinagle is a valid triangle...
	if (strcmp(triangleSidesResult, "Not a triangle") != 0) {
		// Find the angles of the triangke based on its side lengths
		double triangleAnglesArr[3] = { 0,0,0 };
		double* triangleAngles = triangleAngleFinder(triangleSides[0], triangleSides[1], triangleSides[2], triangleAnglesArr);
		if (triangleAngles == NULL) return ERROR;

		// Display the angles
		printTriangleAngles(triangleAngles);
	}

	return SUCCESS;
}

// =========================== QUADRILATERAL CHOSEN ===========================
int quadrilateralMenuAction() {
	printf_s("Quadrilateral Selected.\n\n");

	// Define a zeroed array of four size 2 arrays(points)
	double rectanglePointsArr[4][2] =
	{
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 },
		{ 0, 0 }
	};
	// Fill the points array with the user inputted coordinates
	double* rectanglePoints = pointsCoordinates(rectanglePointsArr);
	if (rectanglePoints == NULL) return ERROR;

	// Define a zeroed array to stored a specific format of side lengths
	// for the quadrilateral. Each row is a corner trangle
	// made from three of the 6 possible lines that connect all the points 
	// of a quadrilateral to every other point. Row is the corner triangle, 
	// column is the side 1, 2, or 3
	double rectangleTriangleSideLengthsArr[4][3] =
	{
		{ 0, 0, 0 },
		{ 0, 0, 0 },
		{ 0, 0, 0 },
		{ 0, 0, 0 }
	};
	// Fill the array with the four corner trangle side lengths
	double* rectangleTriangleSideLengths = findTriangleLengthsFromRectanglePoints(
		rectanglePoints, rectangleTriangleSideLengthsArr);

	if (rectangleTriangleSideLengths == NULL) return ERROR;

	// Pass the side lengths into a function that checks the angles
	// Of the four corner trangles and checks if there is at least one
	// 90 degree angle in each corner trangle. If there is, it's a rectangle,
	// Else, it's not.
	bool isRectangle = isARectangle(rectangleTriangleSideLengths);

	// Display the points the user entered
	printf("The quadrilateral given by these points:\n");
	displayRectanglePoints(rectanglePoints);
	printf("\n\n");

	char* rectangleResultMessage = (isRectangle) ? "" : " not";

	// Diplays whether or not the user inputted points formed a rectangle
	printf("Is%s a rectangle", rectangleResultMessage);
	printf("\n\n");

	// Find the perimeter of the quadrilateral based on its points
	double quadrilateralPerimeter = findQuadrilateralPerimeter(rectanglePoints);
	if (quadrilateralPerimeter == ERROR) return ERROR;

	// Display the perimeter 
	printf("The perimeter of the quadrilateral: %.2lf", quadrilateralPerimeter);
	printf("\n\n");

	// If the quadrilateral is a rectangle,
	if (isRectangle) {
		// Find the area
		double rectangleArea = findRectangleArea(rectanglePoints);
		if (rectangleArea == ERROR) return ERROR;

		// and display it
		printf("The area of the rectangle: %.2lf", rectangleArea);
	}
	
	return SUCCESS;
}

// ============================================= MAIN =============================================
int main() {
	bool continueProgram = true;
	int shapeChoice = -1;
	int* shapeChoicePtr = &shapeChoice;

	// Holds the information if one of the fuctions had an 
	// error processing internally and had incorrect results.
	// It is very rare for this to happen, but it is possible under
	// the right circumstances
	int success_val = 0;

	// Continues the program loop until the user chooses to exit
	// in the menu after an iteration by typing 0
	while (continueProgram) {
		success_val = SUCCESS;

		// Display the PolygonChecker title card
		printWelcome();

		// get the menu input
		printShapeMenu();
		getShapeMenuInput(shapeChoicePtr);

		switch (shapeChoice) {
			case 0:
				// exit the program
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
				// This area is never reached unless something very strange happens
				printf_s("Invalid value entered.\n");
				break;
		}
		// In the very rare event that there is an interal error in the program's data, 
		//  The program will display this error message
		if (success_val == ERROR) {
			printf("Unfortunately, there has been an error somewhere in the program.\n");
			printf("Please try again.\n");
			printf("Apologies for the inconvience.\n");
		}
	}

	printf("\n");
	printGoodbye();
	return SUCCESS;
}