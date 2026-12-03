#pragma once

#include "Noise2D.hpp"

namespace procedural {
    class Fractal : public Noise2D {
        private:
            const Noise2D& baseNoise;
            int octaves;
            float persistence;
            float lacunarity;
        public:
            Fractal(
                const Noise2D& baseNoise,
                int octaves = 5,
                float persistence = 0.5f,
                float lacunarity = 2.0f
            );

            float sample(float x, float y) const override;
    };
}