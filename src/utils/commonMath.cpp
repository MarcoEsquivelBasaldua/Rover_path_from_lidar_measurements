#include "utils.hpp"

void polar2Cartesian(const vector<double>& ranges, const vector<double>& angles, vector<pair<double, double>>& cartesianPoints)
{
    // Clear the output vector
    cartesianPoints.clear();

    // Check if the input vectors have the same size
    if (ranges.size() != angles.size()) {
        cerr << "Error: Ranges and angles vectors must have the same size." << endl;
        return;
    }

    // Convert polar coordinates to Cartesian coordinates
    for (size_t i = 0; i < ranges.size(); ++i) {
        double x = ranges[i] * cos(angles[i]);
        double y = ranges[i] * sin(angles[i]);
        cartesianPoints.emplace_back(x, y);
    }
}