#include "layers.hpp"

pair<vector<vector<double>>, map<int, layer_blueprint>> Layers::build_hidden_layers(vector<tuple<int, int, string>> net_arc,vector<vector<double>> X){
    Network net;
    map<int, layer_blueprint> layer;
    for (auto [layer_idx, neurons, activation] : net_arc) {
        vector<int> x_shape = mat.shape(X);
        auto [weights, bias] = init(x_shape[1], neurons);
        auto [Z, A] = net.forwardPropogation(weights, bias, X);
        layer[layer_idx].weights = weights;
        layer[layer_idx].bias = bias;
        layer[layer_idx].pre_activation = Z;
        layer[layer_idx].post_activation = A;
        layer[layer_idx].previous = X;

        X = A;
    }

    return {X, layer};
}

map<int, layer_blueprint> Layers::build_output_layer(vector<vector<double>> A_, int neurons) {
    map<int, layer_blueprint> output_layer;
    Network net;
    vector<int> a_shape = mat.shape(A_);
    auto [weights, bias] = init(a_shape[1], neurons);
    auto [Z, A] = net.forwardPropogation(weights, bias, A_);
    output_layer[0].weights = weights;
    output_layer[0].bias = bias;
    output_layer[0].pre_activation = Z;
    output_layer[0].post_activation = A;
    output_layer[0].previous = A_;
    return output_layer;
}