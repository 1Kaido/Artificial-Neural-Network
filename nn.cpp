#include<iostream>
using namespace std;
#include <vector>
#include <random>
#include <tuple>
#include <string>
#include <map>
#include <stdexcept>

double randn(){
	//double randn_ =  ((double)(rand() % 100000000) + 1) / 100000001;
	static mt19937 gen(random_device{}());
    static normal_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}

//vector<vector<double>> 

void init(int input_neurons,int neurons){
	vector<vector<double>> weights(neurons,vector<double>(input_neurons,0.0));
    vector<double> bias(neurons,0);
    //vector<int> bias(0, neurons);
    for(int i=0;i<neurons;i++){
    	//vector <vector<double>> raw_weights;
    	for(int j=0;j<neurons;j++){		
    		weights[i][j] = randn();
    	}
    	bias[i] = randn();
    }
    
    for(int i=0;i<neurons;i++){
    	for(int j=0;j<input_neurons;j++){
    		cout << weights[i][j]<<",";
    	}
    	cout << " " << endl;
    }
    /*
    vector<vector<double>> w_b = {
	        weights, bias
    };*/
    //return w_b;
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
	vector <vector<double>> bias;
	vector <vector<double>> activation;
	vector <vector<double>> previous;
};

//vector<vector<double>> 

void build_hidden_layers(vector<tuple<int, int, string>> net_arc){
	map<int, Layers> net;
	for (auto [layer, neurons, activation] : net_arc) {
	    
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
    
	build_hidden_layers(net_arc);
    init(2,3);
    return 0;
}
