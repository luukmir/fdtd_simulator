#include "models/material.hpp"

Material::Material(std::string name, double eps_r, double sigma)
    : name(name), eps_r(eps_r), sigma(sigma) {
}
