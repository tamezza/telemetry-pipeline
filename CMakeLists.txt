cmake_minimum_required(VERSION 3.16)
project(telemetry_pipeline VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(telemetry src/main.cpp)
target_compile_options(telemetry PRIVATE -Wall -Wextra -Wpedantic)
