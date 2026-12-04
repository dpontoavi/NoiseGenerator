
#include "Noise2D.hpp"
#include <array>
#include <cstdint>

namespace procedural {
    class Perlin : public Noise2D {
        private:
        std::array<int, 512> permutation{};

        static float fade(float t);
        static float lerp(float a, float b, float t);
        static float grad(int hash, float x, float y);

        public:
        explicit Perlin(uint32_t seed = 0);
        float sample(float x, float y) const override;
    };
}