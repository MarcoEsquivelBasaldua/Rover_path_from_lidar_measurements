#include "utils/utils.hpp"
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char* argv[])
{
    string                               filename = "../data/scanHistory.txt";
    double                               maxDistanceThreshold = 8.0; // Maximum distance threshold in meters
    vector<vector<double>>               rawData;
    vector<vector<pair<double, double>>> cartesianPoints;

    // Load scan data from file
    if (loadData(rawData, filename) == -1)
    {
        cerr << "Error: Failed to load scan data." << endl;
        return -1;
    }

    // Filter scan data and transform into cartesian coordinates
    getCartesianCoordinates(rawData, cartesianPoints, maxDistanceThreshold);

    // Save Cartesian points in CSV file
    if (saveCartesianPoints(cartesianPoints, "../results/cartesian_points.csv") == -1)
    {
        cerr << "Error: Failed to save Cartesian points." << endl;
        return -1;
    }

    return 0;
}   