#include "utils.hpp"

/**
 * @brief Convert polar coordinates (ranges and angles) to Cartesian coordinates (x, y).
 *
 * This function takes vectors of ranges and angles in polar coordinates and converts them to Cartesian coordinates.
 * The resulting Cartesian points are stored in the provided vector of pairs.
 *
 * @param ranges A reference to a vector containing the range measurements in meters.
 * @param angles A reference to a vector containing the angle measurements in radians.
 * @param cartesianPoints A reference to a vector of pairs where the converted Cartesian points will be stored.
 */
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
