#include "core/solver.hpp"
#include "models/source.hpp"
#include "utils/constant.hpp"
#include <fstream>
#include <memory>
#include <iostream>

int main() {
    const int nx_view = 200;
    const int buffer = 25;
    const int nx_total = nx_view + (buffer * 2);
    const double dx = 0.01;

    FDTDSolver1D sim(nx_total, dx);

    std::string path = "./output/output.csv";

    Material sio2("SiO2", Phys::er_sio2);
    sim.set_structure(75 + buffer, 125 + buffer, sio2);

    double dt = sim.get_dt();
    auto src = std::make_unique<SineSource>(1e9, dt);

    std::ofstream ofs(path);
    for (int n = 0; n < 500; ++n) {
        sim.add_source(50, src->get_value(n * dt));
        sim.update();
        sim.save_data(ofs);
    }
    std::cout << "Simulation finished. Output saved to " << path << std::endl;
    return 0;
}
