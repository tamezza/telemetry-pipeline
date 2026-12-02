#include <gtest/gtest.h>

#include <map>
#include <sstream>
#include <string>

#include "telemetry/csv_writer.h"

using telemetry::SensorStats;
using telemetry::write_csv;

TEST(CsvWriter, WritesHeaderAndOneLinePerSensor) {
    std::map<std::string, SensorStats> stats;
    stats["temp-1"] = {2, 10.0, 20.0, 30.0};        // count, min, max, sum
    stats["press-1"] = {1, 1013.0, 1013.0, 1013.0};

    std::ostringstream out;
    write_csv(out, stats);

    EXPECT_EQ(out.str(),
              "sensor_id,count,min,max,mean\n"
              "press-1,1,1013.000,1013.000,1013.000\n"
              "temp-1,2,10.000,20.000,15.000\n");
}

TEST(CsvWriter, EmptyStatsWritesOnlyHeader) {
    std::map<std::string, SensorStats> stats;       

    std::ostringstream out;
    write_csv(out, stats);

    EXPECT_EQ(out.str(), "sensor_id,count,min,max,mean\n");
}
