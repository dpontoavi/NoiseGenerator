#pragma once

#include "Noise2D.hpp"

namespace procedural {
    class Ridged : public Noise2D {
        private:
            const Noise2D& baseNoise;
        public:
            explicit Ridged(const Noise2D& baseNoise);

            float sample(float x, float y) const override;
    };
}