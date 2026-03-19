#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>
using namespace std;

static random_device rd;                                                          // Global random generator and distribution
static mt19937 gen(rd());
static uniform_int_distribution<int> dist(0, 8);

int randomSteps(void)
{
    return dist(gen);
}

void moveDrunkard(int& x, int& y)                                                   // Move the drunkard in one of the 8 directions or stand still
{
    int step = randomSteps();

    switch (step)
    {
	case 0: x++; break;                                                             // right                              
    case 1: x--; break;                                                             // left
    case 2: y++; break;                                                             // up
    case 3: y--; break;                                                             // down
    case 4: x++; y++; break;                                                        // up-right
    case 5: x++; y--; break;                                                        // down-right
    case 6: x--; y++; break;                                                        // up-left
    case 7: x--; y--; break;                                                        // down-left
    case 8: break;                                                                  // stand still
    }
}

double finalDistance(int x, int y)                                                  // Calculate the distance from the origin using the Pythagorean theorem
{
    return sqrt(static_cast<double>(x * x + y * y));
}

int main()
{
	const int NUM_DRUNKARDS = 10000;                                                
    int minutes;

    cout << "Enter number of minutes for each drunkard to stagger: ";
    cin >> minutes;

    int totalSteps = minutes * 60;

	double averageStepLength = (4.0 * 1.0 + 4.0 * sqrt(2.0) + 0.0) / 9.0;           // Average step length considering 8 directions and standing still
	double expectedDistance = sqrt(totalSteps * averageStepLength);                 // Expected distance from the origin after a certain number of steps based on the random walk theory

    double totalDistance = 0.0;

	for (int i = 0; i < NUM_DRUNKARDS; i++)                                         // Simulate the random walk for each drunkard
    {
        int x = 0;
        int y = 0;

		for (int j = 0; j < totalSteps; j++)                                        // Move the drunkard for the total number of steps
        {
            moveDrunkard(x, y);
        }

		totalDistance += finalDistance(x, y);                                       // Accumulate the distance from the origin for each drunkard
    }

	double averageDistance = totalDistance / NUM_DRUNKARDS;                         // Calculate the average distance from the origin for all drunkards

    cout << fixed << setprecision(4);
    cout << "Expected distance: " << expectedDistance << endl;
    cout << "Average distance: " << averageDistance << endl;

    return 0;
}