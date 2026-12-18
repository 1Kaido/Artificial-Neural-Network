#pragma once
#include <vector>
#include <map>
#include <tuple>
#include <string>
#include <utility>

#include "matrix.hpp"
#include "utils.hpp"
#include "init.hpp"
#include "network.hpp"
#include "layer_blueprint.hpp"

using namespace std;

class Layers{
    public:
        pair<vector<vector<double>>, map<int, layer_blueprint>> build_hidden_layers(vector<tuple<int, int, string>> net_arc,vector<vector<double>> X);
        map<int, layer_blueprint> build_output_layer(vector<vector<double>> A_,int neurons);
};

