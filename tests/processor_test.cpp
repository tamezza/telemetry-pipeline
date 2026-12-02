#include <gtest/gtest.h>

#include <chrono>
#include <limits>
#include <string>

#include "telemetry/processor.h"

using telemetry::Measurement;
using telemetry::Processor;

namespace {

Measurement make(const std::string& id, double value) {
    return {id, value, std::chrono::steady_clock::now()};
}

}  // namespace

TEST(Processor, ComputesStatsForOneSensor) {
    Processor p;
    p.process(make("temp-1", 10.0));
    p.process(make("temp-1", 20.0));
    p.process(make("temp-1", 30.0));

    const auto& s = p.stats().at("temp-1");
    EXPECT_EQ(s.count, 3u);
    EXPECT_DOUBLE_EQ(s.min, 10.0);
    EXPECT_DOUBLE_EQ(s.max, 30.0);
    EXPECT_DOUBLE_EQ(s.mean(), 20.0);
}

TEST(Processor, KeepsSensorsSeparate) {
    Processor p;
    p.process(make("temp-1", 20.0));
    p.process(make("press-1", 1013.0));

    EXPECT_EQ(p.stats().size(), 2u);
    EXPECT_DOUBLE_EQ(p.stats().at("temp-1").mean(), 20.0);
    EXPECT_DOUBLE_EQ(p.stats().at("press-1").mean(), 1013.0);
}

TEST(Processor, RejectsNonFiniteValues) {
    Processor p;
    p.process(make("temp-1", 20.0));
    p.process(make("temp-1", std::numeric_limits<double>::quiet_NaN()));
    p.process(make("temp-1", std::numeric_limits<double>::infinity()));
   
    EXPECT_EQ(p.rejected(), 2u);
    EXPECT_EQ(p.stats().at("temp-1").count, 1u);
    EXPECT_DOUBLE_EQ(p.stats().at("temp-1").mean(), 20.0);
}
