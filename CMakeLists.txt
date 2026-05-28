cmake_minimum_required(VERSION 3.20)
project(EcoMision)

set(CMAKE_CXX_STANDARD 17)

add_executable(EcoMision src/main.cpp)
target_include_directories(EcoMision PRIVATE src)
