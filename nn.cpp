#include<iostream>
using namespace std;
#include <vector>
#include <random>
#include <variant>
#include <string>
#include <map>

double randn(){
	//double randn_ =  ((double)(rand() % 100000000) + 1) / 100000001;
	static mt19937 gen(random_device{}());
    static normal_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}


vector<vector<double>> init(int input_neurons,int neurons){
	vector<double> weights;
    vector<double> bias;
    //vector<int> bias(0, neurons);
    for(int i=0;i<input_neurons*neurons;i++){
	    double w = randn();
        double b = randn();
        weights.push_back(w);
        bias.push_back(b);
    }
    vector<vector<double>> w_b = {
	        weights, bias
    };
    return w_b;
}

double dotProduct(const vector<double>& v1,const <vector<double>& v2){
	double result = 0;
	for(int i=0;i<v1.size(),i++){
		result += v1[1]*v2;
	}
	return result;

}

vector <vector<double>> build_hidden_layers(vector<variant<int,int,string>> layer_arc){
	unordered_map<int,unordered_map<string, vector<vector<double>> >> hidden_layer;

	return 
}
int main(){
	vector <vector<int>> X = {
	    {1,0,5,7,8},
        {2,3,7,9,0},
        {4,5,8,5,9},
        {6,9,0,8,7},
        {9,6,7,3,0},
        {7,9,0,1,1}
    };

	
    vector<variant<int,int,string>> net_arc = {
	
		{1,4,"relu"}//no of layer,neurons,activation
    }

    
    return 0;
}