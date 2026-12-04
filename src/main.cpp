#define SDL_MAIN_HANDLED
#include "core/NoiseMap.hpp"
#include "core/Fractal.hpp"
#include "core/NoiseGenerator.hpp"
#include "core/Perlin.hpp"
#include "core/Ridged.hpp"
#include "core/RidgedMultiFractal.hpp"
#include "visualization/Application.hpp"

#include <iostream>
#include <iomanip>
#include <windows.h>
#include <array>
#include <algorithm>
#include <SDL2/SDL.h>
/*
class TestNoise2D : public procedural::Noise2D {
    public:
        float sample(float x, float y) const override {
            return (x + y);
        }
};

 make a proper testnoise function before SDL2*/

 void printNoiseMapAscii(const procedural::NoiseMap& map) { // now THIS is a proper visualization B-)
    const auto& data = map.getData();

    const auto [minIt, maxIt] = std::minmax_element(
        data.begin(),
        data.end()
    );

    const float minValue = *minIt;
    const float maxValue = *maxIt;

    constexpr std::array<const char*, 7> shades = {
    " ", "░", "▒", "▓", "█", "█", "█"
    };

    for (int y = 0; y < map.getHeight(); ++y) {
        for (int x = 0; x < map.getWidth(); ++x) {
            const float value = map.at(x, y);

            float normalized;

            if (maxValue == minValue) {
                normalized = 0.5f;
            } else {
                normalized = (value - minValue) /
                             (maxValue - minValue);
            }

            const int index = std::min(
                static_cast<int>(normalized * 6.0f),
                6
            );

            std::cout << shades[index];
        }

        std::cout << '\n';
    }
}

int main(int argc, char* argv[]){
    /*
    SetConsoleOutputCP(CP_UTF8);
    procedural::Perlin noise(123);
    
    procedural::RidgedMultiFractal ridgedNoise(noise,
        5, 
        0.5f, 
        2.0f, 
        2.0f, 
        1.0f);

    procedural::NoiseGenerator generator(0.08f);

    procedural::NoiseMap noiseMap = generator.generateNoiseMap(ridgedNoise, 180, 60);
    procedural::NoiseMap noiseMap2 = generator.generateNoiseMap(procedural::Fractal(procedural::Ridged(noise), 5, 0.5f, 2.0f), 180, 60);
    std::cout << std::fixed << std::setprecision(4);

    printNoiseMapAscii(noiseMap);
    printNoiseMapAscii(noiseMap2);
    return 0;


    */
    SDL_SetMainReady();

    visualization::Application app;
    app.run();
    return 0;
}
