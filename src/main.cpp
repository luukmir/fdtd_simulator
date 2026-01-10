#include "solver.hpp"
#include "constant.hpp"
#include <fstream>
#include <iostream>

int main() {
    const int nx_view = 200;
    const int buffer = 25;
    const int nx_total = nx_view + (buffer * 2);
    const double dx = 0.01;
    FDTDSolver1D sim(nx_total, dx);

    std::string path = "./output/output.csv";

    sim.set_material(75 + buffer, 125 + buffer, Phys::er_sio2);

    double dt = sim.get_dt();
    PulseSource source1(30 * dt, 5 * dt);
    SineSource source2(1e9, dt);

    std::ofstream ofs(path);
    for (int n = 0; n < 500; ++n) {

        double val1 = source1.get_value(n * dt);
        double val2 = source2.get_value(n * dt);
        sim.add_source(20, val1);
        sim.add_source(230, val2);

        sim.update();
        sim.save_data(ofs);
    }
    std::cout << "Simulation finished. Output saved to " << path << std::endl;

    return 0;
}
