#include "../../include/procedural/core/Ridged.hpp"

#include <cmath>
#include <algorithm>

namespace procedural {

    Ridged::Ridged(const Noise2D& baseNoise) : baseNoise(baseNoise) {}

    float Ridged::sample(float x, float y) const {
        float value = baseNoise.sample(x, y);
        float ridge = 1.0f - std::abs(value);
        return std::max(0.0f, ridge);
    }

}