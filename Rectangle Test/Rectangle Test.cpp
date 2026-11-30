#include "pch.h"
#include "CppUnitTest.h"

extern "C" {
#include "..\CSCN71020_Group9/rectangleSolver.h"
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TestTriangleFunction
{
    TEST_CLASS(RectangleSolverTests)
    {
    public:
        TEST_METHOD(TestIsARectangleValidPoints)
        {
            // Four points forming a valid rectangle should return true
            double sides[12] = {
                3.0, 4.0, 5.0,
                3.0, 4.0, 5.0, 
                3.0, 4.0, 5.0, 
                3.0, 4.0, 5.0
            };
            bool result = isARectangle(sides);
            Assert::IsTrue(result);
        }

        TEST_METHOD(TestIsARectangleInvalidSides)
        {
            // Non-right side lengths should not be treated as a rectangle
            double sides[12] = {
                2.0, 3.0, 4.0,
                2.0, 3.0, 4.0,
                2.0, 3.0, 4.0,
                2.0, 3.0, 4.0
            };

            bool result = isARectangle(sides);
            Assert::IsFalse(result);
        }

        TEST_METHOD(TestIsARectangleZeroInput)
        {
            // Zero side lengths should return false
            double sides[12] = {
                0.0, 0.0, 0.0,
                0.0, 0.0, 0.0,
                0.0, 0.0, 0.0,
                0.0, 0.0, 0.0,
            };

            bool result = isARectangle(sides);
            Assert::IsFalse(result);
        }
    };
}