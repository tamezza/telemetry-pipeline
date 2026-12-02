# telemetry-pipeline
![CI](https://github.com/tamezza/telemetry-pipeline/actions/workflows/ci.yml/badge.svg)

A multithreaded sensor telemetry pipeline in C++17. Simulated sensors produce
measurements in their own threads, a bounded thread-safe queue carries them to
a processing stage, and per-sensor statistics are written to a CSV file.

The project runs on a PC with simulated sensors. It reproduces the software
architecture of a data acquisition chain: fixed-capacity buffering, no
allocation after start-up, and explicit handling of a full queue.

## Architecture

```mermaid
flowchart LR
    T["TemperatureSensor<br/>(thread)"] --> Q
    P["PressureSensor<br/>(thread)"] --> Q
    Q["ThreadSafeQueue<br/>(RingBuffer inside)"] --> C["Processor<br/>(consumer thread)"]
    C --> W["CSV writer"] --> F[("results.csv")]
```

| Component | Role |
|---|---|
| `Sensor` | Interface implemented by every sensor |
| `RingBuffer<T>` | Fixed-capacity FIFO storage, allocated once |
| `ThreadSafeQueue<T>` | Ring buffer protected by a mutex, with a blocking pop and a close operation |
| `Processor` | Rejects non-finite values and keeps running statistics per sensor |
| `Pipeline` | Owns the components, starts the threads and stops them in order |

## Build and run

Requirements: CMake 3.21 or newer and a C++17 compiler (tested with GCC 13 and AppleClang 17). 
GoogleTest is downloaded automatically by CMake.

```bash
cmake --preset debug
cmake --build --preset debug
./build/telemetry
```

The program runs for two seconds, prints a summary and writes `results.csv`:

```
produced:  351
processed: 351
dropped:   0
rejected:  0
```

```
sensor_id,count,min,max,mean
press-1,176,1010.124,1015.940,1013.095
temp-1,175,14.755,25.514,20.247
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```

22 unit and integration tests written with GoogleTest. The pipeline tests
check that every measurement is accounted for:
`produced == processed + dropped`.

## Sanitizers

The build has an option to enable a sanitizer, each in its own build folder:

```bash
cmake -S . -B build-tsan -DCMAKE_BUILD_TYPE=Debug -DTELEMETRY_SANITIZE=thread
cmake --build build-tsan && ./build-tsan/unit_tests
```

Accepted values are `address`, `thread` and `undefined`. The test suite runs
clean under AddressSanitizer and ThreadSanitizer.

## Design notes

- **Ownership**: resources are held by `std::unique_ptr`; `RingBuffer` is
  movable and not copyable (rule of five).
- **Concurrency**: one mutex and one condition variable in the queue;
  `std::atomic` for the run flag and the counters.
- **Shutdown order**: stop the producers, join them, close the queue, then
  join the consumer, so that nothing in flight is lost.
- **Full queue**: a sensor never blocks; the measurement is dropped and counted.
- **Warnings**: `-Wall -Wextra -Wpedantic -Werror` on all project targets.

## Roadmap

- Version 1 (this repository): PC application with simulated sensors.
- Version 2 (planned): the same core on a microcontroller with a real sensor, replacing only the sensor layer.

## License

Released under the MIT License. See [LICENSE](LICENSE).

## Author

Thiziri Amezza  
[GitHub](https://github.com/tamezza) · [LinkedIn](https://www.linkedin.com/in/amezzathiziri)
