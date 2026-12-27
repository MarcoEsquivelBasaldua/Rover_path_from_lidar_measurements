#include "utils.hpp"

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