#include <gtest/gtest.h>

#include <memory>
#include <vector>

#include "telemetry/pressure_sensor.h"
#include "telemetry/sensor.h"
#include "telemetry/temperature_sensor.h"

using telemetry::PressureSensor;
using telemetry::Sensor;
using telemetry::TemperatureSensor;

TEST(Sensor, DifferentSensorsShareOneInterface) {
    std::vector<std::unique_ptr<Sensor>> sensors;
    sensors.push_back(std::make_unique<TemperatureSensor>("temp-1"));
    sensors.push_back(std::make_unique<PressureSensor>("press-1"));

    for (const auto& sensor : sensors) {
        const auto m = sensor->read();
        EXPECT_EQ(m.sensor_id, sensor->id());
    }
}

TEST(PressureSensor, ValuesStayInPlausibleRange) {
    PressureSensor sensor("press-1");

    for (int i = 0; i < 1000; ++i) {
        const double value = sensor.read().value;
        EXPECT_GT(value, 1008.0);
        EXPECT_LT(value, 1018.0);
    }
}
