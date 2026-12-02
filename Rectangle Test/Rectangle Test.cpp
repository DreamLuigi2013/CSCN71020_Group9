#include "pch.h"
#include "CppUnitTest.h"
#include <cmath>
#include <cstdio>

extern "C" {
#include "rectangleSolver.h"
#include "rectangle.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PolygonCheckerTests
{
	static const double EPS = 1e-4;

	TEST_CLASS(FourPointsFeatureTests)
	{
	public:

		// Make sure functions safely return null or false if given a missing/null pointer
		TEST_METHOD(FourPoints_NullPointers_HandledSafely)
		{
			double points[8] = { 0.0 };
			double sides[12] = { 0.0 };
			double angles[3] = { 0.0 };

			Assert::IsNull(pointsCoordinates(nullptr));
			Assert::IsNull(findTriangleLengthsFromRectanglePoints(nullptr, sides));
			Assert::IsNull(findTriangleLengthsFromRectanglePoints(points, nullptr));
			Assert::IsNull(findRectangleTriangleAngles(0.0, 1.0, 1.0, angles));
			Assert::IsNull(findRectangleTriangleAngles(1.0, 0.0, 1.0, angles));
			Assert::IsFalse(isARectangle(nullptr));
		}

		// Feed fake typed input (including a bad entry first) and check that all 4 points save properly
		TEST_METHOD(FourPoints_InputReading_RecoversFromInvalidInputAndStoresFourPoints)
		{
			const char* tempFile = "four_points_input_test.txt";
			FILE* fp = nullptr;
			fopen_s(&fp, tempFile, "w");
			Assert::IsNotNull(fp);

			fputs("abc\n0\n0\n4\n0\n4\n3\n0\n3\n", fp);
			fclose(fp);

			FILE* oldStdin = nullptr;
			freopen_s(&oldStdin, tempFile, "r", stdin);

			double points[8] = { 0.0 };
			double* result = pointsCoordinates(points);

			FILE* restoredStdin = nullptr;
			freopen_s(&restoredStdin, "CONIN$", "r", stdin);
			std::remove(tempFile);

			Assert::IsNotNull(result);
			Assert::IsTrue(points == result);
			double expected[8] = { 0.0, 0.0, 4.0, 0.0, 4.0, 3.0, 0.0, 3.0 };
			for (int i = 0; i < 8; i++)
			{
				Assert::AreEqual(expected[i], points[i], EPS);
			}
		}

		// Check that a 4x3 rectangle gives side lengths 4, 3, and 5 for the first triangle
		TEST_METHOD(FourPoints_SideLengths_Computes345TriangleSides)
		{
			double points[8] = {
				0.0, 0.0,
				4.0, 0.0,
				4.0, 3.0,
				0.0, 3.0
			};
			double sides[12] = { 0.0 };

			double* result = findTriangleLengthsFromRectanglePoints(points, sides);
			Assert::IsNotNull(result);

			Assert::AreEqual(4.0, sides[0], EPS);
			Assert::AreEqual(3.0, sides[1], EPS);
			Assert::AreEqual(5.0, sides[2], EPS);
		}

		// Check that the angles add up to 180, find a 90-degree corner, and convert angles cleanly
		TEST_METHOD(FourPoints_AnglesAndConversion_FindsRightAngleAndSumsTo180)
		{
			double s1 = 4.0;
			double s2 = 3.0;
			double s3 = 5.0;
			double anglesArr[3] = { 0.0 };
			double* result = findRectangleTriangleAngles(s1, s2, s3, anglesArr);
			Assert::IsNotNull(result);
			Assert::AreEqual(180.0, anglesArr[0] + anglesArr[1] + anglesArr[2], EPS);

			bool foundRightAngle =
				(std::fabs(anglesArr[0] - 90.0) < 1e-2) ||
				(std::fabs(anglesArr[1] - 90.0) < 1e-2) ||
				(std::fabs(anglesArr[2] - 90.0) < 1e-2);

			Assert::IsTrue(foundRightAngle);
			Assert::AreEqual(90.0, convertToDegreesRect(convertToRadiansRect(90.0)), EPS);
		}

		// Check that a real rectangle returns true and a slanted 4-point shape returns false
		TEST_METHOD(FourPoints_IsARectangle_ValidRectangleVsNonRectangle)
		{
			double rectPoints[8] = {
				0.0, 0.0,
				4.0, 0.0,
				4.0, 3.0,
				0.0, 3.0
			};
			double rectSides[12] = { 0.0 };
			findTriangleLengthsFromRectanglePoints(rectPoints, rectSides);
			Assert::IsTrue(isARectangle(rectSides));

			double nonRectPoints[8] = {
				0.0, 0.0,
				4.0, 0.0,
				5.0, 2.0,
				1.0, 2.0
			};
			double nonRectSides[12] = { 0.0 };
			findTriangleLengthsFromRectanglePoints(nonRectPoints, nonRectSides);
			Assert::IsFalse(isARectangle(nonRectSides));
		}
	};
}