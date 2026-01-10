#pragma once

#include <vector>
#include <cmath>
#include <fstream>
#include "models/material.hpp"

class FDTDSolver1D {
private:
    int nx;
    double dx, dt;
    std::vector<double> ex, hy, er;
    double old_ex_lborder = 0.0;
    double old_ex_rborder = 0.0;

public:
    FDTDSolver1D(int nx, double dx);
    void initialize(int nx, double dx);
    void set_structure(int start, int end, const Material& mat);
    void add_source(int index, double value);
    void update();
    void save_data(std::ofstream& ofs);
    double get_dt() const { return dt; };
};
