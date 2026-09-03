#pragma once
#include <random>

enum ColorPreset { PRESET_DEFAULT = 0, PRESET_DESERT, PRESET_VOLCANIC, PRESET_ALPS, PRESET_ALIEN };

struct TerrainConfig
{
    int width  = 128;
    int height = 128;

    unsigned int seed = 1337;

    double scale       = 0.05;
    int    octaves     = 6;
    double persistence = 0.5;
    double lacunarity  = 2.0;

    double offsetX = 0.0;
    double offsetY = 0.0;

    bool   useIslandFalloff = true;
    double landBias         = 0.0; // Slider offset: raises/lowers height to shift water/land ratio

    ColorPreset preset = PRESET_DEFAULT;
};