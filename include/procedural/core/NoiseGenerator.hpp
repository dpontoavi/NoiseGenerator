#pragma once

#include "NoiseMap.hpp"
#include "Noise2D.hpp"

namespace procedural {

    class NoiseGenerator {
        private: 
            float frequency;
        public:
            explicit NoiseGenerator(float frequency = 0.01f);

            NoiseMap generateNoiseMap(
                const Noise2D& noise,
                int width, 
                int height
            ) const;
    };

}