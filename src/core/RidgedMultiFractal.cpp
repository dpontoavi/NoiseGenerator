
#include "../../include/procedural/core/RidgedMultiFractal.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace procedural {
    RidgedMultiFractal::RidgedMultiFractal(
        const Noise2D& baseNoise,
        int octaves,
        float persistence,
        float lacunarity,
        float gain,
        float offset
    ) :
        baseNoise(baseNoise),
        octaves(octaves),
        persistence(persistence),
        lacunarity(lacunarity),
        gain(gain),
        offset(offset)
    {
        if (octaves <=0) {
            throw std::invalid_argument("Octaves must be a positive integer.");
        }
        if (!std::isfinite(persistence) || persistence < 0.0f || persistence > 1.0f) {
            throw std::invalid_argument("Persistence must be a finite value between 0 and 1.");
        }
        if (!std::isfinite(lacunarity) || lacunarity <= 0.0f) {
            throw std::invalid_argument("Lacunarity must be a positive finite value.");
        }
        if (!std::isfinite(gain) || gain <= 0.0f) {
            throw std::invalid_argument("Gain must be a positive finite value.");
        }
        if (!std::isfinite(offset) || offset < 0.0f) {
            throw std::invalid_argument("Offset must be a finite value.");
        }
        
    }
    float RidgedMultiFractal::sample(float x, float y) const {
        float total = 0.0f;
        float frequency = 1.0f;
        float amplitude = 1.0f;
        float weight = 1.0f;
        float maxAmplitude = 0.0f;

        for (int i = 0; i < octaves; ++i) {
            float value = baseNoise.sample(x * frequency, y * frequency);
            float ridge = std::max(0.0f, offset - std::abs(value));
            float signal = ridge * ridge;
            signal *= weight;
            total += signal * amplitude;
            maxAmplitude += amplitude;

            weight = std::clamp(signal * gain, 0.0f, 1.0f);

            amplitude *= persistence;
            frequency *= lacunarity;
        }

        return total / maxAmplitude * gain;
    }
}