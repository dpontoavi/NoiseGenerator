#pragma once
#include <SDL2/SDL.h>
#include "core/NoiseMap.hpp"

namespace visualization {
    class NoiseRenderer {
        public:
        explicit NoiseRenderer(SDL_Renderer* renderer);

        void render(const procedural::NoiseMap& noiseMap);
        private:
        SDL_Renderer* renderer;
    };
}
