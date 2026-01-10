#include "core/solver.hpp"
#include "utils/config_parser.hpp"
#include <iostream>
#include <fstream>

int main() {
    SimConfig config;
    std::vector<SourcePoint> sources;
    FDTDSolver1D sim(0, 0.0);

    try {
        ConfigParser::load_simulation("configs/setup.json", sim, sources, config);
    } catch (const std::exception& e) {
        std::cerr << "Config Error: " << e.what() << std::endl;
        return 1;
    }

    std::ofstream ofs("./output/output.csv");

    for (int n = 0; n < config.total_steps; ++n) {
        for (auto& sp : sources) {
            sim.add_source(sp.position, sp.source->get_value(n * config.dt));
        }

        sim.update();

        if (n % config.save_interval == 0) {
            sim.save_data(ofs);
        }
    }

    std::cout << "Simulation finished (" << config.total_steps << " steps)." << std::endl;
    return 0;
}
