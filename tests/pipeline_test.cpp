#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "telemetry/pipeline.h"
#include "telemetry/pressure_sensor.h"
#include "telemetry/sensor.h"
#include "telemetry/temperature_sensor.h"

using std::chrono::milliseconds;
using telemetry::Pipeline;
using telemetry::PressureSensor;
using telemetry::Sensor;
using telemetry::TemperatureSensor;

namespace {

std::vector<std::unique_ptr<Sensor>> two_sensors() {
    std::vector<std::unique_ptr<Sensor>> sensors;
    sensors.push_back(std::make_unique<TemperatureSensor>("temp-1"));
    sensors.push_back(std::make_unique<PressureSensor>("press-1"));
    return sensors;
}

}  // namespace

TEST(Pipeline, ProcessesMeasurementsFromEverySensor) {
    Pipeline pipeline(two_sensors(), 64, milliseconds(1));

    const auto report = pipeline.run_for(milliseconds(200));

    EXPECT_GT(report.produced, 0u);
    EXPECT_EQ(report.stats.count("temp-1"), 1u);
    EXPECT_EQ(report.stats.count("press-1"), 1u);
}

TEST(Pipeline, NothingIsLostSilently) {
    Pipeline pipeline(two_sensors(), 64, milliseconds(1));

    const auto report = pipeline.run_for(milliseconds(200));

    EXPECT_EQ(report.produced, report.processed + report.dropped);
}

TEST(Pipeline, AccountsForDropsWhenQueueIsTiny) {
    Pipeline pipeline(two_sensors(), 1, milliseconds(0));   // flood a 1-slot queue

    const auto report = pipeline.run_for(milliseconds(100));

    EXPECT_EQ(report.produced, report.processed + report.dropped);
}
