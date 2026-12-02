#include "telemetry/processor.h"

#include <algorithm>
#include <cmath>

namespace telemetry {

void Processor::process(const Measurement& m) {
    if (!std::isfinite(m.value)) {
        ++rejected_;
        return;
    }

    SensorStats& s = stats_[m.sensor_id];
    ++s.count;
    s.sum += m.value;
    s.min = std::min(s.min, m.value);
    s.max = std::max(s.max, m.value);
}

}  // namespace telemetry
