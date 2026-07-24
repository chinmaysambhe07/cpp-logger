cmake_minimum_required(VERSION 3.10)
project(cpp-logger-example)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(cpp-logger-example src/main.cpp)

# Include directories
target_include_directories(cpp-logger-example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)