#include "solver.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <numbers>

void run_fdtd_1d(int nx, int max_steps, double dx, double ni, const std::string& output_path) {
    const double eps_0 = 8.8541878176461e-12;
    const double mu_0 = 4.0 * std::numbers::pi * 1e-7;
    const double c = 1.0 / std::sqrt(eps_0 * mu_0);

    const double dt = dx / c;  // Normally: times 0.99

    std::vector<double> ex(nx, 0.0);
    std::vector<double> hy(nx, 0.0);

    std::vector<double> er(nx, 1.0);

    for (int i = 75; i <= 125; ++i) {
        er[i] = ni * ni;
    }

    std::ofstream ofs(output_path);
    if (!ofs) {
        std::cerr << "Error: Could not open ./output/output.csv" << std::endl;
    }

    for (int n = 0; n < max_steps; ++n) {

        static double old_ex_lborder = 0.0;
        static double old_ex_rborder = 0.0;

        for (int i = 0; i < nx - 1; ++i) {
            hy[i] = hy[i] - (dt / (mu_0 * dx)) * (ex[i + 1] - ex[i]);
        }

        for (int i = 1; i < nx; ++i) {
            ex[i] = ex[i] - (dt / (eps_0 * er[i] * dx)) * (hy[i] - hy[i - 1]);
        }

        // double t = n * dt;
        // double t0 = 30 * dt;
        // double sigma = 5 * dt;
        // double pulse = 2 * std::exp(-0.5 * std::pow((t - t0) / sigma, 2));
        // ex[1] += pulse;

        double ramp = (n < 100) ? std::exp(-std::pow((n - 100.0) / 40.0, 2)) : 1.0;
        double sine = ramp * 2 * std::sin(2.0 * std::numbers::pi * 1e9 * n * dt);
        ex[1] += sine;

        // RBC Condition
        // ex[0] = ex[1];
        // ex[nx-1] = ex[nx-2];

        // ABC Condition
        ex[0] = old_ex_lborder;
        old_ex_lborder = ex[1];
        ex[nx - 1] = old_ex_rborder;
        old_ex_rborder = ex[nx - 2];


        if (n % 1 == 0) {
            for (int i = 0; i < nx; ++i) {
                ofs << ex[i] << (i == nx - 1 ? "" : ",");
            }
            ofs << "\n";
            for (int i = 0; i < nx; ++i) {
                ofs << hy[i] << (i == nx - 1 ? "" : ",");
            }
            ofs << "\n";
        }
    }
}
