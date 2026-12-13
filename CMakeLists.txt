cmake_minimum_required(VERSION 3.24)

project(Inventoria)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Inventoria main.cpp)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

target_link_libraries(Inventoria PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
)

# Copy icons next to the exe on every build
add_custom_target(copy_icons
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Icons"
        "$<TARGET_FILE_DIR:Inventoria>/Icons"
)
add_dependencies(Inventoria copy_icons)

find_package(SDL3_ttf CONFIG REQUIRED)

target_link_libraries(Inventoria PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_ttf::SDL3_ttf
)