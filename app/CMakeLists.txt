cmake_minimum_required(VERSION 3.23)

# Library under test. The executable below is only the process entry point.
add_library(GreeterAppLogic src/run.cpp)
add_library(Greeter::App ALIAS GreeterAppLogic)

target_compile_features(GreeterAppLogic PUBLIC cxx_std_20)

find_package(spdlog CONFIG REQUIRED)

target_link_libraries(GreeterAppLogic
  PUBLIC GreeterLib
  PRIVATE spdlog::spdlog
)

target_sources(GreeterAppLogic PUBLIC
  FILE_SET HEADERS
  BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
  FILES "${CMAKE_CURRENT_SOURCE_DIR}/include/app/run.h"
)

add_executable(GreeterApp src/main.cpp)
target_compile_features(GreeterApp PRIVATE cxx_std_20)
target_link_libraries(GreeterApp PRIVATE GreeterAppLogic)

# Shared spdlog/fmt are installed to lib/ on Linux and macOS, and next to the
# executable on Windows. The rpath lets the installed program load that copy.
if(APPLE)
  set(GREETER_APP_INSTALL_RPATH "@loader_path/../lib")
else()
  set(GREETER_APP_INSTALL_RPATH "$ORIGIN/../lib")
endif()
set_target_properties(GreeterApp PROPERTIES
  INSTALL_RPATH "${GREETER_APP_INSTALL_RPATH}"
)

include(GNUInstallDirs)

# End-user package: the executable, plus shared spdlog/fmt when the link is
# not fully static. Platform libraries match the exclude regex and are left
# out; a dependency that also matches an include regex is kept.
# DLL platforms install those dependencies with the RUNTIME group. Linux and
# macOS install them with the LIBRARY group.
# Apple also requires a FRAMEWORK destination whenever RUNTIME_DEPENDENCIES
# is set, even when this executable has no frameworks of its own.
if(APPLE)
  install(
    TARGETS GreeterApp
    RUNTIME_DEPENDENCIES
      PRE_INCLUDE_REGEXES [[.*fmt.*]] [[.*spdlog.*]]
      PRE_EXCLUDE_REGEXES [[.*]]
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
      COMPONENT Application
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
      COMPONENT Application
    FRAMEWORK DESTINATION ${CMAKE_INSTALL_LIBDIR}
      COMPONENT Application
  )
else()
  install(
    TARGETS GreeterApp
    RUNTIME_DEPENDENCIES
      PRE_INCLUDE_REGEXES [[.*fmt.*]] [[.*spdlog.*]]
      PRE_EXCLUDE_REGEXES [[.*]]
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
      COMPONENT Application
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
      COMPONENT Application
  )
endif()
