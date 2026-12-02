#include <chrono>
#include <fstream>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "telemetry/csv_writer.h"
#include "telemetry/pipeline.h"
#include "telemetry/pressure_sensor.h"
#include "telemetry/sensor.h"
#include "telemetry/temperature_sensor.h"

int main() {
    using namespace telemetry;

    std::vector<std::unique_ptr<Sensor>> sensors;
    sensors.push_back(std::make_unique<TemperatureSensor>("temp-1"));
    sensors.push_back(std::make_unique<PressureSensor>("press-1"));

    Pipeline pipeline(std::move(sensors), 256, std::chrono::milliseconds(10));

    std::cout << "telemetry pipeline running for 2 seconds...\n";
    const PipelineReport report = pipeline.run_for(std::chrono::seconds(2));

    std::cout << "produced:  " << report.produced << '\n'
              << "processed: " << report.processed << '\n'
              << "dropped:   " << report.dropped << '\n'
              << "rejected:  " << report.rejected << '\n';

    std::ofstream file("results.csv");
    if (!file) {
        std::cerr << "error: cannot open results.csv for writing\n";
        return 1;
    }
    write_csv(file, report.stats);
    std::cout << "statistics written to results.csv\n";
    return 0;
}
