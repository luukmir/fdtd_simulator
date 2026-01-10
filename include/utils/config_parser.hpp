#pragma once
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>
#include <cmath>
#include <map>
#include <string>
#include <memory>
#include "core/solver.hpp"
#include "models/source.hpp"

using json = nlohmann::json;

struct SimConfig {
    double domain_length;
    int nx;
    double dx;
    int total_steps;
    int save_interval;
    double dt;
    double buffer_um;
};

class ConfigParser {
public:
    static void load_simulation(
        const std::string& path,
        FDTDSolver1D& solver,
        std::vector<SourcePoint>& sources,
        SimConfig& config
    ) {
        std::ifstream ifs(path);
        if (!ifs.is_open()) {
            throw std::runtime_error("Could not open config file: " + path);
        }
        json j = json::parse(ifs);

        config.dx = j["settings"]["dx"].get<double>();
        config.domain_length = j["settings"]["domain_length"].get<double>();
        config.total_steps = j["settings"]["total_steps"].get<int>();
        config.save_interval = j["settings"]["save_interval"].get<int>();
        config.buffer_um = j["settings"]["buffer_um"].get<double>();

        config.nx = static_cast<int>(std::round((config.domain_length + 2.0 * config.buffer_um) / config.dx));

        solver.initialize(config.nx, config.dx * 1e-6);
        config.dt = solver.get_dt();

        std::map<std::string, Material> mat_lib;
        for (const auto& m : j["materials"]) {
            mat_lib.emplace(m["name"], Material(m["name"], m["eps_r"], m["sigma"]));
        }

        for (const auto& s : j["structures"]) {
            int start_idx = to_idx(s["start_um"].get<double>(), config.dx, config.buffer_um);
            int end_idx   = to_idx(s["end_um"].get<double>(), config.dx, config.buffer_um);

            if (start_idx < 0) start_idx = 0;
            if (end_idx > config.nx) end_idx = config.nx;

            solver.set_structure(start_idx, end_idx, mat_lib.at(s["material"]));
        }

        for (const auto& src : j["sources"]) {
            int pos_idx = to_idx(src["position_um"].get<double>(), config.dx, config.buffer_um);

            if (pos_idx >= 0 && pos_idx < config.nx) {
                std::unique_ptr<Source> s_obj;
                if (src["type"] == "sine") {
                    int r_steps = src.value("ramp_steps", 100);
                    double r_sigma = src.value("ramp_sigma", 40.0);

                    s_obj = std::make_unique<SineSource>(
                        src["freq"].get<double>(),
                        config.dt,
                        r_steps,
                        r_sigma
                    );
                }
                else if (src["type"] == "pulse") {
                    double t0 = src["t0"].get<double>() * config.dt;
                    double sigma = src["sigma"].get<double>() * config.dt;
                    s_obj = std::make_unique<PulseSource>(t0, sigma);
                }

                if (s_obj) {
                    sources.push_back({pos_idx, std::move(s_obj)});
                }
            }
        }
    }

private:
    static int to_idx(double pos_um, double dx, double buffer_um) {
        return static_cast<int>(std::round((pos_um + buffer_um) / dx));
    }
};
