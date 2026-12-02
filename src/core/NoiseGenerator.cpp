#include "../../include/procedural/core/NoiseGenerator.hpp"
#include "../../include/procedural/core/NoiseMap.hpp"
#include <stdexcept>
#include <cmath>

namespace procedural {

    NoiseGenerator::NoiseGenerator(float frequency) 
        : frequency(frequency) 
        {
            if (!std::isfinite(frequency) || frequency <= 0.0f) {
                throw std::invalid_argument("Frequency must be a positive finite value.");
            }
        }

    NoiseMap NoiseGenerator::generateNoiseMap(
        const Noise2D& noise,
        int width,
        int height

    ) const {
        NoiseMap noiseMap(width, height);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const float sampleX = x * frequency;
                const float sampleY = y * frequency;
                noiseMap.at(x, y) = noise.sample(sampleX, sampleY);
            }
        }
        return noiseMap;
    }

}