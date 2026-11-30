#include <stdio.h>
#include <stdbool.h>

#include "triangle.h"

#define ERROR -1
#define SUCCESS 0

#define MIN_SIDE_LENGTH 0.0
#define MAX_SIDE_LENGTH 100000.0
#define NUM_OF_TRI_SIDES 3

int getTriangleSideInput(double* side, int side_num) {
	if (side == NULL || side_num <= 0) return ERROR;

	bool valid;
	int scanfValue;
	int invalidInputBufferClearer;

	do {
		valid = false;

		printf_s("Side %d: ", side_num);
		scanfValue = scanf_s("%lf", side);

		if (scanfValue == 0 || scanfValue == EOF) {
			printf("Error, input invalid. Input must be a decimal number.\n\n");

			while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);
			continue;
		}

		if (MIN_SIDE_LENGTH >= *side || *side > MAX_SIDE_LENGTH) {
			printf("Error, input must be between %.0lf(not including) and %.0lf.\n\n", MIN_SIDE_LENGTH, MAX_SIDE_LENGTH);

			continue;
		}
		printf("\n");

		valid = true;
	} while (!valid);
	return SUCCESS;
}

double* getTriangleSides(double* triangleSides) {
	if (triangleSides == NULL) return NULL;

	printf_s("Enter triangle lengths:\n");

	for (int i = 0; i < NUM_OF_TRI_SIDES; i++) {
		int success_val = getTriangleSideInput(&triangleSides[i], i + 1);
		if (success_val == ERROR) return NULL;
	}
	return triangleSides;
}