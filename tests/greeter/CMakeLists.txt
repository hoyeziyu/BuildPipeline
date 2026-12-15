cmake_minimum_required(VERSION 3.23)

find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(GreeterLibTests test_greeter.cpp)
target_compile_features(GreeterLibTests PRIVATE cxx_std_20)
target_link_libraries(GreeterLibTests PRIVATE
  GreeterLib
  GTest::gtest
  GTest::gtest_main
)

gtest_discover_tests(GreeterLibTests
  PROPERTIES
    LABELS "library"
)

# The stack-use-after-return sample is undefined behavior. It is only built
# for the Sanitize configuration, and it is labeled so the default ctest
# preset does not run it. Run it with: ctest -L asan-demo --output-on-failure
if(CMAKE_BUILD_TYPE STREQUAL "Sanitize")
  add_executable(GreeterASanDemo test_asan.cpp)
  target_compile_features(GreeterASanDemo PRIVATE cxx_std_20)
  target_link_libraries(GreeterASanDemo PRIVATE
    GTest::gtest
    GTest::gtest_main
  )
  add_test(NAME ASanStackUseAfterReturn COMMAND GreeterASanDemo)
  set_tests_properties(ASanStackUseAfterReturn PROPERTIES
    LABELS "asan-demo"
    ENVIRONMENT "ASAN_OPTIONS=detect_stack_use_after_return=1:symbolize=1"
  )
endif()
