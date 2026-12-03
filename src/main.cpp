
#include "../include/procedural/core/NoiseMap.hpp"
#include "../include/procedural/core/Fractal.hpp"
#include "../include/procedural/core/NoiseGenerator.hpp"
#include "../include/procedural/core/Perlin.hpp"
#include "../include/procedural/core/Ridged.hpp"

#include <iostream>
#include <iomanip>
#include <windows.h>
#include <array>
#include <algorithm>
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

int main(int, char**){
    SetConsoleOutputCP(CP_UTF8);
    procedural::Perlin noise(123);
    
    procedural::Ridged ridgedNoise(noise);

    procedural::NoiseGenerator generator(0.08f);

    procedural::NoiseMap noiseMap = generator.generateNoiseMap(ridgedNoise, 180, 60);
    procedural::NoiseMap fractalNoiseMap = generator.generateNoiseMap(procedural::Fractal(noise, 5, 0.5f, 2.0f), 180, 60);
    procedural::NoiseMap fractalRidgedNoiseMap = generator.generateNoiseMap(procedural::Fractal(ridgedNoise, 5, 0.5f, 2.0f), 180, 60);
    std::cout << std::fixed << std::setprecision(4);

    printNoiseMapAscii(noiseMap);
    printNoiseMapAscii(fractalNoiseMap);
    printNoiseMapAscii(fractalRidgedNoiseMap);

    return 0;

}
