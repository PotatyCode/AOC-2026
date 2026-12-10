cmake_minimum_required(VERSION 3.20)

project(day1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to Debug
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g3")

# Compiler warnings
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

# Executable
add_executable(main main.cpp)

# Output executable in the source directory
set_target_properties(main PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Copy input files to build directory
configure_file(input.txt input.txt COPYONLY)
