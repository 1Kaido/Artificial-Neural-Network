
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
#include "csv_loader.hpp"
#include "optimization.hpp"
#include "utils.hpp"
int main(){
    vector<vector<double>> X = readMatrixCSV("datasets/X.csv");
    vector<double> y = readVectorCSV("datasets/y.csv");

    vector<tuple<int, int, string>> net_arc = {
    {1, 8, "relu"},
    {2, 8, "relu"}
};

    Optimizers obj;
    auto [hidden_layer,output_layer] = obj.gradient_descent(X, y, net_arc, 1, 0.001,1000);
    //double accuracy = cal_loss(y,pred);
    //cout<<"accuracy: "<<accuracy<<endl;
    return 0;
}