#pragma once
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>
#include "core/solver.hpp"
#include "models/source.hpp"

using json = nlohmann::json;

class ConfigParser {
public:
    static void load_simulation(
        const std::string& path,
        FDTDSolver1D& solver,
        std::vector<SourcePoint>& sources,
        int& nx,
        double& dx,
        int& total_steps,
        double& dt
    ) {
        std::ifstream ifs(path);
        json j = json::parse(ifs);

        int buffer = j["settings"]["buffer"].get<int>();
        nx = j["settings"]["nx"].get<int>();
        dx = j["settings"]["dx"].get<double>();
        total_steps = j["settings"]["total_steps"].get<int>();

        solver.initialize(nx, dx);
        dt = solver.get_dt();

        std::map<std::string, Material> mat_lib;
        for (const auto& m : j["materials"]) {
            mat_lib.emplace(m["name"], Material(m["name"], m["eps_r"], m["sigma"]));
        }

        for (const auto& s : j["structures"]) {
            int start = (int)s["start"] + buffer;
            int end = (int)s["end"] + buffer;
            solver.set_structure(start, end, mat_lib.at(s["material"]));
        }

        for (const auto& src : j["sources"]) {
            std::unique_ptr<Source> s_obj;

            if (src["type"] == "sine") {
                s_obj = std::make_unique<SineSource>(src["freq"], dt);
            }
            else if (src["type"] == "pulse") {
                double t0 = (double)src["t0"] * dt;
                double sigma = (double)src["sigma"] * dt;
                s_obj = std::make_unique<PulseSource>(t0, sigma);
            }

            if (s_obj) {
                sources.push_back({src["position"], std::move(s_obj)});
            }
        }
    }
};
