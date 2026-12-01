#include "telemetry/temperature_sensor.h"

#include <chrono>
#include <cmath>
#include <utility>
#include <cmath>

namespace telemetry {

TemperatureSensor::TemperatureSensor(std::string id, unsigned seed)
    : id_(std::move(id)), rng_(seed), noise_(0.0, 0.3) {}

Measurement TemperatureSensor::read() {
    const double base = 20.0 + 5.0 * std::sin(0.1 * step_++);
    const double value = base + noise_(rng_);
    return {id_, value, std::chrono::steady_clock::now()};
}

}  // namespace telemetry
