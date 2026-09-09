#pragma once

#include <vector>
#include <string>

class PerlinNoise {
    public:
        explicit PerlinNoise(unsigned int seed = 0);

        double noise(double x, double y) const;
        double noise01(double x, double y) const;
        double fbm(double x, double y, int octaves = 6,
                   double persistence = 0.5, double lacunarity = 2.0) const;

        double sample2D(double gridX, double gridY, double scale,
            double offsetX = 0.0, double offsetY=0.0, int octaves=6,
            double persistence = 0.5, double lacunarity = 2.0) const;

        void saveToPPM(const std::string& filepath, int width, int height, double scale) const;

    private:
        std::vector<int> p;

        static double fade(double t);
        static double lerp(double a, double b, double t);
        static double grad(int hash, double x, double y);
};

double islandFalloff(int x, int y, int width, int height);

char elevationToChar(double e);

bool loadFromPPM(const std::string& filename, std::vector<double>& outData, int& outW, int& outH);