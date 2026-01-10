#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <vector>
#include <cmath>
#include <numbers>
#include <fstream>

class Source {
public:
    virtual ~Source() {}
    virtual double get_value(double t) = 0;
};

class PulseSource : public Source {
private:
    double t0, sigma;
public:
    PulseSource(double t0, double sigma) : t0(t0), sigma(sigma) {}
    double get_value(double t) override {
        return std::exp(-0.5 * std::pow((t - t0) / sigma, 2));
    }
};

class SineSource : public Source {
private:
    double freq, dt;
public:
    SineSource(double freq, double dt) : freq(freq), dt(dt) {}
    double get_value(double t) override {
        double n = t / dt;
        double ramp = (n < 100 ? std::exp(-std::pow((n - 100.0) / 40.0, 2)) : 1.0);
        return ramp * std::sin(2 * std::numbers::pi * freq * t);
    }
};

class FDTDSolver1D {
private:
    int nx;
    double dx, dt;
    std::vector<double> ex, hy, er;

    double old_ex_lborder = 0.0;
    double old_ex_rborder = 0.0;

public:
    FDTDSolver1D(int nx, double dx);

    void set_material(int start, int end, double ni);
    void update();
    void add_source(int index, double value);
    void save_data(std::ofstream& ofs);
    double get_dt() const { return dt; };
};

#endif
