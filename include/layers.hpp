#pragma once
#include <vector>
#include <map>
#include <tuple>
#include <string>
#include <utility>
#include "matrix.hpp"
#include "init.hpp"
#include "network.hpp"
#include "utils.hpp"
using namespace std;
#include "layer_blueprint.hpp"

struct layer_blueprint {
    vector<vector<double>> weights;
    vector<double> bias;
    vector<vector<double>> pre_activation;
    vector<vector<double>> post_activation;
    vector<vector<double>> previous;
};

class Layers {
    public:
        pair<vector<vector<double>>, map<int, layer_blueprint>>build_hidden_layers(vector<tuple<int, int, string>> net_arc,vector<vector<double>> X);
        map<int, layer_blueprint> build_output_layer(vector<vector<double>> A_,int neurons);
};

