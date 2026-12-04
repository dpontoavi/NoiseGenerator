#include <SDL2/SDL.h>
#include "visualization/NoiseRenderer.hpp"

#include <algorithm>

namespace visualization {
    NoiseRenderer::NoiseRenderer(SDL_Renderer* renderer) : renderer(renderer) {}

    void NoiseRenderer::render(const procedural::NoiseMap& noiseMap) {
        int width = noiseMap.getWidth();
        int height = noiseMap.getHeight();

        float minValue = noiseMap.at(0, 0);
        float maxValue = noiseMap.at(0, 0);

        // Primeira passagem: encontrar os limites
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                float value = noiseMap.at(x, y);

                minValue = std::min(minValue, value);
                maxValue = std::max(maxValue, value);
            }
        }

        float range = maxValue - minValue;

        // Segunda passagem: renderizar
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                float value = noiseMap.at(x, y);

                float normalized = (value - minValue) / range;

                Uint8 color = static_cast<Uint8>(normalized * 255.0f);

                SDL_SetRenderDrawColor(
                    renderer,
                    color, color, color, 255
                );

                SDL_RenderDrawPoint(renderer, x, y);
            }
        }
    }
}