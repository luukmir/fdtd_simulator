#pragma once
#include <string>

class Material {
public:
    std::string name;
    double eps_r;
    double sigma;
    Material(std::string name, double eps_r, double sigma = 0.0);
};
