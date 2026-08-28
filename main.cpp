#include "Renderer.h"
#include "TerrainConfig.h"

int main(int argc, char** argv)
{
    TerrainConfig config;
    config.width  = 128;
    config.height = 128;

    runRenderer(argc, argv, config);

    return 0;
}