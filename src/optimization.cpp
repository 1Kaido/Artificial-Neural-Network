#include "optimization.hpp"

//pair<map<int, layer_blueprint>,map<int, layer_blueprint>> 
void Optimizers::gradient_descent(vector<vector<double>> X, vector<double> y,vector<tuple<int, int, string>> net_arc,int output_neurons,double learning_rate,int epochs){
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

    this->trained_hidden_layer = hidden_layer; 
    this->trained_output_layer = output_layer;
};

vector<vector<double>> Optimizers::predict(vector<vector<double>> X_test){
    Network net;
    //cout<<"predict"<<endl;  
    for (auto& [layer_idx, data] : this->trained_hidden_layer) {
        auto [Z,A] = net.forwardPropogation(data.weights,data.bias,X_test);
        X_test = A;
    }
    //output layer 
    auto [Z,A] = net.forwardPropogation(this->trained_output_layer[0].weights,this->trained_output_layer[0].bias,X_test); 
    return Z; //return Z cuz our forwardPass use relu we dont want it to be applied on output layers
};