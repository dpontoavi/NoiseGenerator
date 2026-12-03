#include "../../include/procedural/core/Fractal.hpp"
#include <stdexcept>
#include <cmath>

namespace procedural {
    
    Fractal::Fractal(
        const Noise2D& baseNoise,
        int octaves,
        float persistence,
        float lacunarity
    ) :
    baseNoise(baseNoise),
    octaves(octaves),
    persistence(persistence),
    lacunarity(lacunarity) {
        if (octaves <= 0) {
            throw std::invalid_argument("Octaves must be a positive integer.");
        }
        if (!std::isfinite(persistence) || persistence < 0.0f || persistence > 1.0f) {
            throw std::invalid_argument("Persistence must be a finite value between 0 and 1.");
        }
        if (!std::isfinite(lacunarity) || lacunarity <= 0.0f) {
            throw std::invalid_argument("Lacunarity must be a positive finite value.");
        }

    }

    float Fractal::sample(float x, float y) const {
        float total = 0.0f;
        float frequency = 1.0f;
        float amplitude = 1.0f;
        float maxAmplitude = 0.0f;

        for (int i = 0; i < octaves; ++i) {
            total += baseNoise.sample(x * frequency, y * frequency) * amplitude;
            maxAmplitude += amplitude;

            amplitude *= persistence;
            frequency *= lacunarity;
        }

        return total / maxAmplitude;
    }
}