#include "utils/utils.hpp"
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char* argv[])
{
    string                 filename = "../data/scanHistory.txt";
    vector<vector<double>> rawData;


    // Load scan data from file
    if (loadData(rawData, filename) == -1) {
        cerr << "Error: Failed to load scan data." << endl;
        return -1;
    }

    cout << rawData.size() << " scans loaded from file." << endl;

    

    return 0;
}