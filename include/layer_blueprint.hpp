#pragma once
#include <vector>
#include "utils.hpp"
using namespace std;

struct layer_blueprint {
    vector<vector<double>> weights;
    vector<double> bias;
    vector<vector<double>> pre_activation;
    vector<vector<double>> post_activation;
    vector<vector<double>> previous;
};