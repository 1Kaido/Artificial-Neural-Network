
#include "csv_loader.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

using namespace std;

vector<vector<double>> readMatrixCSV(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }
    vector<vector<double>> data;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        vector<double> row;
        while (getline(ss, value, ',')) {
            row.push_back(stod(value));
        }
        if (!row.empty()) {
            data.push_back(row);
        }
    }
    return data;
}

vector<double> readVectorCSV(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }

    vector<double> data;
    string line;

    while (getline(file, line)) {
        if (!line.empty()) {
            data.push_back(stod(line));
        }
    }

    return data;
}
