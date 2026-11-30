#include<stdio.h>
#include<stdbool.h>

#include "rectangle.h"

#define NUM_OF_POINTS 4

double* pointsCoordinates(double* points) {
	if (points == NULL) return NULL;

	double pointX = 0;
	double pointY = 0;

	int invalidInputBufferClearer;
	int scanfVal;
	bool valid;

	for (int i = 0; i < NUM_OF_POINTS; i++) {
		do {
			valid = false;

			printf("Please enter your x coordinate for point %d: ", i + 1);
			scanfVal = scanf_s("%lf", &pointX);

			if (scanfVal == 0 || scanfVal == EOF) {
				printf("Invalid Input! Please try again.\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				printf("\n");
				continue;
			}

			valid = true;
		} while (!valid);
		*(points + ((i * 2) + 0)) = pointX;

		do {
			valid = false;

			printf("Please enter your y coordinate for point %d: ", i + 1);
			scanfVal = scanf_s("%lf", &pointY);

			if (scanfVal == 0 || scanfVal == EOF) {
				printf("Invalid Input! Please try again.\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				printf("\n");
				continue;
			}

			valid = true;
		} while (!valid);
		*(points + ((i * 2) + 1)) = pointY;

		printf("\n");
	}

	return points;
}