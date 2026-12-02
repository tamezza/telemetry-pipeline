#pragma once

#include <map>
#include <ostream>
#include <string>

#include "telemetry/processor.h"

namespace telemetry {

// Writes one header line, then one line per sensor.
void write_csv(std::ostream& out, const std::map<std::string, SensorStats>& stats);

}  // namespace telemetry
