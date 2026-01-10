#include "models/source.hpp"
#include <cmath>
#include <numbers>

double PulseSource::get_value(double t) {
    return std::exp(-std::pow((t - t0) / sigma, 2));
}

double SineSource::get_value(double t) {
    double n = t / dt;
    double ramp = (n < 100 ? std::exp(-std::pow((n - 100.0) / 40.0, 2)) : 1.0);
    return ramp * std::sin(2.0 * std::numbers::pi * freq * t);
}
