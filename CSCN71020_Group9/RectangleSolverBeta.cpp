#include <stdio.h>
#include <math.h>




int main()
{
	//example points to test
	int points[4][2] =
	{
		{ 0, 0 },
		{ 0, 2 },
		{ 2, 2 },
		{ 2, 0 }

	};

	//place holder values
	double sum1 = 0;
	double Quadrilateral1[4];
	double sum2 = 0;
	double Quadrilateral2[4];
	double sum3 = 0;
	double Quadrilateral3[4];



	//finds area of quadrilateral 1
	for (int i = 0; i < 4;i++)
	{
		int nextPoint = (i + 1) % 4;
		int x1, x2, y1, y2;

		x1 = points[i][0];
		y1 = points[i][1];

		x2 = points[nextPoint][0];
		y2 = points[nextPoint][1];

		Quadrilateral1[i] = sqrt((pow((x2 - x1), 2) + pow((y2 - y1), 2)));
		sum1 += Quadrilateral1[i];
	}


	//finds area of quadrilateral 2
	for (int i = 0; i < 4;i++)
	{
		int order[] = { 0, 1, 3, 2, 0 };

		int currentPoint = order[i]; // 0 > 1 > 3 > 0
		int nextPoint = order[i + 1]; // 1 > 3 > 0 > 0
		int x1, x2, y1, y2;

		x1 = points[currentPoint][0];
		y1 = points[currentPoint][1];
		printf("\n%d %d", x1, y1);
		x2 = points[nextPoint][0];
		y2 = points[nextPoint][1];
		printf("\n%d %d", x2, y2);
		Quadrilateral2[i] = sqrt((pow((x2 - x1), 2) + pow((y2 - y1), 2)));
		printf("\n%.2lf\n", Quadrilateral2[i]);
		sum2 += Quadrilateral2[i];
		printf("\n%.2lf\n", sum2);
	}


	//finds area of quadrilateral 3
	for (int i = 0; i < 4;i++)
	{
		int order[] = { 0, 2, 1, 3, 0 };

		int currentPoint = order[i]; // 0 > 1 > 3 > 0
		int nextPoint = order[i + 1]; // 1 > 3 > 0 > 0
		int x1, x2, y1, y2;

		x1 = points[currentPoint][0];
		y1 = points[currentPoint][1];

		x2 = points[nextPoint][0];
		y2 = points[nextPoint][1];

		Quadrilateral3[i] = sqrt((pow((x2 - x1), 2) + pow((y2 - y1), 2)));
		sum3 += Quadrilateral3[i];
	}

	printf("\n Q1 = %.2lf \n Q2 = %.2lf \n Q3 = %.2lf", sum1, sum2, sum3);

	//the smallest of 3 perimeters = the shape that doesnt make an intersection

	if (sum1 > sum2)
	{
		sum1 = sum2;
	} 

	if (sum1 > sum3)
	{
		sum1 = sum3;
	}

	printf("\nPerimeter of a simple quadrilater is %d", sum1);

}



