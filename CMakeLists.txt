cmake_minimum_required(VERSION 3.10)
project(RabbitHolePathfinding VERSION 1.0)

# Enforce C++23 standard (good for modern C++ features)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set the default build type to Release if none is specified.
# This is CRITICAL for the empirical complexity analysis. 
# It automatically applies the -O3 optimization flag to run the algorithms at maximum CPU speed.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Tell CMake where to find our header (.hpp) files
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Gather our core source files
# Added src/Menu.cpp so the linker can find the interface logic
set(CORE_SOURCES
    src/Grid.cpp
    src/MazeSolver.cpp
    src/Menu.cpp
)

# ---------------------------------------------------------
# TARGET 1: Main Executable
# ---------------------------------------------------------
add_executable(rabbit_hole src/main.cpp ${CORE_SOURCES})

# ---------------------------------------------------------
# TARGET 2: Doxygen Documentation
# ---------------------------------------------------------
find_package(Doxygen)
if (DOXYGEN_FOUND)
    # We assume you have a 'Doxyfile' in your root directory
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating API documentation with Doxygen"
        VERBATIM
    )
else()
    message(STATUS "Doxygen not found. 'docs' target will not be created.")
endif()