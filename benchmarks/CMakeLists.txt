cmake_minimum_required(VERSION 3.23)

find_package(benchmark CONFIG REQUIRED)

add_executable(GreeterBenchmarks bench_main.cpp)

target_link_libraries(GreeterBenchmarks PRIVATE
  GreeterLib
  benchmark::benchmark
)

# Not part of the unit-test presets. Run with: ctest -L benchmark
add_test(
  NAME GreeterBenchmarks
  COMMAND GreeterBenchmarks --benchmark_min_time=0.05
)
set_tests_properties(GreeterBenchmarks PROPERTIES LABELS "benchmark")