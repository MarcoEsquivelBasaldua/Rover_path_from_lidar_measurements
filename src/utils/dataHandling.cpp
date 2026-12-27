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
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return -1;
    }

    // Read data from the file line by line
    string line;
    while (getline(file, line)) {
        istringstream  row(line);
        vector<double> scan;
        double         value;

        while (row >> value) {
            
            scan.push_back(value);
        }

        if (!scan.empty()) {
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
 * @brief Filter raw scan data based on a distance threshold.
 *
 * This function filters the raw scan data by removing measurements that exceed the specified distance threshold.
 * The filtered data is stored in the provided 2D vector.
 *
 * @param rawData A reference to the 2D vector containing the raw scan data.
 * @param filteredData A reference to a 2D vector where the filtered scan data will be stored.
 * @param threshold The maximum distance threshold in meters. Measurements exceeding this value will be removed.
 */
void filterRawData(const vector<vector<double>>& rawData, vector<vector<double>>& filteredData, double threshold)
{
    double thresholdMilimeters = threshold * 1000.0; // Convert threshold from millimeters to meters
    double valueMeters;

    // Clear the output vector
    filteredData.clear();

    // Filter the raw data based on the threshold
    for (const auto& scan : rawData)
    {
        vector<double> filteredScan;

        for (const auto& value : scan)
        {
            if (value <= thresholdMilimeters)
            {
                valueMeters = value / 1000.0; // Convert value from millimeters to meters
                filteredScan.push_back(valueMeters);
            }
        }
        if (!filteredScan.empty())
        {
            filteredData.push_back(std::move(filteredScan));
        }
    }

    // Print information about the filtering process
    cout << "Filtering completed successfully." << endl;
    cout << "----------------------------------------" << endl;
    cout << "Filtered " << filteredData.size() << " scans from raw data." << endl;
    cout << "----------------------------------------" << endl;
}

