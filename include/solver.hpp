#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <vector>
#include <string>

void run_fdtd_1d(int nx, int max_steps, double dx, double ni, const std::string& output_path);

#endif
