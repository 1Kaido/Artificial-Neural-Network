#include<iostream>
using namespace std;
#include <vector>
#include <random>
#include <tuple>
#include <string>
#include <map>
#include <stdexcept>
#include <utility> // for structure blinding(reture data in pairs)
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

void print(vector<vector<double>> weights){
	vector<int> shape_ = shape(weights);
	
	for(int i=0;i<shape_[0];i++){
		for(int j=0;j<shape_[1];j++){
	    	cout << weights[i][j]<<",";
    	}
    	cout << " " << endl;
	}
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

//vector <vector<double>> 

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
	cout<<endl;
	print(transpose);
	return transpose;
}

vector<vector<double>> dotProductMatrix(vector<vector<double>> m1 ,vector<vector<double>> m2){
	
	vector<int> m1_shape = shape(m1);
	vector<int> m2_shape = shape(m2);
	vector<vector<double>> productMatrix(m1_shape[0],vector<double>(m2_shape[1],0.0));
	//now its time to dot them
	for(int i=0;i<m1_shape[0];i++){		
		for(int j=0;j<m2_shape[1];j++){//common
			double sum = 0;
			//cout<<"Matrix1: "<<m1[i][j]<<endl;
			for(int k=0;k<m2_shape[1];k++){
			//	result = m1[i][j] * m2[k][j];
				//cout<<"Matrix1: "<<m1[i][j]<<endl;
				//cout<<"Matrix2: "<<m2[k][j]<<endl;
				//cout<<"Multiple: "<<m1[i][j]*m2[k][j]<<endl;
				sum += m1[i][k]*m2[k][j];
				//cout<<endl;
				//productMatrix[i][k] = sum;
				}
				cout<<"Sum is: "<<sum<<endl;
				productMatrix[i][j] = sum;				
			}
		}
		
		return productMatrix;
}

//Addition of Matrix
vector<vector<double>> operationMatrix(vector<vector<double>> m1, vector<vector<double>> m2,string operation){
	cout<<"Opration Matrix"<<endl;
	vector<int> m1_shape = shape(m1);//cuz both must have same shape
	vector<vector<double>> finalMatrix(m1_shape[0],vector<double>(m1_shape[1],0.0));
		
	for(int i=0;i<m1_shape[0];i++){
		for(int j=0;j<m1_shape[1];j++){
			if(operation == "addition"){
				finalMatrix[i][j] = m1[i][j] + m2[i][j];
			}else if(operation == "subraction"){
				finalMatrix[i][j] = m1[i][j] - m2[i][j];
			}else{cout<<"Invalid Input try addition or subraction"<<endl;}
		}
	}

	print(finalMatrix);
	return finalMatrix;
}


void forwardPropogation(vector<vector<double>> W, vector<double> B, vector<vector<double>> X){
	cout<<"Forward Pass"<<endl;
	vector<int> w_shape = shape(W);
	//vector<int> b_shape = shape(B);
	vector<int> x_shape = shape(X);
	cout<< "weights shape: "<<w_shape[0]<<","<<w_shape[1]<<endl;
	//cout<< "bias shape: "<<b_shape[0]<<","<<b_shape[1]<<endl;
	cout<< "X shape: "<<x_shape[0]<<","<<x_shape[1]<<endl;
	//transpose of W 
	vector<vector<double>> weights_transpose = transpose(W);
	vector<int> t_weights_shape = shape(weights_transpose);
	cout<<endl;
	cout<<endl;
	//print(t_weights_shape[1],t_weights_shape[0],weights_transpose);
	//cout<< "transpose weights shape: "<<t_weights_shape[0]<<","<<t_weights_shape[1]<<endl;
	cout<<endl;
	cout<<endl;

 	// X @ W.T + B
 	vector<vector<double>> Z = operationMatrix((dotProductMatrix(X,weights_transpose)),B,"addition");
	print(Z);
	 	
}

struct Layers{
	vector <vector<double>> weights;
	vector<double> bias;
	vector <vector<double>> post_activation;
	vector <vector<double>> previous;
};

 
void build_hidden_layers(vector<tuple<int, int, string>> net_arc, vector<vector<double>> X){
	map<int, Layers> layer;
	cout<<X.size()<<endl;
	vector<int> x_shape = shape(X);
	for (auto [layer_idx, neurons, activation] : net_arc) {   
		auto [weights, bias] = init(x_shape[1],neurons);
		cout<<" "<<endl;
		cout<<layer_idx<<endl;
		print(weights);
		forwardPropogation(weights,bias,X);
		//store data in a map using struct as a blueprint
		layer[layer_idx].weights = weights;
		layer[layer_idx].bias = bias;

		//layer[layer_idx].post_activation = forwardPropogation()
		layer[layer_idx].previous = X;
	}
}

int main(){
	
	vector <vector<double>> X = {
	    {1,0,5},
        {2,3,7},
        
    };
    vector<vector<double>> W  = {
        {1, 2,  0},
        {0, 1, -1},
       // {2, 0,  1}
    };
   // dotProductMatrix(X,W)
    
	vector<double> bi = {1,4,7};
	//double v = dotProduct(X[0],bi);
	
    vector<tuple<int, int, string>> net_arc = {
    	    {1, 3, "relu"},
    	    {2, 4, "sigmoid"},
    		{3, 3, "softmax"}
    	};
    
	//build_hidden_layers(net_arc,X);
    //init(2,3);
	//transpose(X);


	//dotProductMatrix(X,W);
	additionMatrix(X,W,"subraction");
    return 0;
}
