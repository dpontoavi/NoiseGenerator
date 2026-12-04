#include "visualization/Application.hpp"
#include "core/NoiseGenerator.hpp"
#include "core/Perlin.hpp"

#include <iostream>

namespace visualization {
    Application::Application() {}
    Application::~Application() {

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
        noiseRenderer = new NoiseRenderer(renderer);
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
        // Rendering code would go here
        SDL_RenderPresent(renderer);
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