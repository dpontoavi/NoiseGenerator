#include "../../include/procedural/core/NoiseMap.hpp"
#include <stdexcept>

namespace procedural {

    std::size_t checkedArea(int width, int height) {
        if (width <= 0 || height <= 0) {
            throw std::invalid_argument("Width and height must be positive integers");
        }
        return static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    }

    NoiseMap::NoiseMap(int width, int height) : 
        width(width), 
        height(height), 
        data(checkedArea(width, height), 0.0f) {}

    int NoiseMap::getWidth() const {
        return width;
    }

    int NoiseMap::getHeight() const {
        return height;
    }

    float& NoiseMap::at(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Coordinates out of bounds");
        }
        return data[static_cast<std::size_t>(y) * width + x];
    }

    const float& NoiseMap::at(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Coordinates out of bounds");
        }
        return data[static_cast<std::size_t>(y) * width + x];
    }

    const std::vector<float>& NoiseMap::getData() const {
        return data;
    }
}