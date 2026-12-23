#include "loss.hpp"
vector<vector<double>> mse_loss(vector<double> y,vector<vector<double>> y_pred){
    vector<vector<double>> final_matrix(y.size(), vector<double>(1, 0.0));
    for(size_t i=0;i<y.size();i++){
        final_matrix[i][0] = ((2.0/y.size())*(y_pred[i][0] - y[i]));
    }
    return final_matrix;
}

double cal_loss(vector<double> y,vector<vector<double>> y_pred){
    double loss = 0.0;
    for (size_t i = 0; i < y.size(); i++) {
        double error = y_pred[i][0] - y[i];
        loss += error * error;
    }
    return loss / y.size();
}

double r2_score(vector<double> y, vector<vector<double>> y_pred){
    double mean = 0.0;
    for (double value : y){
        mean += value;
    }
    mean /= y.size();
    double ss_res = 0.0;
    double ss_total = 0.0;
    for(int i=0;i<y.size();i++){
        double pred = y_pred[i][0];
        ss_res += pow(y[i] - pred, 2);
        ss_total += pow(y[i] - mean, 2);
    }
    double r2 = 1.0 - (ss_res / ss_total);
    return r2;
}