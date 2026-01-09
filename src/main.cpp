#include "solver.hpp"
#include <iostream>

int main() {
    run_fdtd_1d(200, 1000, 0.01, "./output/output.csv");

    std::cout << "Simulation finished. Data saved to output.csv" << std::endl;
    return 0;
}
