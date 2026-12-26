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