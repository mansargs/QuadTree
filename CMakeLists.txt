cmake_minimum_required(VERSION 3.10)

project(Quadtree LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(quadtree src/main.cpp)

target_include_directories(quadtree PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

target_link_libraries(quadtree PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)
