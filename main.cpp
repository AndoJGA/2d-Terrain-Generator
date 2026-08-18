#include <algorithm>

#include "perlin.h"
#include <iostream>
#include <iomanip>

int main() {

    const int width = 40;
    const int height = 20;
    const double scale = 0.08;

    PerlinNoise pn(1337);

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            double n = (pn.fbm(x * scale, y * scale) + 1.0) * 0.5;
            double f = islandFalloff(x, y, width, height);

            double elevation = std::clamp(n-f, 0.0, 1.0);

            std::cout << elevationToChar(elevation);
        }
        std::cout << "\n";
    }

    return 0;
}