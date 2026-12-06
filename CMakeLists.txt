cmake_minimum_required(VERSION 4.1)

project(NeuralEngine
	VERSION 0.0.1
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)

option(NEURAL_BUILD_DESKTOP "Build Qt desktop applicaton" ON)
option(NEURAL_BUILD_CLI "Build command line application" ON)
option(NEUAL_BUILD_TRAINERS "Build training executables" OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

find_package(GTest REQUIRED)

# Libraries
add_subdirectory(libraries)

# Applications
add_subdirectory(application)

# tests
# add_subdirectory(tests)
