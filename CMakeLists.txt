cmake_minimum_required(VERSION 3.22)
project(HMAC VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    "$<$<CONFIG:Debug>:-Wall>"
    "$<$<CONFIG:Debug>:-Wextra>"
    "$<$<CONFIG:Debug>:-pg>"
)
add_link_options(
    "$<$<CONFIG:Debug>:-pg>"
)

find_package(OpenSSL REQUIRED)

option(BUILD_TESTS      "Build tests"                OFF)
option(BUILD_EXAMPLE    "Build example program"       OFF)
option(ENABLE_COVERAGE  "Enable gcov/lcov coverage"   OFF)

if(BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(src)

if(BUILD_TESTS)
    add_subdirectory(test)
endif()