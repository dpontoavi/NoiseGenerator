#pragma once

namespace procedural {
    class Noise2D {
        public:
            virtual ~Noise2D() = default;

            virtual float sample(float x, float y) const = 0;
    };
}