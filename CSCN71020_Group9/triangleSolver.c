#define _USE_MATH_DEFINES

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "triangleSolver.h"

#define ERROR -1
#define SUCCESS 0

// Return a message based on the type of trangle
char* analyzeTriangle(double side1, double side2, double side3) {
	// Sides need to be positive and non zero
	if (side1 <= 0 || side2 <= 0 || side3 <= 0) {
		return "Not a triangle";
	}
	// All sides equal
	else if (side1 == side2 && side1 == side3) {
		return "Equilateral Triangle";
	}
	// Isosceles have two equal sides. Third side much pass the Triangle Inequality Theorem.
	else if ((side1 == side2 && side3 < (side1 + side2)) ||
		     (side1 == side3 && side2 < (side1 + side3)) ||
		     (side2 == side3 && side1 < (side2 + side3))) 
	{
		return "Isosceles Triangle";
	}
	// Scalene has all 3 diffeent side lengths. Agian, each side must pass the Triangle Inequality Theorem.
	else if ((side1 + side2 > side3) && (side2 + side3 > side1) && (side3 + side1 > side2)) {
		return "Scalene Triangle";
	}
	// If any of the triangles aren;t matched and the Triangle Inequality Theorem is not true 
	// for the inputted side lengths, it is not a triangle
	else {
		return "Not a triangle";
	}
}

// Converts Radians to Degrees
double convertToDegrees(double rad) {
	return rad * (180.0 / M_PI);
}

// Converts Degrees to Radians
double convertToRadians(double deg) {
	return deg * (M_PI / 180.0);
}

double* triangleAngleFinder(double side1, double side2, double side3, double* angles) {
	if (side1 <= 0 || side2 <= 0 || side3 <= 0 || angles == NULL) return NULL;

	// c^2 = a^2 + b^2 - 2ab*cos(C)
	// C = arccos( (a^2 + b^2 - c^2) / (2ab) )

	// a^2 = b^2 + c^2 - 2bc*cos(A)
	// A = arccos( (b^2 + c^2 - a^2) / (2bc) )

	// b^2 = a^2 + c^2 - 2ac*cos(B)
	// B = arccos( (a^2 + c^2 - b^2) / (2ac) )

	// 180/pi = math to convert radians into degrees

	// Rearranged cosine law to find the angles of the triangle based on the side lengths
	angles[0] = convertToDegrees(acos((side2 * side2 + side3 * side3 - side1 * side1) / (2.0 * side2 * side3)));
	angles[1] = convertToDegrees(acos((side1 * side1 + side3 * side3 - side2 * side2) / (2.0 * side1 * side3)));
	angles[2] = 180.0 - angles[0] - angles[1];

	// return the array of angles
	return angles;
}
