#pragma once

#include <string>

#include "telemetry/measurement.h"

namespace telemetry {

// Interface implemented by every sensor.
class Sensor {
public:
    virtual ~Sensor() = default;

    virtual Measurement read() = 0;
    virtual const std::string& id() const = 0;
};

}  // namespace telemetry
