#include "telemetry/pipeline.h"

#include <thread>
#include <utility>

namespace telemetry {

Pipeline::Pipeline(std::vector<std::unique_ptr<Sensor>> sensors,
                   std::size_t queue_capacity,
                   std::chrono::milliseconds period)
    : sensors_(std::move(sensors)), queue_(queue_capacity), period_(period) {}

PipelineReport Pipeline::run_for(std::chrono::milliseconds duration) {
    running_ = true;

    std::thread consumer([this] { consume(); });

    std::vector<std::thread> producers;
    for (auto& sensor : sensors_) {
        producers.emplace_back([this, &sensor] { produce(*sensor); });
    }

    std::this_thread::sleep_for(duration);

    // Shutdown, in this order:
    running_ = false;                  // 1. ask the producers to stop
    for (auto& producer : producers) {
        producer.join();               // 2. wait until none can push any more
    }
    queue_.close();                    // 3. tell the consumer nothing else is coming
    consumer.join();                   // 4. wait until it has drained the queue

    PipelineReport report;
    report.produced = produced_;
    report.dropped = dropped_;
    report.processed = processed_;
    report.rejected = processor_.rejected();
    report.stats = processor_.stats();
    return report;
}

void Pipeline::produce(Sensor& sensor) {
    while (running_) {
        Measurement m = sensor.read();
        ++produced_;
        if (!queue_.try_push(std::move(m))) {
            ++dropped_;
        }
        std::this_thread::sleep_for(period_);
    }
}

void Pipeline::consume() {
    while (auto m = queue_.wait_pop()) {
        processor_.process(*m);
        ++processed_;
    }
}

}  // namespace telemetry
