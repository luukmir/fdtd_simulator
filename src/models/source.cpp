#include "models/source.hpp"
#include <cmath>
#include <numbers>

double PulseSource::get_value(double t) {
    return std::exp(-std::pow((t - t0) / sigma, 2));
}

double SineSource::get_value(double t) {
    double n = t / dt;
    double ramp = 1.0;

    if (ramp_steps > 0 && n < ramp_steps) {
        double arg = (n - static_cast<double>(ramp_steps)) / ramp_sigma;
        ramp = std::exp(-arg * arg);
    }
    return ramp * std::sin(2.0 * std::numbers::pi * freq * t);
}
