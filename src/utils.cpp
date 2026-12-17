double randn(double stddev = 1.0) {
    static mt19937 gen(random_device{}());
    normal_distribution<double> dist(0.0, stddev);
    return dist(gen);
}
void print(vector<vector<double>> weights){
    vector<int> shape_ = shape(weights);
    
    for(int i=0;i<shape_[0];i++){
        for(int j=0;j<shape_[1];j++){
            cout << weights[i][j]<<",";
        }
        cout << " " << endl;
    }
}
void print(vector<double> weights){
    for(int i=0;i<weights.size();i++){
        cout << weights[i]<<",";
        }
        cout << " " << endl;
}
