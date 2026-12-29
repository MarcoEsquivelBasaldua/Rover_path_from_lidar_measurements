#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <math.h>
#include <ranges>
#include <iomanip>

using namespace std;

int8_t loadData(vector<vector<double>>& data, const string& filename);

void getCartesianCoordinates(const vector<vector<double>>& rawData, vector<vector<pair<double, double>>>& cartesianData, double threshold);

int8_t saveCartesianPoints(const vector<vector<pair<double, double>>>& points, const string& filename);
