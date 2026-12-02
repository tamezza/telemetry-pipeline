#include "telemetry/pressure_sensor.h"

#include <chrono>
#include <cmath>
#include <utility>

namespace telemetry {

PressureSensor::PressureSensor(std::string id, unsigned seed)
    : id_(std::move(id)), rng_(seed), noise_(0.0, 0.5) {}

Measurement PressureSensor::read() {
    const double base = 1013.0 + 2.0 * std::sin(0.1 * step_++);
    const double value = base + noise_(rng_);
    return {id_, value, std::chrono::steady_clock::now()};
}

}  // namespace telemetry
