#pragma once

#include <atomic>
#include <chrono>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "telemetry/measurement.h"
#include "telemetry/processor.h"
#include "telemetry/sensor.h"
#include "telemetry/thread_safe_queue.h"

namespace telemetry {

// What happened during one run.
struct PipelineReport {
    std::size_t produced = 0;   // measurements read from the sensors
    std::size_t dropped = 0;    // refused because the queue was full
    std::size_t processed = 0;  // taken out of the queue by the consumer
    std::size_t rejected = 0;   // processed but filtered out as invalid
    std::map<std::string, SensorStats> stats;
};

// Owns the sensors, the queue and the processor, and runs them in threads.
class Pipeline {
public:
    Pipeline(std::vector<std::unique_ptr<Sensor>> sensors,
             std::size_t queue_capacity,
             std::chrono::milliseconds period);

    // Runs every sensor for the given duration, then stops cleanly.
    // A Pipeline can be run once.
    PipelineReport run_for(std::chrono::milliseconds duration);

private:
    void produce(Sensor& sensor);
    void consume();

    std::vector<std::unique_ptr<Sensor>> sensors_;
    ThreadSafeQueue<Measurement> queue_;
    std::chrono::milliseconds period_;
    Processor processor_;

    std::atomic<bool> running_{false};
    std::atomic<std::size_t> produced_{0};
    std::atomic<std::size_t> dropped_{0};
    std::size_t processed_ = 0;  // consumer thread only
};

}  // namespace telemetry
