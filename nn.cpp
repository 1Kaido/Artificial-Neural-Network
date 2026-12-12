#include<iostream>
using namespace std;
#include <vector>
#include <random>
#include <tuple>
#include <string>
#include <map>
#include <stdexcept>
#include <cmath>
#include <utility> // for structure blinding(reture data in pairs)
#include <numeric>
//#include "matrix.h"
double dotProduct(const vector<double>& v1 ,const vector<double>& v2); 
double randn(){
    //double randn_ =  ((double)(rand() % 100000000) + 1) / 100000001;
    static mt19937 gen(random_device{}());
    static normal_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}

template <typename T>
vector<int> shape(vector<vector<T>> X){
    int rows = X.size();
    int cols = X.empty() ? 0 : X[0].size();
    return {rows,cols};
}

//funtion overloaded
void print(vector<vector<double>> weights){
    vector<int> shape_ = shape(weights);
    
    for(int i=0;i<shape_[0];i++){
        for(int j=0;j<shape_[1];j++){
            cout << weights[i][j]<<",";
        }
        cout << " " << endl;
    }
}

void print(vector<double> weights){
    
    for(int i=0;i<weights.size();i++){
        cout << weights[i]<<",";
        }
        cout << " " << endl;
    
}
vector<vector<double>> reLU(vector<vector<double>> Z){
    cout<<"reLU working"<<endl;
    vector<int> z_shape = shape(Z);
    for(int i=0;i<z_shape[0];i++){
        for(int j=0;j<z_shape[1];j++){
            if(Z[i][j] < 0.0){
                Z[i][j] = 0.0;
            }
        }
    }
    return Z;
}

vector<vector<double>> reLU_derivative(vector<vector<double>> Z){
    cout<<"reLU derivative working"<<endl;
    vector<int> z_shape = shape(Z);
    for(int i=0;i<z_shape[0];i++){
        for(int j=0;j<z_shape[1];j++){
            if(Z[i][j] <= 0.0){
                Z[i][j] = 0.0;
            }else{Z[i][j]=1.0;} //im noob i was doing == instead of = 
        }
    }
    return Z;
}

pair<vector<vector<double>>, vector<double>> init(int input_neurons,int neurons){
    vector<vector<double>> weights(neurons,vector<double>(input_neurons,0.0));
    vector<double> bias(neurons,0);
   
    for(int i=0;i<neurons;i++){
        for(int j=0;j<input_neurons;j++){       
            weights[i][j] = randn();
        }
        bias[i] = randn();
    }
   
    return {weights,bias};
}



vector<vector<double>> transpose(vector<vector<double>> X){
    vector<int> x_shape = shape(X);
    vector<vector<double>> transpose(x_shape[1],vector<double>(x_shape[0],0.0));
    vector<int> t_shape = shape(transpose);

    //cout<<endl;
    //print(x_shape[1],x_shape[0],X);
    //cout<< "trasnpose shape: "<<t_shape[0]<<","<<t_shape[1]<<endl;
    for(int rows=0;rows<t_shape[1];rows++){
            //transpose[0][rows] = X[rows][0];
        for(int cols=0;cols<t_shape[0];cols++){
            transpose[cols][rows] = X[rows][cols];
        }
    }
    ///cout<<"Matrix transposed!" <<endl;
    //print(transpose);
    return transpose;
}

vector<vector<double>> dotProductMatrix(vector<vector<double>> m1 ,vector<vector<double>> m2){
    cout<<"Inside dotproduct funtion"<<endl;
    vector<int> m1_shape = shape(m1);
    vector<int> m2_shape = shape(m2);
    cout<<"Matrix 1 shape: "<<m1_shape[0]<<","<<m1_shape[1]<<endl;
    cout<<"Matrix 2 shape: "<<m2_shape[0]<<","<<m2_shape[1]<<endl;

    if (m1_shape[1] != m2_shape[0]) {
        throw invalid_argument("Matrix dimensions do not match!");
    }
    
    vector<vector<double>> productMatrix(m1_shape[0],vector<double>(m2_shape[1],0.0));
    //now its time to dot them
    for(int i=0;i<m1_shape[0];i++){     
        for(int j=0;j<m2_shape[1];j++){//common
            double sum = 0;
            //cout<<"Matrix1: "<<m1[i][j]<<endl;
            for(int k=0;k<m1_shape[1];k++){
            //  result = m1[i][j] * m2[k][j];
                //cout<<"Matrix1: "<<m1[i][j]<<endl;
                //cout<<"Matrix2: "<<m2[k][j]<<endl;
                //cout<<"Multiple: "<<m1[i][j]*m2[k][j]<<endl;
                sum += m1[i][k]*m2[k][j];
                //cout<<endl;
                //productMatrix[i][k] = sum;
                }
            
                productMatrix[i][j] = sum;              
            }
        }
        //cout<<"Matrix dot product done!" <<endl;
        //print(productMatrix);
        cout<<endl;
        return productMatrix;
}

vector<vector<double>> scalerDotProduct(double a,vector<vector<double>> matrix){
    vector<int> m_shape = shape(matrix);
    for(int i=0;i<m_shape[0];i++){
        for(int j=0;j<m_shape[1];j++){
            matrix[i][j] *= a;
        }
    }
    return matrix;
}

vector<double> scalerDotProduct(double a,vector<double> matrix){
    for(size_t i=0;i<matrix.size();i++){
        matrix[i] = matrix[i]*a;
    }
    return matrix;
}
//Addition and subtraction of Matrix
//overloaded function of opeartion matrix
//matrix 1 is ND and matrix 2 is ND
vector<vector<double>> operationMatrix(vector<vector<double>> m1, vector<vector<double>> m2,string operation){
    cout<<"Opration Matrix ND"<<endl;
    cout<<"Matrix 1: "<<endl;
    print(m1);
    cout<<"Matrix 2: "<<endl;
    print(m2);
    vector<int> m1_shape = shape(m1);//cuz both must have same shape
    vector<vector<double>> finalMatrix(m1_shape[0],vector<double>(m1_shape[1],0.0));
        
    for(int i=0;i<m1_shape[0];i++){
        for(int j=0;j<m1_shape[1];j++){
            if(operation == "addition"){
                finalMatrix[i][j] = m1[i][j] + m2[i][j];
            }else if(operation == "subtraction"){
                finalMatrix[i][j] = m1[i][j] - m2[i][j];
            }else if(operation == "multiply"){
                cout<<"multiply"<<endl;
                finalMatrix[i][j] = m1[i][j] * m2[i][j];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
        }
    }

    //cout<<"Matrix Opration done!" <<endl;
    //print(finalMatrix);
    //cout<<endl;
    return finalMatrix;
}
//overloaded function of opeartion matrix
//matrix 1 is ND and matrix 2 is 1D
vector<vector<double>> operationMatrix(vector<vector<double>> m1,vector<double> m2,string operation){
    cout<<operation<<" Opration Matrix 2D and 1D..."<<endl;
    vector<int> m1_shape = shape(m1);//cuz both must have same shape
    cout<<"operation matrix 2D and 1D M1 shape: "<<m1_shape[0]<<","<<m1_shape[1]<<endl;

    vector<vector<double>> finalMatrix(m1_shape[0],vector<double>(m1_shape[1],0.0));
    cout << "Operation received: [" << operation << "]" << endl;
    for(int i=0;i<m1_shape[0];i++){
            for(int j=0;j<m1_shape[1];j++){
                if(operation == "addition"){
                    finalMatrix[i][j] = m1[i][j] + m2[j];
            }else if(operation == "subtraction"){
                    cout<<"sub"<<endl;
                    finalMatrix[i][j] = m1[i][j] - m2[j];
            }else if(operation == "multiply"){
                cout<<"multiply"<<endl;
                finalMatrix[i][j] = m1[i][j] * m2[j];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
        }
    }
    //cout<<"Matrix Opration done! ND and 1D " <<endl;
    //print(finalMatrix);
    //cout<<endl;
    return finalMatrix;
}

//overloaded function of opeartion matrix
//matrix 1 is 1D and matrix 2 is 1D
vector<double> operationMatrix(vector<double> m1, vector<double> m2,string operation){
    cout<<"Opration Matrix 1D and 1D"<<endl;
    vector<double> finalMatrix(m1.size(),0.0);
    cout<<"MATRIX OPERATION 1D and 1D " <<m1.size()<<","<<m2.size()<<endl;
    print(m1);
    print(m2);
    for(size_t i=0;i<m1.size();i++){  
            if(operation == "addition"){
                finalMatrix[i] = m1[i] + m2[i];
            }else if(operation == "subtraction"){
                finalMatrix[i] = m1[i] - m2[i];
            }else if(operation == "multiply"){
                cout<<"multiply"<<endl;
                finalMatrix[i] = m1[i] * m2[i];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
    }

    cout<<"Matrix Opration done! 1D and 1D" <<endl;
    //print(finalMatrix);
    //cout<<endl;
    return finalMatrix;
}

pair <vector<vector<double>>,vector<vector<double>>> forwardPropogation(vector<vector<double>> W, vector<double> B, vector<vector<double>> X){
    //cout<<"Forward Pass"<<endl;
    vector<int> w_shape = shape(W);
    //vector<int> b_shape = shape(B);
    vector<int> x_shape = shape(X);
    //cout<< "weights shape: "<<w_shape[0]<<","<<w_shape[1]<<endl;
    //cout<< "bias shape: "<<b_shape[0]<<","<<b_shape[1]<<endl;
    //cout<< "X shape: "<<x_shape[0]<<","<<x_shape[1]<<endl;
    //transpose of W 
    vector<vector<double>> weights_transpose = transpose(W);
    vector<int> t_weights_shape = shape(weights_transpose);
    //cout<<endl;
    //cout<<endl;
    //print(t_weights_shape[1],t_weights_shape[0],weights_transpose);
    //cout<< "transpose weights shape: "<<t_weights_shape[0]<<","<<t_weights_shape[1]<<endl;
    //cout<<endl;
    //cout<<endl;

    // X @ W.T + B
    vector<vector<double>> Z = operationMatrix((dotProductMatrix(X,weights_transpose)),B,"addition");
    vector<int> shape_z = shape(Z);
    //cout<<"Z shape: "<< shape_z[0]<<","<<shape_z[1]<<endl;
    vector<vector<double>> A = reLU(Z);
    return {Z,A};
}

struct Layers{
    vector <vector<double>> weights;
    vector<double> bias;
    vector<vector<double>> pre_activation;
    vector <vector<double>> post_activation;
    vector <vector<double>> previous;

};

 
pair<vector<vector<double>>, map<int, Layers>> build_hidden_layers(vector<tuple<int, int, string>> net_arc, vector<vector<double>> X){
    map<int, Layers> layer;
    for (auto [layer_idx, neurons, activation] : net_arc) {
        vector<int> x_shape = shape(X);
       
        auto [weights, bias] = init(x_shape[1],neurons);
        auto [Z,A] = forwardPropogation(weights,bias,X);

        //store data in a map using struct as a blueprint
        layer[layer_idx].weights = weights;
        layer[layer_idx].bias = bias;
        layer[layer_idx].pre_activation = Z;
        layer[layer_idx].post_activation = A;
        layer[layer_idx].previous = X;
        
        //cout<<"Build layer X shape: "<<x_shape[0]<<","<<x_shape[1]<<endl;
        X = A;
    }

    return {X, layer};
};

//output layer
map<int,Layers> build_output_layer(vector<vector<double>> A_,int neurons){
    map<int,Layers> output_layer;

    vector<int> a_shape = shape(A_);
    //cout<<"A_ matrix shape: "<<a_shape[0]<<","<<a_shape[1]<<endl;
    auto [weights,bias] = init(a_shape[1],neurons);
    auto [Z,A] = forwardPropogation(weights,bias,A_);
    output_layer[0].weights = weights;
    output_layer[0].bias = bias;
    output_layer[0].pre_activation = Z;
    output_layer[0].post_activation = A;
    output_layer[0].previous = A_;

    return output_layer;
}

vector<vector<double>> mse_loss(vector<double> y,vector<vector<double>> y_pred){
    vector<vector<double>> final_matrix(y.size(), vector<double>(1, 0.0));
    for(size_t i=0;i<y.size();i++){
        final_matrix[i][0] = ((2.0/y.size())*(y_pred[i][0] - y[i]));
    }
    return final_matrix;
}

//Backprogation 
void backpropogation(map<int,Layers> hidden_layer,map<int,Layers> output_layer,vector<double> y,double learning_rate){
    print(output_layer[0].weights);
    vector<vector<double>> y_pred = output_layer[0].pre_activation;
    vector<vector<double>> dz = mse_loss(y,y_pred); //loss
    double m = 1/y.size();
    vector<vector<double>> dw = dotProductMatrix(dz,transpose(output_layer[0].post_activation));
    vector<vector<double>> dw_out = output_layer[0].weights;
    cout<<"dw matrix"<<endl;
    print(dw);
    double db = 0.0;
    for (const auto& row : dz) {
        db += row[0];
    }
    //update weights and bias
    //output_layer[0]["weights"] = operationMatrix(output_layer[0]["weights"],scalerDotProduct(learning_rate,dw),"subtraction");
    //output_layer[0]["bias"] = operationMatrix(output_layer[0]["bias"],scalerDotProduct(learning_rate,db),"subtraction");
    //hidden layer 
    for (auto it = hidden_layer.rbegin();it != hidden_layer.rend(); ++it){
        int layer_idx = it->first;
        auto& data = it->second;
        cout<<"Hidden layer: "<< layer_idx<<endl;
        //vector<vector<double>> dA = dotProductMatrix(dz,transpose(dw_out));
        vector<vector<double>> dA = dotProductMatrix(dz,transpose(dw_out));
        
        cout<<endl;
        print(dw_out);
        cout<<"dA"<<endl;
        print(dA);
        cout<<"pre activation"<<endl;
        print(reLU_derivative(data.pre_activation));
        vector<vector<double>> dZ = operationMatrix(dA,reLU_derivative(data.pre_activation),"multiply");//thiss will be a element vise multiply ohhhh
        cout<<endl;
        cout<<"reLU derivative"<<endl;
        print(reLU_derivative(data.pre_activation));
        cout<<"dA"<<endl;
        print(dA);
        vector<vector<double>> dW = dotProductMatrix(transpose(dZ),data.previous);
        vector<double> dB(dZ[0].size(), 0.0);

        for (size_t j = 0; j < dZ[0].size(); j++) {
            for (size_t i = 0; i < dZ.size(); i++) {
                 dB[j] += dZ[i][j];
            }
        }

        //update weights 
        cout<<endl;
        print(data.weights);
        cout<<endl;
        print(dW);
        //data.weights = operationMatrix(data.weights,scalerDotProduct(learning_rate,dW),"subtraction");
        //data.bias = operationMatrix(data.bias,dB,"subtraction");
        //print(data.weights);
        //print(dW);
        dw_out = data.weights;
        dz = dZ;
    }
}


int main(){
    vector <vector<double>> X = {
        {1,0,-5},
        {-2,3,7},
        {2,6,-9}
    };
    vector<double> y = {1,5,2};

    vector<tuple<int, int, string>> net_arc = {
        {1, 3, "relu"},
        {2, 4, "sigmoid"},
        {3, 8,  "sigmoid"},
        {3, 8, "softmax"}
    };
    
    cout<<endl;
    cout<<endl;
    cout<<endl;


    auto [A , hidden_layer] = build_hidden_layers(net_arc, X);
    for (const auto& [layer_idx, data] : hidden_layer){
        cout << "Layer: " << layer_idx << endl;
        cout << "Weights:" << endl;
        print(data.weights);

        cout << "Bias:" << endl;
        print(data.bias);

        cout << "Pre Activation:" << endl;
        print(data.pre_activation);

        cout << "Post Activation:" << endl;
        print(data.post_activation);

        cout<<"Previous"<<endl;
        print(data.previous);
        cout<<endl;
    }
    cout<<endl;
    cout<<endl;
    cout<<endl;
    

    map<int, Layers> output_layer;
    output_layer = build_output_layer(A,1); // one cuz regression 
    cout<<"Output layer"<<endl;
    for (const auto& [layer_idx, data] : output_layer){
        cout << "Layer: " << layer_idx << endl;
        cout << "Weights:" << endl;
        print(data.weights);

        cout << "Bias:" << endl;
        print(data.bias);

        cout << "Pre Activation:" << endl;
        print(data.pre_activation);

        cout << "Post Activation:" << endl;
        print(data.post_activation);

        cout<<"Previous"<<endl;
        print(data.previous);
        cout<<endl;
    }
    
    cout<<"Backpropogation"<<endl;
    backpropogation(hidden_layer,output_layer,y,0.1);
    return 0;
}