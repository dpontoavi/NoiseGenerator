#include <SDL2/SDL.h>
#include "visualization/NoiseRenderer.hpp"

namespace visualization {
    NoiseRenderer::NoiseRenderer(SDL_Renderer* renderer) : renderer(renderer) {}

    void NoiseRenderer::render(const procedural::NoiseMap& noiseMap) {
        int width = noiseMap.getWidth();
        int height = noiseMap.getHeight();

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                float value = noiseMap.at(x, y);
                Uint8 color = static_cast<Uint8>(value * 255.0f);
                SDL_SetRenderDrawColor(renderer, color, color, color, 255);
                SDL_RenderDrawPoint(renderer, x, y);
            }
        }
    }
}