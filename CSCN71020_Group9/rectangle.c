#include<stdio.h>
#include<stdbool.h>

#include "rectangle.h"

#define NUM_OF_POINTS 4
#define MIN_COORD_VALUE -1000000000.0
#define MAX_COORD_VALUE 1000000000.0

double* pointsCoordinates(double* points) {
	if (points == NULL) return NULL;

	double pointX = 0;
	double pointY = 0;

	bool valid;
	int scanfVal;
	int invalidInputBufferClearer;
	char secondEnteredInputChar;


	for (int i = 0; i < NUM_OF_POINTS; i++) {
		do {
			valid = false;

			printf("Enter X coordinate for point %d: ", i + 1);
			scanfVal = scanf_s("%lf%c", &pointX, &secondEnteredInputChar, sizeof(char));

			if (scanfVal == 0 || scanfVal == EOF) {
				printf("Invalid Input! Please try again.\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				printf("\n");
				continue;
			}

			if (scanfVal == 2 && secondEnteredInputChar != '\n') {
				printf("Error, input invalid. Input must be an integer.\n\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				continue;
			}

			if (pointX < MIN_COORD_VALUE || pointX > MAX_COORD_VALUE) {
				printf("Invalid Input! Input must be a number(%.0lf to %.0lf)\n\n", MIN_COORD_VALUE, MAX_COORD_VALUE);

				continue;
			}

			valid = true;
		} while (!valid);
		*(points + ((i * 2) + 0)) = pointX;

		do {
			valid = false;

			printf("Enter Y coordinate for point %d: ", i + 1);
			scanfVal = scanf_s("%lf%c", &pointY, &secondEnteredInputChar, sizeof(char));

			if (scanfVal == 0 || scanfVal == EOF) {
				printf("Invalid Input! Please try again.\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				printf("\n");
				continue;
			}

			if (scanfVal == 2 && secondEnteredInputChar != '\n') {
				printf("Error, input invalid. Input must be an integer.\n\n");

				while ((invalidInputBufferClearer = getchar()) != '\n' && invalidInputBufferClearer != EOF);

				continue;
			}

			if (pointY < MIN_COORD_VALUE || pointY> MAX_COORD_VALUE) {
				printf("Invalid Input! Input must be a number(%.0lf to %.0lf)\n\n", MIN_COORD_VALUE, MAX_COORD_VALUE);

				continue;
			}

			valid = true;
		} while (!valid);
		*(points + ((i * 2) + 1)) = pointY;

		printf("\n");
	}

	return points;
}