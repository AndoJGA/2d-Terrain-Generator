#include <algorithm>

#include "perlin.h"
#include <iostream>
#include <iomanip>
#include <filesystem>

int main() {

    const int width = 40;
    const int height = 20;
    const double scale = 0.08;

    PerlinNoise pn(1337);

    std::cout << "Working directory: " << std::filesystem::current_path() << "\n";

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            double n = pn.sample2D(x, y, scale);
            double f = islandFalloff(x, y, width, height);

            double elevation = std::clamp(n-f, 0.0, 1.0);

            std::cout << elevationToChar(elevation);
        }
        std::cout << "\n";
    }

    pn.saveToPPM("terrain.ppm", width, height, scale);
    pn.saveToPPM("test_large_scale.ppm", 200, 200, 0.5);

    return 0;
}