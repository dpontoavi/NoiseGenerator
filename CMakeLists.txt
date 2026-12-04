cmake_minimum_required(VERSION 3.10.0)
project(NoiseGenerator VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 CONFIG REQUIRED)

add_executable(NoiseGenerator
    src/main.cpp
    src/core/NoiseMap.cpp
    src/core/Perlin.cpp
    src/core/Simplex.cpp
    src/core/Fractal.cpp
    src/visualization/NoiseRenderer.cpp
    src/visualization/Renderer.cpp
    src/visualization/Application.cpp
    src/core/NoiseGenerator.cpp
    src/core/Ridged.cpp
    src/core/RidgedMultiFractal.cpp
 )

 target_include_directories(NoiseGenerator PRIVATE
   ${CMAKE_CURRENT_SOURCE_DIR}/include/procedural
 )
 target_link_libraries(NoiseGenerator PRIVATE SDL2::SDL2)
