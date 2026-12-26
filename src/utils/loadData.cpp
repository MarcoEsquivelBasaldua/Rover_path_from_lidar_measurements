#include "loadData.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>

using namespace std;

int8_t loadData(vector<vector<double>>& data, const string& filename)
{
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return -1;
    }

    cout << "Loading scan data from file: " << filename << endl;

    string line;
    while (getline(file, line)) {
        istringstream row(line);
        vector<double> scan;
        double value;

        while (row >> value) {
            scan.push_back(value);
        }

        if (!scan.empty()) {
            data.push_back(std::move(scan));
        }
    }

    return 0;
}