#pragma once
#include <numbers>

namespace Phys {
    inline constexpr double c0 = 299792458.0;
    inline constexpr double mu0 = 4.0 * std::numbers::pi * 1e-7;
    inline constexpr double eps0 = 1.0 / (mu0 * c0 * c0);
    inline constexpr double pi = std::numbers::pi;

    inline constexpr double er_sio2 = 2.1;
    inline constexpr double er_si = 11.9;
}
