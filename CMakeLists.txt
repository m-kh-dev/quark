cmake_minimum_required(VERSION 3.20)

project(quark)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../bin )

add_executable(quark src/main.cpp)