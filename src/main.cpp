
#include <iostream>
using namespace std;
#include "utils.hpp"
int main(){

    vector<vector<double>> X = readMatrixCSV("datasets/X.csv");
    vector<double> y = readVectorCSV("datasets/y.csv");
    vector<vector<double>> X_test = readMatrixCSV("datasets/X_test.csv");
    vector<double> y_test = readVectorCSV("datasets/y_test.csv");

    vector<tuple<int, int, string>> net_arc = {
        {1, 32, "relu"},
        {2, 16, "relu"},
    };

    Optimizers obj;
    obj.gradient_descent(X, y, net_arc, 1, 0.01,1000);
    vector<vector<double>> y_pred = obj.predict(X_test);
    cout<<"accuracy: "<<r2_score(y_test,y_pred)<<endl;
    return 0;
}