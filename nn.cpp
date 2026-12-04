#include<iostream>
using namespace std;
#include <vector>
#include <random>
#include <tuple>
#include <string>
#include <map>
#include <stdexcept>
#include <utility> // for structure blinding(reture data in pairs)

double randn(){
	//double randn_ =  ((double)(rand() % 100000000) + 1) / 100000001;
	static mt19937 gen(random_device{}());
    static normal_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}

void print(int input_neurons,int neurons,vector<vector<double>> weights){
	for(int i=0;i<neurons;i++){
		for(int j=0;j<input_neurons;j++){
	    	cout << weights[i][j]<<",";
    	}
    	cout << " " << endl;
	}
}
template <typename T>
vector<int> shape(vector<vector<T>> X){
	int rows = X.size();
	int cols = X.empty() ? 0 : X[0].size();

	return {rows,cols};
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
	vector<vector<double>> transpose(x_shape[1],vector<double>(x_shape[0],0.0));
	vector<int> t_shape = shape(transpose);

	//cout<<endl;
	//print(t_shape[1],t_shape[0],transpose);
	//cout<< "trasnpose shape: "<<t_shape[0]<<","<<t_shape[1]<<endl;
	for(int rows=0;rows<t_shape[1];rows++){
			//transpose[0][rows] = X[rows][0];
		for(int cols=0;cols<t_shape[0];cols++){
			transpose[cols][rows] = X[rows][cols];
		}
	}
	//cout<<endl;
	//print(t_shape[1],t_shape[0],transpose);
	return transpose;
}


void forwardPropogation(vector<vector<double>> W, vector<double> B, vector<vector<double>> X){

	vector<int> w_shape = shape(W);
	//vector<int> b_shape = shape(B);
	vector<int> x_shape = shape(X);
	cout<< "weights shape: "<<w_shape[0]<<","<<w_shape[1]<<endl;
	//cout<< "bias shape: "<<b_shape[0]<<","<<b_shape[1]<<endl;
	cout<< "X shape: "<<x_shape[0]<<","<<x_shape[1]<<endl;
	//transpose of W 
	vector<vector<double>> weights_tranpose = transpose(W);
	
	//dot product
	
}


double dotProduct(const vector<double>& v1 ,const vector<double>& v2){
	double result = 0;
	for(size_t i=0;i<v1.size();i++){
		result += v1[i]*v2[i];
	}
	return result;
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
		print(x_shape[1],neurons,weights);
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
	    {1,0,5,7,8},
        {2,3,7,9,0},
        {4,5,8,5,9},
        {6,9,0,8,7},
        {9,6,7,3,0},
        {7,9,0,1,1}
    };
	vector<double> bi = {1,4,7};
	//double v = dotProduct(X[0],bi);
	
    vector<tuple<int, int, string>> net_arc = {
    	    {1, 4, "relu"},
    	    {2, 8, "sigmoid"},
    		{3, 2, "softmax"}
    	};
    
	build_hidden_layers(net_arc,X);
    init(2,3);
	transpose(X);
    return 0;
}