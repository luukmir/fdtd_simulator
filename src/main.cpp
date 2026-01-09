#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <numbers>

int main() {
    const int nx = 200;
    const int max_steps = 1000;
    const double dx = 0.01;

    const double eps_0 = 8.8541878176461e-12;
    const double mu_0 = 4.0 * std::numbers::pi * 1e-7;
    const double c = 1.0 / std::sqrt(eps_0 * mu_0);

    const double dt = 0.99 * dx / c;

    std::vector<double> ex(nx, 0.0);
    std::vector<double> hy(nx, 0.0);

    std::ofstream ofs("./output/output.csv");
    if (!ofs) {
        std::cerr << "Error: Could not open ./output/output.csv" << std::endl;
        return 1;
    }

    for (int n = 0; n < max_steps; ++n) {
        for (int i = 0; i < nx - 1; ++i) {
            hy[i] = hy[i] - (dt / (mu_0 * dx)) * (ex[i + 1] - ex[i]);
        }

        for (int i = 1; i < nx; ++i) {
            ex[i] = ex[i] - (dt / (eps_0 * dx)) * (hy[i] - hy[i - 1]);
        }

        double t = n * dt;
        double t0 = 30 * dt;
        double sigma = 5 * dt;
        double pulse = std::exp(-0.5 * std::pow((t - t0) / sigma, 2));
        ex[1] += pulse;

        ex[0] = ex[1];
        ex[nx-1] = ex[nx-2];

        if (n % 2 == 0) {
            for (int i = 0; i < nx; ++i) {
                ofs << ex[i] << (i == nx - 1 ? "" : ",");
            }
            ofs << "\n";
        }
    }

    std::cout << "Simulation finished. Data saved to output.csv" << std::endl;
    return 0;
}
