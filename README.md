# NoiseGenerator

NoiseGenerator is a C++20 project for generating 2D procedural noise maps and displaying them as grayscale images in an SDL2 window. It includes a small noise-generation library and a real-time visualizer.

## Features

- **Seeded 2D Perlin noise.** The Perlin implementation accepts a seed, so a given seed produces a repeatable noise field.
- **Fractal (multi-octave) noise.** Combines samples at increasing frequencies and decreasing amplitudes. Octaves, persistence, and lacunarity can be configured.
- **Ridged noise.** Transforms a base noise field into ridge-like values.
- **Ridged multi-fractal noise.** Combines ridges across octaves, with configurable persistence, lacunarity, gain, and offset.
- **Noise maps.** Samples a noise function over a width and height at a configurable frequency, storing the result in a bounds-checked 2D map.
- **SDL2 visualization.** Displays the current map in an 800 × 600 window, mapping its value range to grayscale. Close the window to exit.

The GUI currently generates a new random seed on startup and displays five-octave fractal Perlin noise. The other noise variants are available as C++ classes but are not selectable through the GUI.

## Example output

The following images were supplied with the project request:

![Noise example 1](assets/screenshots/noise-example-1.png)

![Noise example 2](assets/screenshots/noise-example-2.png)

![Noise example 3](assets/screenshots/noise-example-3.png)

## Requirements

- A C++20 compiler
- CMake 3.10 or newer (CMake 3.27 or newer to use the included version 8 preset)
- SDL2 with its CMake package configuration available to CMake
- A supported build tool, such as Ninja

### Windows (MSYS2 UCRT64)

The included `stdcompiler` CMake preset is configured for GCC/G++ and Ninja installed under `C:\msys64\ucrt64`. In an MSYS2 UCRT64 terminal, install the toolchain and SDL2 if needed:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2
```

From the repository root, configure and build:

```bash
cmake --preset stdcompiler
cmake --build out/build/stdcompiler
```

Run the application from the same UCRT64 terminal so the SDL2 runtime libraries can be found:

```bash
./out/build/stdcompiler/NoiseGenerator.exe
```

If MSYS2 is installed in a different location, either adjust the compiler paths in `CMakePresets.json` or configure CMake with your installed compiler and generator instead.

### Other platforms

Install a C++20 toolchain and the SDL2 development package for your platform, making sure SDL2's CMake package config is discoverable. Then configure, build, and run from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Run the resulting `NoiseGenerator` executable (on Windows, `NoiseGenerator.exe`). The exact executable location depends on the selected CMake generator and configuration.

## Project layout

```text
include/procedural/core/           Noise interfaces, map, and noise algorithms
include/procedural/visualization/  SDL2 application and renderer interfaces
src/core/                          Noise-generation implementations
src/visualization/                 Window, event loop, and grayscale renderer
assets/screenshots/                Example noise images
src/main.cpp                       Application entry point
CMakeLists.txt                     Build target and SDL2 dependency
CMakePresets.json                  MSYS2 UCRT64/Ninja configure preset
```

## Notes

- The GUI uses a fixed map size and frequency; changing these or selecting another algorithm currently requires editing `src/visualization/Application.cpp`.
- Noise generation and map classes can also be used independently of the SDL2 visualizer.
- Simplex, interpolation, and math utility source/header files are currently empty placeholders; they are not implemented features.
- No test target is currently configured in CMake.
