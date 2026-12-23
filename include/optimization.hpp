#pragma once
#include "utils.hpp"
#include "layers.hpp"
#include "network.hpp"
#include <iostream>
#include <vector>
#include <tuple>
#include "loss.hpp"


class Optimizers{
    private:
        map<int, layer_blueprint> trained_hidden_layer;//final trained layers
        map<int, layer_blueprint> trained_output_layer;
    public:
        //pair<map<int, layer_blueprint>,map<int, layer_blueprint>> 
        void gradient_descent(vector<vector<double>> X, vector<double> y,vector<tuple<int, int, string>> net_arc,int output_neurons,double learning_rate,int epochs);
        vector<vector<double>> predict(vector<vector<double>> X_test);

};