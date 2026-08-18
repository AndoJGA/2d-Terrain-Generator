#include "Renderer.h"
#include "TerrainConfig.h"

int main(int argc, char** argv)
{
    TerrainConfig config;
    config.width  = 128;
    config.height = 128;
    // config.seed intentionally left alone - uses the random default

    runRenderer(argc, argv, config);

    return 0;
}