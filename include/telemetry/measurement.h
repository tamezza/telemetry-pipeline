#pragma once

#include <chrono>
#include <string>

namespace telemetry {

struct Measurement {
    std::string sensor_id;
    double value = 0.0;
    std::chrono::steady_clock::time_point timestamp;
};

}  // namespace telemetry
