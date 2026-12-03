
#include "../include/procedural/core/NoiseMap.hpp"
//#include "../include/procedural/core/Noise2D.hpp"
#include "../include/procedural/core/NoiseGenerator.hpp"
#include "../include/procedural/core/Perlin.hpp"

#include <iostream>
#include <iomanip>
#include <windows.h>
#include <array>
#include <algorithm>
#include <chrono>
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
using Clock = std::chrono::steady_clock;
int main(int, char**){
    SetConsoleOutputCP(CP_UTF8);
    procedural::Perlin noise(123);

    procedural::NoiseGenerator generator(0.08f);

    const auto start = Clock::now();

    procedural::NoiseMap noiseMap = generator.generateNoiseMap(noise, 180, 60);
    std::cout << std::fixed << std::setprecision(4);

    const auto end = Clock::now();

    const double generationTime = std::chrono::duration<double, std::milli>(end - start).count();

    const auto printStart = Clock::now();
    printNoiseMapAscii(noiseMap);
    const auto printEnd = Clock::now();

    const double printTime = std::chrono::duration<double, std::milli>(printEnd - printStart).count();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Noise generation time: " << generationTime << " ms\n";
    std::cout << "Noise printing time: " << printTime << " ms\n";

    return 0;

}
