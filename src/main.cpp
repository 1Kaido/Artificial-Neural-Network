
using namespace std;
#include <vector>
#include <random>
#include <tuple>
#include <string>
#include <map>
#include <stdexcept>
#include <cmath>
#include <utility> // for structure blinding(reture data in pairs)
#include <numeric>

#include "optimization.hpp"
int main(){
    vector<vector<double>> X = {
    {-1.5, -1.5, -1.5},
    {-1.3, -1.3, -1.3},
    {-1.1, -1.1, -1.1},
    {-0.9, -0.9, -0.9},
    {-0.7, -0.7, -0.7},
    {-0.5, -0.5, -0.5},
    {-0.3, -0.3, -0.3},
    {-0.1, -0.1, -0.1},
    { 0.1,  0.1,  0.1},
    { 0.3,  0.3,  0.3},
    { 0.5,  0.5,  0.5},
    { 0.7,  0.7,  0.7},
    { 0.9,  0.9,  0.9},
    { 1.1,  1.1,  1.1},
    { 1.3,  1.3,  1.3}
};

vector<double> y = {
    -3.0, -2.6, -2.2, -1.8, -1.4,
    -1.0, -0.6, -0.2,  0.2,  0.6,
     1.0,  1.4,  1.8,  2.2,  2.6
};

    vector<tuple<int, int, string>> net_arc = {
    {1, 8, "relu"},
    {2, 8, "relu"}
};

Optimizers obj;
obj.gradient_descent(X, y, net_arc, 1, 0.001,2000);
    return 0;
}