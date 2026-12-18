#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>
#include "utils.hpp"
using namespace std;

class MatrixOperation{
    public:
        template <typename T>
        vector<int> shape(const vector<vector<T>>& X) {
            int rows = X.size();
            int cols = X.empty() ? 0 : X[0].size();
            return {rows, cols};
        }
        vector<vector<double>> transpose(vector<vector<double>> X);
        vector<vector<double>> dotProductMatrix(vector<vector<double>> m1,vector<vector<double>> m2);
        vector<vector<double>> scalerDotProduct(double a,vector<vector<double>> matrix);
        vector<double> scalerDotProduct(double a,vector<double> matrix);
        vector<double> operationMatrix(vector<double> m1,vector<double> m2,string operation);
        vector<vector<double>> operationMatrix(vector<vector<double>> m1,vector<double> m2,string operation);
        vector<vector<double>> operationMatrix(vector<vector<double>> m1,vector<vector<double>> m2,string operation);
};