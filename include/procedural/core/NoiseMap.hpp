#pragma once

#include <vector>


namespace procedural {

class NoiseMap {
    private:
        int width;
        int height;

        std::vector<float> data;

    public:
        NoiseMap(int width, int height);

        int getWidth() const;
        int getHeight() const;

        float& at(int x, int y);
        const float& at(int x, int y) const;
        const std::vector<float>& getData() const;
    
    };
} 