#include <gtest/gtest.h>

#include "telemetry/temperature_sensor.h"

using telemetry::TemperatureSensor;

TEST(TemperatureSensor, SameSeedGivesSameReadings) {
    TemperatureSensor a("temp-1", 123);
    TemperatureSensor b("temp-1", 123);

    for (int i = 0; i < 100; ++i) {
        EXPECT_DOUBLE_EQ(a.read().value, b.read().value);
    }
}

// The reading carries the sensor's id given to the constructor
TEST(TemperatureSensor, ReadingCarriesSensorId) {
    TemperatureSensor sensor("temp-42");          // arrange

    const auto m = sensor.read();                 // act

    EXPECT_EQ(m.sensor_id, "temp-42");            // assert
}
// Every value stays in a plausible range
// arrange: create one sensor
// act + assert: loop 1000 times; each time, read a value and
 // check it is greater than 13.0 and less than 27.0
TEST(TemperatureSensor, ValuesStayInPlausibleRange) {
    TemperatureSensor sensor("temp-1");

    for (int i = 0; i < 1000; ++i) {
        const double value = sensor.read().value;
        EXPECT_GT(value, 13.0);
        EXPECT_LT(value, 27.0);
    }
}
