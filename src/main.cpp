
#include "../include/procedural/core/NoiseMap.hpp"
#include "../include/procedural/core/Fractal.hpp"
#include "../include/procedural/core/NoiseGenerator.hpp"
#include "../include/procedural/core/Perlin.hpp"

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
    procedural::Fractal fBm0(
        noise,
        3,
        0.5f,
        2.0f
    );
    procedural::Fractal fBm1(
        noise,
        5,
        0.5f,
        2.0f
    );
    procedural::Fractal fBm2(
        noise,
        8,
        0.5f,
        2.0f
    );
    procedural::NoiseGenerator generator(0.08f);

    std::cout << std::fixed << std::setprecision(4);

    procedural::NoiseMap map0 = generator.generateNoiseMap(fBm0, 180, 60);
    std::cout << "fBm with 3 octaves:\n";
    printNoiseMapAscii(map0);
    procedural::NoiseMap map1 = generator.generateNoiseMap(fBm1, 180, 60);
    std::cout << "\nfBm with 5 octaves:\n";
    printNoiseMapAscii(map1);
    procedural::NoiseMap map2 = generator.generateNoiseMap(fBm2, 180, 60);
    std::cout << "\nfBm with 8 octaves:\n";
    printNoiseMapAscii(map2);

    return 0;

}
