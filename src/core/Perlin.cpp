#include "../../include/procedural/core/Perlin.hpp"

#include <array>
#include <cmath>
#include <numeric>
#include <random>
#include <algorithm>

namespace procedural {
    Perlin::Perlin(uint32_t seed) {
        std::array<int, 256> values{};

        std::iota(values.begin(), values.end(), 0);
        std::mt19937 generator(seed);
        std::shuffle(values.begin(), values.end(), generator);

        for (int i = 0; i < 512; ++i) {
            permutation[i] = values[i % 256];
        }
    }

    float Perlin::fade(float t) {
        //uses quintic polynomial to smooth the interpolation
        return t * t * t * (t * (t * 6 - 15) + 10);
    }

    float Perlin::lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

    float Perlin::grad(int hash, float x, float y) {
        constexpr float diagonal = 0.70710678118f; // 1/sqrt(2)
        switch (hash & 7) {
            case 0: return x;
            case 1: return -x;
            case 2: return y;
            case 3: return -y;
            case 4: return diagonal * (x + y);
            case 5: return diagonal * (-x + y);
            case 6: return diagonal * (x - y);
            case 7: return diagonal * (-x - y);
            default: return 0.0f; // Should never happen (hopefully)
        }
    }

    float Perlin::sample(float x, float y) const {
        const int xi = static_cast<int>(std::floor(x)) & 255;
        const int yi = static_cast<int>(std::floor(y)) & 255;

        const float xf = x - std::floor(x);
        const float yf = y - std::floor(y);

        const int aa = permutation[permutation[xi] + yi];
        const int ab = permutation[permutation[xi] + yi + 1];
        const int ba = permutation[permutation[xi + 1] + yi];
        const int bb = permutation[permutation[xi + 1] + yi + 1];

        const float u = fade(xf);
        const float v = fade(yf);

        const float bottom = lerp(
            grad(aa, xf, yf),
            grad(ba, xf - 1.0f, yf),
            u
        );
        const float top = lerp(
            grad(ab, xf, yf - 1.0f),
            grad(bb, xf - 1.0f, yf - 1.0f),
            u
        );
        return lerp(bottom, top, v);
    }
}