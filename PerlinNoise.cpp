#include "PerlinNoise.h"
#include <cmath>
#include <numeric>
#include <algorithm>
#include <random>
#include <fstream>
#include  <iostream>

#include <sys/stat.h>
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#define MKDIR(dir) mkdir(dir, 0755)
#endif

PerlinNoise::PerlinNoise(unsigned int seed)
{
    p.resize(256);
    std::iota(p.begin(), p.end(), 0);

    std::mt19937 engine(seed == 0 ? std::random_device{}() : seed);
    std::shuffle(p.begin(), p.end(), engine);

    p.insert(p.end(), p.begin(), p.end());
}

double PerlinNoise::noise(double x, double y) const
{
    int const X = static_cast<int>(std::floor(x)) & 255;
    int const Y = static_cast<int>(std::floor(y)) & 255;

    double const xf = x - std::floor(x);
    double const yf = y - std::floor(y);

    double u = fade(xf);
    double v = fade(yf);

    int aa = p[p[X] + Y];
    int ab = p[p[X] + Y + 1];
    int ba = p[p[X + 1] + Y];
    int bb = p[p[X + 1] + Y + 1];

    double x1 = lerp(grad(aa, xf, yf),
                      grad(ba, xf - 1, yf), u);
    double x2 = lerp(grad(ab, xf, yf - 1),
                      grad(bb, xf - 1, yf - 1), u);

    return lerp(x1, x2, v);
}

double PerlinNoise::noise01(double x, double y) const
{
    return (noise(x, y) + 1.0) * 0.5;
}

double PerlinNoise::fbm(double x, double y, int octaves,
                         double persistence, double lacunarity) const
{
    double total = 0.0;
    double frequency = 1.0;
    double amplitude = 1.0;
    double maxValue = 0.0;

    for (int i = 0; i < octaves; ++i)
    {
        total += noise(x * frequency, y * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= lacunarity;
    }

    return total / maxValue;
}

double PerlinNoise::sample2D(double gridX, double gridY, double scale,
                              double offsetX, double offsetY,
                              int octaves, double persistence,
                              double lacunarity) const
{
    double sx = (gridX + offsetX) * scale;
    double sy = (gridY + offsetY) * scale;

    double raw = fbm(sx, sy, octaves, persistence, lacunarity); // -1 .. 1
    return (raw + 1.0) * 0.5;                                   // 0 .. 1
}

double PerlinNoise::fade(double t)
{
    return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

double PerlinNoise::lerp(double a, double b, double t)
{
    return a + t * (b - a);
}

double PerlinNoise::grad(int hash, double x, double y)
{
    switch (hash & 7)
    {
        case 0:  return  x + y;
        case 1:  return  x - y;
        case 2:  return -x + y;
        case 3:  return -x - y;
        case 4:  return  x;
        case 5:  return -x;
        case 6:  return  y;
        case 7:  return -y;
        default: return 0;
    }
}

double islandFalloff(int x, int y, int width, int height)
{
    double nx = (x / (double)(width - 1)) * 2.0 - 1.0;
    double ny = (y / (double)(height - 1)) * 2.0 - 1.0;

    double dist = std::sqrt(nx * nx + ny * ny) / std::sqrt(2.0);

    return dist * dist * dist;
}

char elevationToChar(double e)
{
    if (e < 0.30) return ' ';
    if (e < 0.40) return '.';
    if (e < 0.45) return '"';
    if (e < 0.60) return '*';
    if (e < 0.75) return '^';
    return '#';
}

void PerlinNoise::saveToPPM(const std::string& filename, int width, int height, double scale) const
{
    size_t lastSlash = filename.find_last_of("/\\");
    if (lastSlash != std::string::npos)
    {
        std::string dir = filename.substr(0, lastSlash);
        MKDIR(dir.c_str());
    }
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open())
    {
        std::cerr << "Failed to open file: " << filename << "\n";
        return;
    } else {
        std::cout << "Saving to PPM file: " << filename << "\n";
    }

    file << "P6\n" << width << " " << height << "\n255\n";

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            double n = sample2D(x, y, scale);
            unsigned char gray = static_cast<unsigned char>(n * 255.0);
            file.put(gray); file.put(gray); file.put(gray);
        }
    }
    file.close();
}

bool loadFromPPM(const std::string& filename, std::vector<double>& outData, int& outW, int& outH)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;

    std::string header;
    file >> header;
    if (header != "P6") return false;

    file >> outW >> outH;
    int maxVal;
    file >> maxVal;
    file.ignore(256, '\n');

    outData.resize(outW * outH);
    for (int i = 0; i < outW * outH; ++i)
    {
        unsigned char r = file.get();
        file.get(); // g
        file.get(); // b
        outData[i] = r / 255.0; // Normalize grayscale back to double 0.0 - 1.0
    }
    return true;
}