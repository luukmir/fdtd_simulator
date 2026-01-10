#include "solver.hpp"
#include "constant.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>

FDTDSolver1D::FDTDSolver1D(int nx, double dx) :nx(nx), dx(dx) {
    dt = (dx / Phys::c0) * 0.99;
    ex.assign(nx, 0.0);
    hy.assign(nx, 0.0);
    er.assign(nx, 1.0);
}

void FDTDSolver1D::set_material(int start, int end, double ni) {
    for (int i = start; i <= end; ++i) {
        if (i >= 0 && i < nx) er[i] = ni * ni;
    }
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

void FDTDSolver1D::add_source(int index, double value) {
    if (index >= 0 && index < nx) ex[index] += value;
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
