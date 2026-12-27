#include "utils/utils.hpp"
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char* argv[])
{
    string                 filename = "../data/scanHistory.txt";
    double                 maxDistanceThreshold = 8.0; // Maximum distance threshold in meters
    vector<vector<double>> rawData;
    vector<vector<double>> filteredData;


    // Load scan data from file
    if (loadData(rawData, filename) == -1) {
        cerr << "Error: Failed to load scan data." << endl;
        return -1;
    }

    // Filter scan data
    filterRawData(rawData, filteredData, maxDistanceThreshold);


    

    return 0;
}