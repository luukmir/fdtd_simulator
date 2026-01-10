#include "core/solver.hpp"
#include "utils/constant.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>

FDTDSolver1D::FDTDSolver1D(int nx, double dx) {
    if (nx > 0) initialize(nx, dx);
}
void FDTDSolver1D::initialize(int new_nx, double new_dx) {
    nx = new_nx;
    dx = new_dx;
    dt = (dx / Phys::c0) * 0.99;

    ex.assign(nx, 0.0);
    hy.assign(nx, 0.0);
    er.assign(nx, 1.0);

    old_ex_lborder = 0.0;
    old_ex_rborder = 0.0;
}
void FDTDSolver1D::set_structure(int start, int end, const Material& mat) {
    for (int i = start; i < end; ++i) er[i] = mat.eps_r;
}
void FDTDSolver1D::add_source(int i, double val) {
    ex[i] += val;
}
void FDTDSolver1D::update() {
    for (int i = 0; i < nx - 1; ++i) {
        hy[i] = hy[i] - (dt / (Phys::mu0 * dx)) * (ex[i + 1] - ex[i]);
    }

    for (int i = 1; i < nx; ++i) {
        ex[i] = ex[i] - (dt / (Phys::eps0 * er[i] * dx)) * (hy[i] - hy[i - 1]);
    }

    ex[0] = old_ex_lborder;
    old_ex_lborder = ex[1];
    ex[nx - 1] = old_ex_rborder;
    old_ex_rborder = ex[nx - 2];
}
void FDTDSolver1D::save_data(std::ofstream& ofs) {    for (int i = 0; i < nx; ++i) {
        ofs << ex[i] << (i == nx - 1 ? "" : ",");
    }
    ofs << "\n";
    for (int i = 0; i < nx; ++i) {
        ofs << hy[i] << (i == nx - 1 ? "" : ",");
    }
    ofs << "\n";
}
