#include "init.hpp"
#include "utils.hpp"
#include <cmath>
#include <vector>

pair<vector<vector<double>>, vector<double>>init(int input_neurons, int neurons) {
    vector<vector<double>> weights(neurons,vector<double>(input_neurons, 0.0));
    vector<double> bias(neurons, 0.0);
    double stddev = sqrt(2.0 / input_neurons);
    for (int i = 0; i < neurons; i++) {
        for (int j = 0; j < input_neurons; j++) {
            weights[i][j] = randn(stddev);
        }
        bias[i] = 0.0;
    }
    return {weights, bias};
}