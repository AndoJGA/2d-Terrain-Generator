#pragma once

#include <vector>
#include "PerlinNoise.h"
#include "TerrainConfig.h"

class HeightMap {
    public:
        HeightMap(const TerrainConfig& config);

        double at(int x, int y) const;

        int getWidth() const  { return width; }
        int getHeight() const { return height; }

    private:
        int width;
        int height;
        std::vector<double> values;
};