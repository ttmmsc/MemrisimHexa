#pragma once
#include"parameter.h"
#include<iostream>

double max(double, double);
double min(double, double);
int max(int, int, int);
int min(int, int, int);
void math_test();
void Conjugate_Gradient(std::vector<std::vector<double>>& A, std::vector<double>& x, std::vector<double>& b);