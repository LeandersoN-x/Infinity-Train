#include "procedural/NoiseGenerator.hpp"

#include <cmath>

namespace {
unsigned int hashUint(unsigned int x) {
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

float lerpf(float a, float b, float t) {
    return a + (b - a) * t;
}
}

NoiseGenerator::NoiseGenerator(unsigned int seed)
    : seed_(hashUint(seed + 0x9E3779B9U)) {}

float NoiseGenerator::lattice(int x, int y, int periodX, int periodY) const {
    const unsigned int wx = static_cast<unsigned int>(((x % periodX) + periodX) % periodX);
    const unsigned int wy = static_cast<unsigned int>(((y % periodY) + periodY) % periodY);
    const unsigned int h = hashUint(seed_ ^ hashUint(wx * 0x9E3779B9U ^ (wy * 0x85EBCA6BU + 0x27D4EB2DU)));
    return static_cast<float>(h & 0xFFFFFFU) / 16777216.0f;
}

float NoiseGenerator::valueNoise(float x, float y, int periodX, int periodY) const {
    const float fx0 = std::floor(x);
    const float fy0 = std::floor(y);
    const int x0 = static_cast<int>(fx0);
    const int y0 = static_cast<int>(fy0);

    const float tx = x - fx0;
    const float ty = y - fy0;
    const float sx = tx * tx * (3.0f - 2.0f * tx);
    const float sy = ty * ty * (3.0f - 2.0f * ty);

    const float a = lattice(x0, y0, periodX, periodY);
    const float b = lattice(x0 + 1, y0, periodX, periodY);
    const float c = lattice(x0, y0 + 1, periodX, periodY);
    const float d = lattice(x0 + 1, y0 + 1, periodX, periodY);

    return lerpf(lerpf(a, b, sx), lerpf(c, d, sx), sy);
}

float NoiseGenerator::tiledFbm(float u, float v, int periodX, int periodY, int octaves) const {
    float sum = 0.0f;
    float amplitude = 0.5f;
    float total = 0.0f;

    for (int o = 0; o < octaves; ++o) {
        const int px = periodX << o;
        const int py = periodY << o;
        sum += amplitude * valueNoise(u * static_cast<float>(px), v * static_cast<float>(py), px, py);
        total += amplitude;
        amplitude *= 0.5f;
    }

    return total > 0.0f ? sum / total : 0.0f;
}

float NoiseGenerator::noise1D(float t) const {
    return valueNoise(t, 0.0f, 1 << 20, 1);
}

// Implementa hash, value noise e FBM repetível por período.