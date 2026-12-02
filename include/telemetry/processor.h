#pragma once

#include <cstddef>
#include <limits>
#include <map>
#include <string>

#include "telemetry/measurement.h"

namespace telemetry {

// Running statistics for one sensor.
struct SensorStats {
    std::size_t count = 0;
    double min = std::numeric_limits<double>::infinity();
    double max = -std::numeric_limits<double>::infinity();
    double sum = 0.0;

    double mean() const {
        return count == 0 ? 0.0 : sum / static_cast<double>(count);
    }
};

// Filters invalid measurements and aggregates the valid ones per sensor.
class Processor {
public:
    void process(const Measurement& m);

    const std::map<std::string, SensorStats>& stats() const { return stats_; }
    std::size_t rejected() const { return rejected_; }

private:
    std::map<std::string, SensorStats> stats_;
    std::size_t rejected_ = 0;
};

}  // namespace telemetry
