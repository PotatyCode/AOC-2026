cmake_minimum_required(VERSION 3.20)

project(AdventOfCode LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)
add_subdirectory(day1)
add_subdirectory(day3)
add_subdirectory(day4)
