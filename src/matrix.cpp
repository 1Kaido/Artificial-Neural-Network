#include "matrix.hpp"

vector<vector<double>> MatrixOperation::transpose(vector<vector<double>> X){
    vector<int> x_shape = shape(X);
    vector<vector<double>> transpose(x_shape[1],vector<double>(x_shape[0],0.0));
    vector<int> t_shape = shape(transpose);
    for(int rows=0;rows<t_shape[1];rows++){
            //transpose[0][rows] = X[rows][0];
        for(int cols=0;cols<t_shape[0];cols++){
            transpose[cols][rows] = X[rows][cols];
        }
    }
    return transpose;
}

vector<vector<double>> MatrixOperation::dotProductMatrix(vector<vector<double>> m1 ,vector<vector<double>> m2){
    vector<int> m1_shape = shape(m1);
    vector<int> m2_shape = shape(m2);
    if (m1_shape[1] != m2_shape[0]) {
        throw invalid_argument("Matrix dimensions do not match!");
    }
    vector<vector<double>> productMatrix(m1_shape[0],vector<double>(m2_shape[1],0.0));
    for(int i=0;i<m1_shape[0];i++){     
        for(int j=0;j<m2_shape[1];j++){//common
            double sum = 0;
            //cout<<"Matrix1: "<<m1[i][j]<<endl;
            for(int k=0;k<m1_shape[1];k++){
                sum += m1[i][k]*m2[k][j];
                }            
                productMatrix[i][j] = sum;              
            }
        }
        return productMatrix;
}

vector<double> MatrixOperation::scalerDotProduct(double a,vector<double> matrix){
    for(size_t i=0;i<matrix.size();i++){
        matrix[i] = matrix[i]*a;
    }
    return matrix;
}

vector<vector<double>> MatrixOperation::scalerDotProduct(double a,vector<vector<double>> matrix){
    vector<int> m_shape = shape(matrix);
    for(int i=0;i<m_shape[0];i++){
        for(int j=0;j<m_shape[1];j++){
            matrix[i][j] *= a;
        }
    }
    return matrix;
}

vector<double> MatrixOperation::operationMatrix(vector<double> m1, vector<double> m2,string operation){
    vector<double> finalMatrix(m1.size(),0.0);
    for(size_t i=0;i<m1.size();i++){  
            if(operation == "addition"){
                finalMatrix[i] = m1[i] + m2[i];
            }else if(operation == "subtraction"){
                finalMatrix[i] = m1[i] - m2[i];
            }else if(operation == "multiply"){
                //cout<<"multiply"<<endl;
                finalMatrix[i] = m1[i] * m2[i];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
    }
    return finalMatrix;
}



vector<vector<double>> MatrixOperation::operationMatrix(vector<vector<double>> m1,vector<double> m2,string operation){
    vector<int> m1_shape = shape(m1);//cuz both must have same shape
    vector<vector<double>> finalMatrix(m1_shape[0],vector<double>(m1_shape[1],0.0));
    for(int i=0;i<m1_shape[0];i++){
            for(int j=0;j<m1_shape[1];j++){
                if(operation == "addition"){
                    finalMatrix[i][j] = m1[i][j] + m2[j];
            }else if(operation == "subtraction"){
                    //cout<<"sub"<<endl;
                    finalMatrix[i][j] = m1[i][j] - m2[j];
            }else if(operation == "multiply"){
                //cout<<"multiply"<<endl;
                finalMatrix[i][j] = m1[i][j] * m2[j];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
        }
    }
    return finalMatrix;
}

vector<vector<double>> MatrixOperation::operationMatrix(vector<vector<double>> m1, vector<vector<double>> m2,string operation){
    vector<int> m1_shape = shape(m1);//cuz both must have same shape
    vector<vector<double>> finalMatrix(m1_shape[0],vector<double>(m1_shape[1],0.0));   
    for(int i=0;i<m1_shape[0];i++){
        for(int j=0;j<m1_shape[1];j++){
            if(operation == "addition"){
                finalMatrix[i][j] = m1[i][j] + m2[i][j];
            }else if(operation == "subtraction"){
                finalMatrix[i][j] = m1[i][j] - m2[i][j];
            }else if(operation == "multiply"){
                //cout<<"multiply"<<endl;
                finalMatrix[i][j] = m1[i][j] * m2[i][j];
            }else{cout<<"Invalid Input try addition or subtraction"<<endl;}
        }
    }
    return finalMatrix;
}