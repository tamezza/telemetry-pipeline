#pragma once

#include <random>
#include <string>

#include "telemetry/measurement.h"

namespace telemetry {

class TemperatureSensor {
public:
    explicit TemperatureSensor(std::string id, unsigned seed = 42);

    Measurement read();
    const std::string& id() const { return id_; }

private:
    std::string id_;
    std::mt19937 rng_;
    std::normal_distribution<double> noise_;
    int step_ = 0;
};

}  // namespace telemetry
