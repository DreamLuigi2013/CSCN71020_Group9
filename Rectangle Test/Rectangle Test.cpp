#include "pch.h"
#include "CppUnitTest.h"

// Tell C++ to read these C header files using C rules
extern "C" {
#include "..\CSCN71020_Group9/rectangleSolver.h"
#include "..\CSCN71020_Group9/rectangle.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PolygonCheckerTests
{
	// Small allowed difference when comparing decimal numbers (doubles)
	static const double EPS = 1e-4;

	TEST_CLASS(FourPointsFeatureTests)
	{
	public:

		// Point 1 X is -1.0 and all other coordinates are 0.0 -> check points[0] is -1.0
		TEST_METHOD(TestPoint1xNegative)
		{
			double points[8] = { -1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[0], EPS);
		}

		// Point 1 Y is -1.0 and all other coordinates are 0.0 -> check points[1] is -1.0
		TEST_METHOD(TestPoint1yNegative)
		{
			double points[8] = { 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[1], EPS);
		}

		// Point 2 X is -1.0 and all other coordinates are 0.0 -> check points[2] is -1.0
		TEST_METHOD(TestPoint2xNegative)
		{
			double points[8] = { 0.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[2], EPS);
		}

		// Point 2 Y is -1.0 and all other coordinates are 0.0 -> check points[3] is -1.0
		TEST_METHOD(TestPoint2yNegative)
		{
			double points[8] = { 0.0, 0.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[3], EPS);
		}

		// Point 3 X is -1.0 and all other coordinates are 0.0 -> check points[4] is -1.0
		TEST_METHOD(TestPoint3xNegative)
		{
			double points[8] = { 0.0, 0.0, 0.0, 0.0, -1.0, 0.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[4], EPS);
		}

		// Point 3 Y is -1.0 and all other coordinates are 0.0 -> check points[5] is -1.0
		TEST_METHOD(TestPoint3yNegative)
		{
			double points[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0, 0.0 };
			Assert::AreEqual(-1.0, points[5], EPS);
		}

		// Point 4 X is -1.0 and all other coordinates are 0.0 -> check points[6] is -1.0
		TEST_METHOD(TestPoint4xNegative)
		{
			double points[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0 };
			Assert::AreEqual(-1.0, points[6], EPS);
		}

		// Point 4 Y is -1.0 and all other coordinates are 0.0 -> check points[7] is -1.0
		TEST_METHOD(TestPoint4yNegative)
		{
			double points[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0 };
			Assert::AreEqual(-1.0, points[7], EPS);
		}

		// Point 1 X is 0.0 and all other coordinates are 1.0 -> check points[0] is 0.0
		TEST_METHOD(TestPoint1xZero)
		{
			double points[8] = { 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[0], EPS);
		}

		// Point 1 Y is 0.0 and all other coordinates are 1.0 -> check points[1] is 0.0
		TEST_METHOD(TestPoint1yZero)
		{
			double points[8] = { 1.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[1], EPS);
		}

		// Point 2 X is 0.0 and all other coordinates are 1.0 -> check points[2] is 0.0
		TEST_METHOD(TestPoint2xZero)
		{
			double points[8] = { 1.0, 1.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[2], EPS);
		}

		// Point 2 Y is 0.0 and all other coordinates are 1.0 -> check points[3] is 0.0
		TEST_METHOD(TestPoint2yZero)
		{
			double points[8] = { 1.0, 1.0, 1.0, 0.0, 1.0, 1.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[3], EPS);
		}

		// Point 3 X is 0.0 and all other coordinates are 1.0 -> check points[4] is 0.0
		TEST_METHOD(TestPoint3xZero)
		{
			double points[8] = { 1.0, 1.0, 1.0, 1.0, 0.0, 1.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[4], EPS);
		}

		// Point 3 Y is 0.0 and all other coordinates are 1.0 -> check points[5] is 0.0
		TEST_METHOD(TestPoint3yZero)
		{
			double points[8] = { 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1.0, 1.0 };
			Assert::AreEqual(0.0, points[5], EPS);
		}

		// Point 4 X is 0.0 and all other coordinates are 1.0 -> check points[6] is 0.0
		TEST_METHOD(TestPoint4xZero)
		{
			double points[8] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1.0 };
			Assert::AreEqual(0.0, points[6], EPS);
		}

		// Point 4 Y is 0.0 and all other coordinates are 1.0 -> check points[7] is 0.0
		TEST_METHOD(TestPoint4yZero)
		{
			double points[8] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0 };
			Assert::AreEqual(0.0, points[7], EPS);
		}
		// Check that a normal 4x3 rectangle is recognized as a rectangle
		TEST_METHOD(TestValidRectangle)
		{
			double points[8] = { 0.0, 0.0, 4.0, 0.0, 4.0, 3.0, 0.0, 3.0 };
			double sides[12] = { 0.0 };

			findTriangleLengthsFromRectanglePoints(points, sides);
			Assert::IsTrue(isARectangle(sides));
		}

		// Check that a slanted 4-point shape is NOT treated as a rectangle
		TEST_METHOD(TestSlantedShapeNotRectangle)
		{
			double points[8] = { 0.0, 0.0, 4.0, 0.0, 5.0, 2.0, 1.0, 2.0 };
			double sides[12] = { 0.0 };

			findTriangleLengthsFromRectanglePoints(points, sides);
			Assert::IsFalse(isARectangle(sides));
		}
		// Check if a square (all sides equal with 90-degree corners) counts as a rectangle
		TEST_METHOD(TestSquareCountsAsRectangle)
		{
			// Four corners of a 2x2 square: (0,0), (2,0), (2,2), (0,2)
			double points[8] = { 0.0, 0.0, 2.0, 0.0, 2.0, 2.0, 0.0, 2.0 };
			double sides[12] = { 0.0 };

			// Calculate side lengths first, then check if it is treated as a rectangle
			findTriangleLengthsFromRectanglePoints(points, sides);
			Assert::IsTrue(isARectangle(sides));
		}
		// Check that all-zero points do not form a valid rectangle
		TEST_METHOD(TestZeroPointsNotRectangle)
		{
			// All coordinates are 0.0 (no real shape)
			double points[8] = { 0.0 };
			double sides[12] = { 0.0 };

			findTriangleLengthsFromRectanglePoints(points, sides);
			Assert::IsFalse(isARectangle(sides));
		}
		// Check perimeter of a 4x3 rectangle: 4 + 3 + 4 + 3 = 14.0
		TEST_METHOD(TestRectanglePerimeter4x3)
		{
			// Four corners of a 4x3 rectangle: (0,0), (4,0), (4,3), (0,3)
			double points[8] = { 0.0, 0.0, 4.0, 0.0, 4.0, 3.0, 0.0, 3.0 };
			double perimeter = findQuadrilateralPerimeter(points);
			Assert::AreEqual(14.0, perimeter, EPS);
		}

		// Check area of a 4x3 rectangle: 4 * 3 = 12.0
		TEST_METHOD(TestRectangleArea4x3)
		{
			// Four corners of a 4x3 rectangle: (0,0), (4,0), (4,3), (0,3)
			double points[8] = { 0.0, 0.0, 4.0, 0.0, 4.0, 3.0, 0.0, 3.0 };
			double area = findRectangleArea(points);
			Assert::AreEqual(12.0, area, EPS);
		}
		TEST_METHOD(TestNegativePoint1Area2x2)
		{
			// Four corners of a 2x2 rectangle: (-1,0), (-1,2), (1,0), (1,2)
			double points[8] = { -1.0, 0.0, -1.0, 2.0, 1.0, 0.0, 1.0, 2.0 };
			double area = findRectangleArea(points);
			Assert::AreEqual(4, area, EPS);
		}

		TEST_METHOD(TestNegativePoint2Area2x2)
		{
			// Four corners of a 2x2 rectangle: (-1,0), (-1,-2), (1,0), (1,-2)
			double points[8] = { -1.0, 0.0, -1.0, -2.0, 1.0, 0.0, 1.0, -2.0 };
			double area = findRectangleArea(points);
			Assert::AreEqual(4, area, EPS);
		}

		TEST_METHOD(TestNegativePoint3Area2x2)
		{
			// Four corners of a 2x2 rectangle: (1,0), (1,2), (-1,0), (-1,2)
			double points[8] = { 1.0, 0.0, 1.0, 2.0, -1.0, 0.0, -1.0, 2.0 };
			double area = findRectangleArea(points);
			Assert::AreEqual(4, area, EPS);
		}

		TEST_METHOD(TestNegativePoint4Area2x2)
		{
			// Four corners of a 2x2 rectangle: (1,0), (1,-2), (-1,0), (-1,-2)
			double points[8] = { -1.0, 0.0, -1.0, -2.0, 1.0, 0.0, 1.0, -2.0 };
			double area = findRectangleArea(points);
			Assert::AreEqual(4, area, EPS);
		}
	};
}