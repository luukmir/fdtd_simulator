cmake_minimum_required(VERSION 3.10)
project(FdtdSimulation)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fdtd_sim src/main.cpp src/solver.cpp)

target_include_directories(fdtd_sim PRIVATE include)
