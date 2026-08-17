#include "perlin.h"
#include <iostream>
#include <iomanip>

int main()
{
    PerlinNoise pn(1337);

    for (int y = 0; y < 5; ++y)
    {
        for (int x = 0; x < 5; ++x)
        {
            double n = pn.noise(x * 0.3, y * 0.3);
            std::cout << std::fixed << std::setprecision(3) << n << "  ";
        }
        std::cout << "\n";
    }

    return 0;
}