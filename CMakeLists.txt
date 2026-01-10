cmake_minimum_required(VERSION 3.10)
project(FDTD_SIMULATOR)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES_1D
    src/main.cpp
    src/core/solver.cpp
    src/models/source.cpp
    src/models/material.cpp
)

add_executable(fdtd_1d ${SOURCES_1D})
