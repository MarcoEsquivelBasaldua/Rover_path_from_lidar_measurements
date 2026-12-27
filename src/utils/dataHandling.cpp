#include "utils.hpp"

/**
 * @brief Load scan data from a file into a 2D vector.
 *
 * This function reads scan data from the specified file and stores it in the provided 2D vector.
 * Each line in the file represents a scan, and each value in the line represents a measurement.
 *
 * @param data A reference to a 2D vector where the loaded scan data will be stored.
 * @param filename The name of the file containing the scan data.
 * @return int8_t Returns 0 on success, -1 if the file could not be opened.
 */
int8_t loadData(vector<vector<double>>& data, const string& filename)
{
    // Print loading message
    cout << "----------------------------------------" << endl;
    cout << "Loading scan data from file: " << filename << endl;
    cout << "----------------------------------------" << endl;

    // Open the file for reading
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        return -1;
    }

    // Read data from the file line by line
    string line;
    while (getline(file, line))
    {
        istringstream  row(line);
        vector<double> scan;
        double         value;

        while (row >> value)
        {
            
            scan.push_back(value);
        }

        if (!scan.empty())
        {
            data.push_back(std::move(scan));
        }
    }

    // Print information about the loaded data
    cout << "Scan data loading completed successfully." << endl;
    cout << "----------------------------------------" << endl;

    cout << "Loaded " << data.size() << " scans from file." << endl;
    cout << "----------------------------------------" << endl;
    
    return 0;
}

/**
 * @brief Converts the provided ranges into cartesian coordinates
 *
 * This function filters the raw scan data by removing measurements that exceed the specified distance threshold.
 * The filtered converted in meters and passed from polar coordinates assuming distances are aranged in a [-90, 90] range with 0.5 degs steps
 * to cartesian coordinates.
 *
 * @param rawData A reference to the 2D vector containing the raw scan data.
 * @param cartesianData A reference to a 2D vector where the filtered and converted scan data will be stored.
 * @param threshold The maximum distance threshold in meters. Measurements exceeding this value will be removed.
 */
void getCartesianCoordinates(const vector<vector<double>>& rawData, vector<vector<pair<double, double>>>& cartesianData, double threshold)
{
    const size_t   totalAngles = 361;
    double         thresholdMilimeters = threshold * 1000.0; // Convert threshold from millimeters to meters
    double         range;
    double         rangeMeters;
    double         angle;
    double         angleRads;
    u_int16_t      frameCount = 0u;

    vector<double> angles;

    // Clear the output vector
    cartesianData.clear();

    // Vector of angles in the range [-90, 90] with 0.5 steps
    angles.reserve(totalAngles);

    for (size_t i = 0; i < totalAngles; i++)
    {
        angles.push_back(-90.0 + (0.5 * static_cast<double>(i)));
    }
    
    // Filter the raw data based on the threshold
    for (const auto& scan : rawData)
    {
        vector<pair<double, double>> xyScanCoords;

        for (size_t i = 0; i < totalAngles; i++)
        {
            range = scan[i];
            angle = angles[i];

            if (range <= thresholdMilimeters)
            {
                pair<double, double> xyCoords;

                rangeMeters = range / 1000.0;          // Convert value from millimeters to meters
                angleRads   = angle * (M_PI / 180.0);  // Convert degrees to radians

                xyCoords.first  = rangeMeters * cos(angleRads);
                xyCoords.second = rangeMeters * sin(angleRads);

                xyScanCoords.push_back(xyCoords);
            }
        }
        if (!xyScanCoords.empty())
        {
            cout << xyScanCoords.size() << " points saved at frame " << frameCount++ << endl;

            cartesianData.push_back(std::move(xyScanCoords));
        }
        else
        {
            cout << "0 points saved at frame " << frameCount++ << endl;
        }
    }

    // Print information about the conversion process
    cout << "----------------------------------------" << endl;
    cout << "Conversion to Cartesian coordinates completed successfully." << endl;
    cout << "----------------------------------------" << endl;
    cout << "Converted " << cartesianData.size() << " scans to Cartesian coordinates." << endl;
    cout << "----------------------------------------" << endl;
}

/**
 * @brief Saves the filtered cartesian coordinates 
 *
 * This function saves the passed cartesian coordinates into a CSV file
 *
 * @param points A reference to the cartesian coordinates stored in memory.
 * @param filename Output file name.
 */
int8_t saveCartesianPoints(const vector<vector<pair<double, double>>>& points, const string& filename)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        return -1;
    }

    file << "scan,x,y\n";
    file << setprecision(17);

    for (size_t scanIndex = 0; scanIndex < points.size(); ++scanIndex)
    {
        for (const auto& point : points[scanIndex])
        {
            file << scanIndex << ','
                 << point.first << ','
                 << point.second << '\n';
        }
    }

    return file ? 0 : -1;
}
