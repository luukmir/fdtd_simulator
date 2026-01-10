#include "core/solver.hpp"
#include "models/source.hpp"
#include "utils/constant.hpp"
#include <fstream>
#include <memory>
#include <iostream>
#include <vector>

int main() {
    const int nx_view = 200;
    const int buffer = 25;
    const int nx_total = nx_view + (buffer * 2);
    const double dx = 0.01;

    FDTDSolver1D sim(nx_total, dx);

    // Setting Matrerials
    Material sio2("SiO2", Phys::er_sio2);
    Material si("Si", Phys::er_si);
    sim.set_structure(50 + buffer, 75 + buffer, sio2);
    sim.set_structure(75 + buffer, 125 + buffer, si);
    sim.set_structure(125 + buffer, 150 + buffer, sio2);

    // Adding Sources
    double dt = sim.get_dt();
    std::vector<SourcePoint> sources;
    sources.push_back({20, std::make_unique<SineSource>(1e9, dt)});
    // sources.push_back({230, std::make_unique<SineSource>(5e8, dt)});

    std::string path = "./output/output.csv";
    std::ofstream ofs(path);

    for (int n = 0; n < 500; ++n) {
        for (auto& sp : sources) {
            sim.add_source(sp.position, sp.source->get_value(n * dt));
        }
        sim.update();
        sim.save_data(ofs);
    }
    std::cout << "Simulation finished. Output saved to " << path << std::endl;
    return 0;
}
