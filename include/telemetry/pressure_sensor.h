#pragma once

#include <random>
#include <string>

#include "telemetry/sensor.h"

namespace telemetry {

class PressureSensor : public Sensor { 
public:
    explicit PressureSensor(std::string id, unsigned seed = 42);

    Measurement read() override;
    const std::string& id() const override { return id_; }

private:
    std::string id_;
    std::mt19937 rng_;
    std::normal_distribution<double> noise_;
    int step_ = 0;
};

}  // namespace telemetry
