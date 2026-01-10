#include "core/solver.hpp"
#include "utils/config_parser.hpp"
#include "iostream"
#include <fstream>


int main() {
    int nx;
    double dx;
    int total_steps;
    double dt;
    std::vector<SourcePoint> sources;
    FDTDSolver1D sim(0, 0.0);

    try {
        ConfigParser::load_simulation("configs/setup.json", sim, sources, nx, dx, total_steps, dt);
    } catch (const std::exception& e) {
        std::cerr << "Config Error: " << e.what() << std::endl;
        return 1;
    }

    std::string path = "./output/output.csv";
    std::ofstream ofs(path);

    for (int n = 0; n < total_steps; ++n) {
        for (auto& sp : sources) {
            sim.add_source(sp.position, sp.source->get_value(n * dt));
        }
        sim.update();
        sim.save_data(ofs);
    }
    std::cout << "Simulation finished. Output saved to " << path << std::endl;
    return 0;
}
