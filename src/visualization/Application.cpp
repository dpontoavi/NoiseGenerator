#include "visualization/Application.hpp"
#include "core/NoiseGenerator.hpp"
#include "core/Perlin.hpp"
#include "core/Ridged.hpp"
#include "core/RidgedMultiFractal.hpp"
#include "core/Fractal.hpp"

#include <iostream>
#include <random>
#include <algorithm>

namespace visualization {
    Application::Application() {}
    Application::~Application() {
        delete noiseMap;
        delete noiseRenderer;
        if (renderer) {
            SDL_DestroyRenderer(renderer);
        }
        if (window) {
            SDL_DestroyWindow(window);
        }
        SDL_Quit();
    }
    bool Application::initialize() {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            return false;
        }

        //noise section
        procedural::NoiseGenerator generator(0.008f);
        std::random_device rd;
        std::mt19937 rng(rd());
        std::uniform_int_distribution<uint32_t> dist(0, 1000000);
        procedural::Perlin perlinNoise(dist(rng));
        procedural::Ridged ridgedNoise(perlinNoise);
        procedural::Fractal fractalNoise(perlinNoise, 5, 0.5f, 2.0f);
        procedural::RidgedMultiFractal ridgedMultiFractalNoise(ridgedNoise, 5, 0.5f, 2.0f, 2.0f, 1.0f);
        noiseMap = new procedural::NoiseMap (generator.generateNoiseMap(fractalNoise, 800, 600)); 
            
        window = SDL_CreateWindow(
            "2D NoiseMap / HeightMap Generator",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            800, 600,
            SDL_WINDOW_SHOWN
        );
        if (!window) {
            std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
            return false;
        }
        renderer = SDL_CreateRenderer(window, 
            -1, 
            SDL_RENDERER_ACCELERATED
        );
        if (!renderer) {
            std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
            return false;
        }
        noiseRenderer = new NoiseRenderer(renderer);
        running = true;
        return true;
        
    }
    void Application::handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
    }
    void Application::render() {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        noiseRenderer->render(*noiseMap);

        SDL_RenderPresent(renderer);

        //std::cout << noiseMap->at(400, 300) << std::endl;
    }
    void Application::run() {
        if (!initialize()) {
            std::cerr << "Failed to initialize application." << std::endl;
            return;
        }
        while (running) {
            handleEvents();
            render();
            SDL_Delay(16); // Roughly 60 FPS
        }
    }

}