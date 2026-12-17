#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>

#include "matrix.hpp"

double randn(double stddev = 1.0);

void print(std::vector<std::vector<double>> weights);
void print(std::vector<double> weights);

#endif