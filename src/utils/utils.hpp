#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <math.h>
#include <ranges>

using namespace std;

int8_t loadData(vector<vector<double>>& data, const string& filename);

void getCartesianCoordinates(const vector<vector<double>>& rawData, vector<vector<pair<double, double>>>& cartesianData, double threshold);