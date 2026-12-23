#pragma once
#include <vector>
#include "utils.hpp"
using namespace std;

vector<vector<double>> mse_loss(vector<double> y,vector<vector<double>> y_pred);
double cal_loss(vector<double> y,vector<vector<double>> y_pred);
double r2_score(vector<double> y ,vector<vector<double>> y_pred);