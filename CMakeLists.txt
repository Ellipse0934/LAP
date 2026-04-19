cmake_minimum_required(VERSION 3.20)
project(lap)

add_library(matrix INTERFACE)
target_include_directories(matrix INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(tests)
#add_subdirectory(benchmarks)

