cmake_minimum_required(VERSION 3.23)

find_package(GTest REQUIRED)
find_package(spdlog CONFIG REQUIRED)
include(GoogleTest)

add_executable(GreeterAppTests test_app.cpp)
target_compile_features(GreeterAppTests PRIVATE cxx_std_20)
target_link_libraries(GreeterAppTests PRIVATE
  GreeterAppLogic
  spdlog::spdlog
  GTest::gtest
  GTest::gmock
  GTest::gtest_main
)

set(APP_TEST_WORKDIR "${CMAKE_CURRENT_BINARY_DIR}/workdir")
file(MAKE_DIRECTORY "${APP_TEST_WORKDIR}")

gtest_discover_tests(GreeterAppTests
  WORKING_DIRECTORY "${APP_TEST_WORKDIR}"
  PROPERTIES
    LABELS "app"
)

set(APP_RUN_WORKDIR "${CMAKE_CURRENT_BINARY_DIR}/app-run")
file(MAKE_DIRECTORY "${APP_RUN_WORKDIR}")

add_test(
  NAME GreeterAppRuns
  COMMAND GreeterApp
  WORKING_DIRECTORY "${APP_RUN_WORKDIR}"
)
set_tests_properties(GreeterAppRuns PROPERTIES
  LABELS "app"
  PASS_REGULAR_EXPRESSION "Hello from the Greeter class!"
)
