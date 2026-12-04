#pragma once
#include "Noise2D.hpp"

namespace procedural {
class RidgedMultiFractal : public Noise2D {
    private:
        const Noise2D& baseNoise;
        int octaves;
        float persistence;
        float lacunarity;
        float gain;
        float offset;

    public:
        RidgedMultiFractal(
            const Noise2D& baseNoise,
            int octaves = 5,
            float persistence = 0.5f,
            float lacunarity = 2.0f,
            float gain = 2.0f,
            float offset = 1.0f
        );

        float sample(float x, float y) const override;

    };
}