#include "HeightMap.h"
#include <algorithm>
#include <cmath>

HeightMap::HeightMap(const TerrainConfig& config)
    : width(config.width), height(config.height)
{
    PerlinNoise pn(config.seed);
    values.resize(width * height);

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            double n = pn.sample2D(x, y, config.scale,
                                    config.offsetX, config.offsetY,
                                    config.octaves, config.persistence,
                                    config.lacunarity);

            // Apply Land Bias modifier
            n = std::clamp(n + config.landBias, 0.0, 1.0);

            if (config.useIslandFalloff)
            {
                double nx = (x / (double)(width - 1)) * 2.0 - 1.0;
                double ny = (y / (double)(height - 1)) * 2.0 - 1.0;
                double dist = std::sqrt(nx * nx + ny * ny) / std::sqrt(2.0);
                double falloff = dist * dist * dist;

                n = std::clamp(n - falloff, 0.0, 1.0);
            }

            values[y * width + x] = n;
        }
    }
}

HeightMap::HeightMap(int w, int h, const std::vector<double>& rawData)
    : width(w), height(h), values(rawData) {}

double HeightMap::at(int x, int y) const
{
    return values[y * width + x];
}