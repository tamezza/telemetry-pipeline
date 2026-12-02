#include "telemetry/csv_writer.h"

#include <iomanip>

namespace telemetry {

void write_csv(std::ostream& out, const std::map<std::string, SensorStats>& stats) {
    out << "sensor_id,count,min,max,mean\n";
    out << std::fixed << std::setprecision(3);

    for (const auto& [id, s] : stats) {
        out << id << ',' << s.count << ',' << s.min << ',' << s.max << ','
            << s.mean() << '\n';
    }
}

}  // namespace telemetry

