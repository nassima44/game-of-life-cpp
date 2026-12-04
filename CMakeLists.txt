# Pour compiler sous Windows avec Visual Studio (sous Linux : make)

cmake_minimum_required(VERSION 3.20)

project(GameOfLife)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS
    Graphics
    Window
    System
)

file(GLOB SOURCES src/*.cpp)

add_executable(GameOfLife ${SOURCES})

target_link_libraries(GameOfLife PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
