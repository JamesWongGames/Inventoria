cmake_minimum_required(VERSION 3.24)

project(Inventoria)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Inventoria main.cpp)
find_package(SDL3 CONFIG REQUIRED)

target_link_libraries(Inventoria PRIVATE SDL3::SDL3)