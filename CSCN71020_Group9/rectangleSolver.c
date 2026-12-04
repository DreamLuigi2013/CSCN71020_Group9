#define _USE_MATH_DEFINES

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "rectangleSolver.h"

#define ERROR -1

#define X_COORD 0
#define Y_COORD 1
#define SIZE_OF_POINT 2

#define NUM_OF_TRI_SIDES 3
#define NUM_OF_TRI_POINTS 3
#define NUM_OF_TRI_ANGLES 3
#define NUM_OF_TRIANGLES 4

#define P1 0
#define P2 1
#define P3 2
#define P4 3

#define NUM_OF_RECT_SIDE_PATHS 3
#define NUM_OF_QUAD_SIDES 4
#define NUM_OF_QUAD_POINTS 4

#define SIDE_LEN_1 0
#define SIDE_LEN_2 1
#define SIDE_LEN_3 2
#define ANGLE_ERROR 0.000000001

double* findTriangleLengthsFromRectanglePoints(double* points, double* triangleSideLengths) {
	if (points == NULL || triangleSideLengths == NULL) return NULL;

	// triangleSideLengths
	// [ 0  0  0 ] triangle1
	// [ 0  0  0 ] triangle2
	// [ 0  0  0 ] triangle3
	// [ 0  0  0 ] triangle4

	// This is an array representing the triangles but insetad of actual points, they are the indices of the points
	int pointIndices[4][3] =
	{
		{ P1, P2, P3 }, // [ 0  1  2 ] | [ A  B  C ] | 0 > 1 > 2 > 0 | A > B > C > A
		{ P1, P2, P4 }, // [ 0  1  3 ] | [ A  B  D ] | 0 > 1 > 3 > 0 | A > B > D > A
		{ P1, P3, P4 }, // [ 0  2  3 ] | [ A  C  D ] | 0 > 2 > 3 > 0 | A > C > D > A
		{ P2, P3, P4 }  // [ 1  2  3 ] | [ B  C  D ] | 1 > 2 > 3 > 1 | B > C > D > B
	};

	// Loop 1: trangle1 gets assigned sides AB, BC, CA
	// Loop 2: trangle2 gets assigned sides AB, BD, DA
	// Loop 3: trangle3 gets assigned sides AC, CD, DA
	// Loop 4: trangle4 gets assigned sides BC, CD, DB

	// For each of the 4 corner triangles of the quadrilateral that the 4 points form.
	for (int tri = 0; tri < NUM_OF_TRIANGLES; tri++) {
		// Loop through all the 3 sides of each triangle.
		for (int i = 0; i < NUM_OF_TRI_SIDES; i++) {
			// Set the current index of the point we are looking to a variable
			// The right side of the assignment is an index
			// in a matrix called pointsIndice
			// which holds the indexs for the points in the points array
			int currPointIndex = pointIndices[tri][i];        
			
			// Set nextPointIndex to the the point next to the currPointIndex.
			// If currPointIndex is on the last point index for that row, 
			// nextPointIndex wraps around and gets set to the first point in that row's index
			int nextPointIndex = pointIndices[tri][(i + 1) % NUM_OF_TRI_POINTS];

			// Set x1, y1, x2, y2 to the coordinates of the current point and next point
			double x1 = points[currPointIndex * SIZE_OF_POINT + X_COORD];
			double y1 = points[currPointIndex * SIZE_OF_POINT + Y_COORD];

			double x2 = points[nextPointIndex * SIZE_OF_POINT + X_COORD];
			double y2 = points[nextPointIndex * SIZE_OF_POINT + Y_COORD];

			// Finds the differences of the x's and y's, 
			// and use them to find the side length of the current side using the pythagorean theorem. 
			// distance/length formula = sqrt( (x2 - x1)^2 + (y2 - y1)^2 )
			double dx = x2 - x1;
			double dy = y2 - y1;

			// The result will be the side length of the current side
			// The side length is then stored to 
			// the corresponding location which matches the triangle and side(1-3)
			triangleSideLengths[tri * NUM_OF_TRI_SIDES + i] = sqrt(dx * dx + dy * dy);
		}
	}

	return triangleSideLengths;
}


double convertToDegreesRect(double rad) {
	return rad * (180.0 / M_PI);
}

double convertToRadiansRect(double deg) {
	return deg * (M_PI / 180.0);
}

double* findRectangleTriangleAngles(double side1, double side2, double side3, double* angles) {
	if (side1 <= 0 || side2 <= 0 || side3 <= 0 || angles == NULL) return NULL;

	// c^2 = a^2 + b^2 - 2ab*cos(C)
	// C = arccos( (a^2 + b^2 - c^2) / (2ab) )

	// a^2 = b^2 + c^2 - 2bc*cos(A)
	// A = arccos( (b^2 + c^2 - a^2) / (2bc) )

	// b^2 = a^2 + c^2 - 2ac*cos(B)
	// B = arccos( (a^2 + c^2 - b^2) / (2ac) )

	// 180/pi = math to convert radians into degrees
	angles[0] = convertToDegreesRect(acos((side2 * side2 + side3 * side3 - side1 * side1) / (2.0 * side2 * side3)));
	angles[1] = convertToDegreesRect(acos((side1 * side1 + side3 * side3 - side2 * side2) / (2.0 * side1 * side3)));
	angles[2] = 180.0 - angles[0] - angles[1];

	return angles;
}

bool isARectangle(double* rectangleTriangleSideLengths) {
	if (rectangleTriangleSideLengths == NULL) return false;

	for (int tri = 0; tri < NUM_OF_TRIANGLES; tri++) {
		// Set each side length variable to its corresponding three side lengths of the current triangle
		double s1 = rectangleTriangleSideLengths[tri * NUM_OF_TRI_SIDES + SIDE_LEN_1];
		double s2 = rectangleTriangleSideLengths[tri * NUM_OF_TRI_SIDES + SIDE_LEN_2];
		double s3 = rectangleTriangleSideLengths[tri * NUM_OF_TRI_SIDES + SIDE_LEN_3];
		
		// Get the angles to each corresponding side and store to arr
		double anglesArr[3] = { 0,0,0 };
		double* angles = findRectangleTriangleAngles(s1, s2, s3, anglesArr);
		if (angles == NULL) return false;

		// Tracks if the current triangle has a 90 degree angle within it
		bool currTriHas90 = false;

		for (int i = 0; i < NUM_OF_TRI_ANGLES; i++) {
			// Checks if the floating point absolute value is less than some error term.
			// Since the angle value is not an integer, subtracting 90 degrees won't return 0.
			// And just rounding it normally with integer truncation would give incorrect results
			// in some cases, which is why this method is used.
			if (fabs(angles[i] - 90.0) < ANGLE_ERROR) {
				// Marked true since the angle is 90 degrees
				currTriHas90 = true;

				// breaks out of the current loop because the current triangle already has a 90 degree angle
				break;
			}
		}

		// If the current trangle has no 90 degree angle, then the quadrilateral is not a rectangle
		if (!currTriHas90) return false;
	}

	return true;
}

double findQuadrilateralPerimeter(double* points) {
	if (points == NULL) return ERROR;

	// AB, BC, CD, AD
	// AB, BD, CD, AC
	// AC, BC, BD, AD
	int pointIndices[3][4] =
	{
		{ P1, P2, P3, P4 }, // ABCD
		{ P1, P2, P4, P3 }, // ABDC
		{ P2, P3, P2, P4 }  // ACBD
	};

	double perimeters[3];
	double perimeter = 0;

	for (int path = 0; path < NUM_OF_RECT_SIDE_PATHS; path++) {
		for (int i = 0; i < NUM_OF_QUAD_SIDES; i++) {
			int currentPoint = pointIndices[path][i];
			int nextPoint = pointIndices[path][(i + 1) % NUM_OF_QUAD_POINTS];

			double x1 = points[currentPoint * SIZE_OF_POINT + X_COORD];
			double y1 = points[currentPoint * SIZE_OF_POINT + Y_COORD];

			double x2 = points[nextPoint * SIZE_OF_POINT + X_COORD];
			double y2 = points[nextPoint * SIZE_OF_POINT + Y_COORD];

			double dx = x2 - x1;
			double dy = y2 - y1;
			double sideLen;

			sideLen = sqrt(dx * dx + dy * dy);
			perimeter += sideLen;
		}
		perimeters[path] = perimeter;
		perimeter = 0;
	}

	// The smallest of the 3 perimeters of the possible paths of the 4 points is
	// the perimeter of the shape whose lines do not have an intersection.
	// Aka the shape with lines that are only the outside lines.
	perimeter = perimeters[0];

	for (int i = 0; i < NUM_OF_RECT_SIDE_PATHS; i++) {
		if (perimeters[i] < perimeter) {
			perimeter = perimeters[i];
		}
	}

	return perimeter;
}

double findRectangleArea(double* points) {
	if (points == NULL) return ERROR;

	double area = 0;
	double perimeters[3];
	double perimeter = 0;

	// AB, BC, CD, AD
	// AB, BD, CD, AC
	// AC, BC, BD, AD
	int pointIndices[3][4] =
	{
		{ P1, P2, P3, P4 }, // ABCD
		{ P1, P2, P4, P3 }, // ABDC
		{ P2, P3, P2, P4 }  // ACBD
	};

	double sideLengths[3][4] = {
		{ 0, 0, 0, 0 },
		{ 0, 0, 0, 0 },
		{ 0, 0, 0, 0 }
	};


	for (int path = 0; path < NUM_OF_RECT_SIDE_PATHS; path++) {
		for (int i = 0; i < NUM_OF_QUAD_SIDES; i++) {
			int currentPoint = pointIndices[path][i];
			int nextPoint = pointIndices[path][(i + 1) % NUM_OF_QUAD_POINTS];

			double x1 = points[currentPoint * SIZE_OF_POINT + X_COORD];
			double y1 = points[currentPoint * SIZE_OF_POINT + Y_COORD];

			double x2 = points[nextPoint * SIZE_OF_POINT + X_COORD];
			double y2 = points[nextPoint * SIZE_OF_POINT + Y_COORD];

			double dx = x2 - x1;
			double dy = y2 - y1;
			double sideLen;

			sideLen = sqrt(dx * dx + dy * dy);
			sideLengths[path][i] = sideLen;
			perimeter += sideLen;
		}
		perimeters[path] = perimeter;
		perimeter = 0;
	}

	perimeter = perimeters[0];
	int outerSideLenPathIndex = 0;

	for (int i = 0; i < NUM_OF_RECT_SIDE_PATHS; i++) {
		if (perimeters[i] < perimeter) {
			perimeter = perimeters[i];
			outerSideLenPathIndex = i;
		}
	}

	double smallestSideLen = sideLengths[outerSideLenPathIndex][0];
	for (int i = 0; i < NUM_OF_QUAD_SIDES; i++) {
		if (sideLengths[outerSideLenPathIndex][i] < smallestSideLen) {
			smallestSideLen = sideLengths[outerSideLenPathIndex][i];
		}
	}

	double largestSideLen = sideLengths[outerSideLenPathIndex][0];
	for (int i = 0; i < NUM_OF_QUAD_SIDES; i++) {
		if (sideLengths[outerSideLenPathIndex][i] > largestSideLen) {
			largestSideLen = sideLengths[outerSideLenPathIndex][i];
		}
	}

	area = smallestSideLen * largestSideLen;
	return area;
}

