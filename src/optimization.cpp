#include "optimization.hpp"

pair<map<int, layer_blueprint>,map<int, layer_blueprint>> Optimizers::gradient_descent(vector<vector<double>> X, vector<double> y,vector<tuple<int, int, string>> net_arc,int output_neurons,double learning_rate,int epochs){
    Layers lay;
    Network net;
    auto[A,hidden_layer] = lay.build_hidden_layers(net_arc,X);
    auto output_layer = lay.build_output_layer(A,output_neurons);

    for(int i=0;i<epochs;i++){
        auto[updated_hidden_layer,updated_output_layer] =  net.backpropogation(hidden_layer,output_layer,y,learning_rate);
        hidden_layer = updated_hidden_layer;
        output_layer = updated_output_layer;
        A = X;
        for (auto& [layer_idx, data] : hidden_layer) {         
            auto [Z,activation] = net.forwardPropogation(data.weights,data.bias,A);
            data.pre_activation = Z;
            data.post_activation = activation;
            data.previous = A;
            A = activation;
        }
        auto& out = output_layer[0];
        auto[Z,activation] = net.forwardPropogation(out.weights,out.bias,A);
        out.pre_activation = Z;
        output_layer[0].post_activation = Z;
        out.previous = A;
        double loss = cal_loss(y, output_layer[0].post_activation);
        if (i % 100 == 0) {
            cout << "Epoch: " <<i<< " Loss: " << loss << endl;    
        }
    }
    return {hidden_layer,output_layer};
};