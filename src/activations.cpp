#include "activation.hpp"
#include "matrix.hpp"

vector<vector<double>> reLU(vector<vector<double>> Z){
    //cout<<"reLU working"<<endl;
    vector<int> z_shape = shape(Z);
    for(int i=0;i<z_shape[0];i++){
        for(int j=0;j<z_shape[1];j++){
            if(Z[i][j] < 0.0){
                Z[i][j] = 0.0;
            }
        }
    }
    return Z;
}
