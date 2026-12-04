#pragma once
#include <SDL2/SDL.h>
#include "NoiseRenderer.hpp"

namespace visualization {
    class Application {
        public:
            Application();
            ~Application();

            void run();

        private:
            bool initialize();
            void handleEvents();
            void render();

            SDL_Window* window = nullptr;
            SDL_Renderer* renderer = nullptr;

            NoiseRenderer* noiseRenderer = nullptr;
            procedural::NoiseMap* noiseMap = nullptr;
            
            bool running = false;
    };
}