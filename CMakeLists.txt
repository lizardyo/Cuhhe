cmake_minimum_required(VERSION 3.20)
project(ReSkateMemoryOptimizer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
add_library(ReSkateMemoryOptimizer SHARED
    src/dllmain.cpp
    include/MemoryOptimizer.h
)

target_include_directories(ReSkateMemoryOptimizer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Windows process memory API library
target_link_libraries(ReSkateMemoryOptimizer PRIVATE psapi)

# Optimize for speed, low latency, and minimal binary size
if (MSVC)
    target_compile_options(ReSkateMemoryOptimizer PRIVATE /W4 /O2 /Oi /Gy)
    target_link_options(ReSkateMemoryOptimizer PRIVATE /OPT:REF /OPT:ICF)
endif()
