#pragma once
#include <vector>
#include <map>
#include <utility>
#include <tuple>
#include "matrix.hpp"
#include "activations.hpp"
#include "derivatives.hpp"
#include "layer_blueprint.hpp"
#include "utils.hpp"
#include "layers.hpp"
#include "loss.hpp"

using namespace std;
class Network {
    public:
        pair<vector<vector<double>>, vector<vector<double>>> forwardPropogation(vector<vector<double>> W,vector<double> B,vector<vector<double>> X);
        pair<map<int, layer_blueprint>, map<int,layer_blueprint>> backpropogation(map<int, layer_blueprint>& hidden_layer,map<int, layer_blueprint>& output_layer,vector<double> y,double learning_rate);
};