cmake_minimum_required(VERSION 3.23)
project(GreeterConsumer LANGUAGES CXX)

# Point CMAKE_PREFIX_PATH at a prefix produced by:
#   cmake --install build/release --prefix <prefix> --component Development
find_package(GreeterLib CONFIG REQUIRED)

add_executable(consume main.cpp)
target_compile_features(consume PRIVATE cxx_std_17)
target_link_libraries(consume PRIVATE Greeter::Lib)
