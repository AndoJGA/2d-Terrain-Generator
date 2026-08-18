#pragma once

#include <random>

struct TerrainConfig
{
    int width  = 128;
    int height = 128;

    unsigned int seed = std::random_device{}();

    double scale       = 0.05; // zoom level of the noise
    int    octaves     = 6;    // layers of detail
    double persistence  = 0.5;  // how much each octave contributes
    double lacunarity   = 2.0;  // how much detail grows per octave

    double offsetX = 0.0;
    double offsetY = 0.0;

    bool   useIslandFalloff = true;
};