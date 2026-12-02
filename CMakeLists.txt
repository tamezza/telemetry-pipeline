cmake_minimum_required(VERSION 3.16)
project(telemetry_pipeline VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(TELEMETRY_SANITIZE "" CACHE STRING "Sanitizer to enable: address, thread or undefined")
if(TELEMETRY_SANITIZE)
  add_compile_options(-fsanitize=${TELEMETRY_SANITIZE} -fno-omit-frame-pointer)
  add_link_options(-fsanitize=${TELEMETRY_SANITIZE})
endif()

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic -Werror)
add_library(telemetry_core
  src/temperature_sensor.cpp
  src/pressure_sensor.cpp
  src/processor.cpp
  src/csv_writer.cpp
  src/pipeline.cpp)
target_include_directories(telemetry_core PUBLIC include)
find_package(Threads REQUIRED)
target_link_libraries(telemetry_core PUBLIC Threads::Threads)
target_link_libraries(telemetry_core PRIVATE project_warnings)

add_executable(telemetry src/main.cpp)
target_link_libraries(telemetry PRIVATE telemetry_core project_warnings)

include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests
  tests/temperature_sensor_test.cpp
  tests/ring_buffer_test.cpp
  tests/thread_safe_queue_test.cpp
  tests/sensor_test.cpp
  tests/processor_test.cpp
  tests/csv_writer_test.cpp
  tests/pipeline_test.cpp)
target_link_libraries(unit_tests PRIVATE telemetry_core GTest::gtest_main project_warnings)
include(GoogleTest)
gtest_discover_tests(unit_tests)
