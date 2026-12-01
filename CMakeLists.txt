cmake_minimum_required(VERSION 3.16)
project(telemetry_pipeline VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(telemetry_core src/temperature_sensor.cpp)
target_include_directories(telemetry_core PUBLIC include)
target_compile_options(telemetry_core PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(telemetry src/main.cpp)
target_link_libraries(telemetry PRIVATE telemetry_core)

include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests tests/temperature_sensor_test.cpp)
target_link_libraries(unit_tests PRIVATE telemetry_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(unit_tests)
