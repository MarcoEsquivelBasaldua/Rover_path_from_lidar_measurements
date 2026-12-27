#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <math.h>

using namespace std;

int8_t loadData(vector<vector<double>>& data, const string& filename);

void filterRawData(const vector<vector<double>>& rawData, vector<vector<double>>& filteredData, double threshold);