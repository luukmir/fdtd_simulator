#pragma once

#include <memory>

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
    double get_value(double t) override;
};

class SineSource : public Source {
private:
    double freq, dt;
public:
    SineSource(double freq, double dt) : freq(freq), dt(dt) {}
    double get_value(double t) override;
};


struct SourcePoint {
    int position;
    std::unique_ptr<Source> source;
};
