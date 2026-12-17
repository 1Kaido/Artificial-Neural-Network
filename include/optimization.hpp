
#include "layers.hpp"


class Optimizers{
    public:
        void gradient_descent(vector<vector<double>> X, vector<double> y,vector<tuple<int, int, string>> net_arc,int output_neurons,double learning_rate,int epochs);
};