#include <stdio.h>
#include <stdbool.h>

#include "triangle.h"

#define ERROR -1
#define SUCCESS 0

#define MIN_SIDE_LENGTH 0.0
#define MAX_SIDE_LENGTH 100000.0
#define NUM_OF_TRI_SIDES 3

// Gets input for a single trinagle side
int getTriangleSideInput(double* side, int side_num) {
	if (side == NULL || side_num <= 0) return ERROR;

	bool valid;
	int scanfValue;
	int invalidInputBufferClearer;
	char secondEnteredInputChar;

	// While the answer is not valid, continue looping through the input
	do {
		valid = false;

		// Get input
		printf_s("Side %d: ", side_num);

		// The character inputted after the menu answer is read to check if 
		// there was something that wasn't a newline character. For example, 2adadsada instead of 2 [ENTER KEY PRESS] (2\n)
		scanfValue = scanf_s("%lf%c", side, &secondEnteredInputChar, sizeof(char));

		// If input is not a valid number...
		if (scanfValue == 0 || scanfValue == EOF) {
			// print error message
			printf("Error, input invalid. Input must be a decimal number.\n\n");

			// Consume chars left in the input buffer
			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);
			// contiue loop to re get input
			continue; 
		}

		// If a number was inputted corrected and the char after the number was read(scnaf value of 2), 
		// and the last inputted character was not a new line, then throw an error and
		// eat the characters left in the buffer
		if (scanfValue == 2 && secondEnteredInputChar != '\n') {
			printf("Error, input invalid. Input must be an decimal number.\n\n");

			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

			continue;
		}

		// Range check side lengths: 0 < side <= 100000 must be true, else error and re-get input
		if (MIN_SIDE_LENGTH >= *side || *side > MAX_SIDE_LENGTH) {
			printf("Error, input must be between %.0lf(not including) and %.0lf.\n\n", MIN_SIDE_LENGTH, MAX_SIDE_LENGTH);

			continue;
		}
		printf("\n");

		// If the two error cases were not reached, exit the loop
		valid = true;
	} while (!valid);
	return SUCCESS;
}

// Get all three triangle side lengths and return array
double* getTriangleSides(double* triangleSides) {
	if (triangleSides == NULL) return NULL;

	printf_s("Enter the triangle side lengths:\n");

	// for each triangke side, get the side input
	for (int i = 0; i < NUM_OF_TRI_SIDES; i++) {
		int success_val = getTriangleSideInput(&triangleSides[i], i + 1);
		if (success_val == ERROR) return NULL;
	}
	return triangleSides;
}