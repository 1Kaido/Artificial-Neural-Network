#pragma once

#include <iostream>
#include <vector>
using namespace std;
#include <initializer_list>

class Matrix {
public:
    vector<vector<double>> data;
    vector<int> shape;

    Matrix(initializer_list<initializer_list<double>> X) {
        data.resize(X.size());

        for (size_t i = 0; i < X.size(); i++) {
            for (size_t j = 0; j < X[i].size(); j++) {
                data[i].push_back(X[i][j]);
            }
        }

        int rows = X.size();
        int cols = X.empty() ? 0 : X[0].size();

        shape = {rows, cols};
    }
};
