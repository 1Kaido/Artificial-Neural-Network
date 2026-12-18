#include "network.hpp"
pair <vector<vector<double>>,vector<vector<double>>> Network::forwardPropogation(vector<vector<double>> W, vector<double> B, vector<vector<double>> X){
    
    vector<int> w_shape = mat.shape(W);
    vector<int> x_shape = mat.shape(X);
    vector<vector<double>> weights_transpose = mat.transpose(W);
    vector<int> t_weights_shape = mat.shape(weights_transpose);
    vector<vector<double>> Z = mat.operationMatrix((mat.dotProductMatrix(X,weights_transpose)),B,"addition");
    vector<int> shape_z = mat.shape(Z);
    vector<vector<double>> A = reLU(Z); // not a class
    return {Z,A};
}

pair <map<int,layer_blueprint>,map<int,layer_blueprint>> Network::backpropogation(map<int,layer_blueprint>& hidden_layer,map<int,layer_blueprint>& output_layer,vector<double> y,double learning_rate){
    vector<vector<double>> y_pred = output_layer[0].pre_activation;
    vector<vector<double>> dz = mse_loss(y,y_pred); //loss
    double m = 1.0 / y.size();
    vector<vector<double>> dw = mat.dotProductMatrix(mat.transpose(dz),output_layer[0].previous);
    double db = 0.0;
    for (const auto& row : dz) {
        db += row[0];
    }
    vector<vector<double>> dw_out = output_layer[0].weights;
    output_layer[0].weights = mat.operationMatrix(output_layer[0].weights,mat.scalerDotProduct(learning_rate,dw),"subtraction");
    output_layer[0].bias[0] -= learning_rate*db;
    
    //hidden layer 
    for (auto it = hidden_layer.rbegin();it != hidden_layer.rend(); ++it){
        int layer_idx = it->first;
        auto& data = it->second;
        auto old_weights = data.weights;
        vector<vector<double>> dA = mat.dotProductMatrix(dz,dw_out);
        vector<vector<double>> dZ = mat.operationMatrix(dA,reLU_derivative(data.pre_activation),"multiply");//thiss will be a element vise multiply ohhhh
        vector<vector<double>> dW = mat.dotProductMatrix(mat.transpose(dZ),data.previous);
        vector<double> dB(dZ[0].size(), 0.0);
        for (size_t j = 0; j < dZ[0].size(); j++) {
            for (size_t i = 0; i < dZ.size(); i++) {
                dB[j] += dZ[i][j];
            }
        }
        
        data.weights = mat.operationMatrix(data.weights,mat.scalerDotProduct(learning_rate,dW),"subtraction");
        data.bias = mat.operationMatrix(data.bias,mat.scalerDotProduct(learning_rate, dB),"subtraction");
        dw_out = old_weights;
        dz = dZ;
    }
    return {hidden_layer,output_layer};
}
        
