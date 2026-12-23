#pragma once
#include <vector>
#include <random>
#include <cmath>
#include "loss.hpp"
#include "optimization.hpp"
#include "csv_loader.hpp"
#include <numeric>
class MatrixOperation;
extern MatrixOperation mat;

double randn(double stddev = 1.0);
void print(std::vector<std::vector<double>> weights);
void print(std::vector<double> weights);

