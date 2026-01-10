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
    int ramp_steps;
    double ramp_sigma;
public:
    SineSource(double freq, double dt, int ramp_steps = 100, double ramp_sigma = 40.0) : freq(freq), dt(dt), ramp_steps(ramp_steps), ramp_sigma(ramp_sigma){}
    double get_value(double t) override;
};


struct SourcePoint {
    int position;
    std::unique_ptr<Source> source;
};
