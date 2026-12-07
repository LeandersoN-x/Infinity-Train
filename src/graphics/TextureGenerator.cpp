#include "graphics/TextureGenerator.hpp"

#include <algorithm>
#include <cmath>

#include <glm/glm.hpp>

#include "procedural/MaterialGenerator.hpp"
#include "procedural/NoiseGenerator.hpp"

namespace TextureGenerator {
namespace {
constexpr int TileSize = 256;
constexpr int Columns = 4;

float clamp01(float v) {
    return std::clamp(v, 0.0f, 1.0f);
}

float smoothRange(float a, float b, float x) {
    const float t = clamp01((x - a) / (b - a));
    return t * t * (3.0f - 2.0f * t);
}

float fract1(float x) {
    return x - std::floor(x);
}

unsigned char toByte(float v) {
    return static_cast<unsigned char>(clamp01(v) * 255.0f + 0.5f);
}

glm::vec3 shade(int material, float u, float v, const NoiseGenerator& n) {
    switch (material) {
    case Materials::WallPaint: {
        float panelU = fract1(u * 2.0f);
        float panelV = fract1(v * 4.0f);
        float seam = (panelU < 0.025f || panelV < 0.025f) ? 0.32f : 1.0f;
        float mottle = n.tiledFbm(u, v, 5, 5, 5);
        float drip = n.tiledFbm(u * 8.0f, v * 0.35f, 20, 3, 4);
        float stain = smoothRange(0.42f, 0.82f, drip);
        float peeling = smoothRange(0.68f, 0.92f, n.tiledFbm(u * 3.0f, v * 1.5f, 3, 8, 5));
        glm::vec3 base(0.18f, 0.20f, 0.17f);
        glm::vec3 c = base * (0.72f + 0.48f * mottle) * seam;
        c = glm::mix(c, glm::vec3(0.055f, 0.045f, 0.035f), stain * 0.78f);
        return glm::mix(c, glm::vec3(0.09f, 0.075f, 0.055f), peeling * 0.38f);
    }
    case Materials::Metal: {
        float scratch = smoothRange(0.8f, 0.95f, n.tiledFbm(u * 2.0f, v * 64.0f, 4, 128, 2));
        float grime = n.tiledFbm(u, v, 4, 4, 3);
        glm::vec3 base(0.18f, 0.19f, 0.20f);
        glm::vec3 c = base * (0.7f + 0.5f * grime);
        return c + glm::vec3(0.15f) * scratch;
    }
    case Materials::Fabric: {
        // Microestrutura irregular do couro, com grão muito mais fino que o padrão anterior.
        float grain = n.tiledFbm(u * 24.0f, v * 24.0f, 40, 40, 4);
        float pore = n.tiledFbm(u * 80.0f, v * 80.0f, 80, 80, 3);

        // Vincos curtos nas bordas e compressão natural dos assentos.
        float wrinkleField = n.tiledFbm(u * 7.0f, v * 2.5f, 10, 4, 6);
        float ridge = 1.0f - std::abs(2.0f * wrinkleField - 1.0f);
        float crease = smoothRange(0.67f, 0.93f, ridge);

        // Costuras repetidas no eixo do banco, muito sutis na textura.
        float stitchA = smoothRange(0.965f, 1.0f, fract1(v * 5.0f));

        glm::vec3 base(0.19f, 0.105f, 0.075f);
        glm::vec3 c = base * (0.82f + 0.32f * grain + 0.10f * pore);
        c *= 1.0f - 0.62f * crease;
        c += glm::vec3(0.055f, 0.032f, 0.022f) * smoothRange(0.78f, 1.0f, ridge);
        c *= 1.0f - stitchA * 0.18f;

        float dirt = smoothRange(0.58f, 0.88f, n.tiledFbm(u * 2.0f, v * 2.0f, 3, 3, 4));
        c = glm::mix(c, glm::vec3(0.045f, 0.026f, 0.018f), dirt * 0.58f);

        // Pontos de desgaste quase pretos nas extremidades do encosto.
        float wear = smoothRange(0.72f, 0.96f,
                                 n.tiledFbm(u * 4.0f + v, v * 4.0f, 4, 4, 3));
        return glm::mix(c, glm::vec3(0.065f, 0.038f, 0.026f), wear * 0.28f);
    }
    case Materials::Floor: {
        float fx = fract1(u * 8.0f);
        float fy = fract1(v * 8.0f);
        float grout = (fx < 0.025f || fy < 0.035f) ? 0.28f : 1.0f;
        float crackLine = smoothRange(0.965f, 1.0f,
                                      1.0f - std::abs(fract1(u * 3.0f + v * 0.7f) - 0.5f) * 2.0f);
        float brushed = n.tiledFbm(u * 4.0f, v * 20.0f, 16, 64, 3);
        float grime = n.tiledFbm(u * 2.0f, v * 2.0f, 8, 8, 4);
        glm::vec3 base(0.105f, 0.105f, 0.095f);
        glm::vec3 c = base * (0.72f + 0.48f * brushed) * grout;
        c *= 1.0f - crackLine * 0.55f;
        float oil = smoothRange(0.58f, 0.86f, grime);
        c = glm::mix(c, glm::vec3(0.018f, 0.020f, 0.017f), oil * 0.82f);
        float edgeWear = smoothRange(0.05f, 0.25f, std::min({u, v, 1.0f - u, 1.0f - v}));
        return glm::mix(glm::vec3(0.035f, 0.035f, 0.030f), c, edgeWear);
    }
    case Materials::Rust: {
        float mask = smoothRange(0.4f, 0.7f, n.tiledFbm(u, v, 4, 4, 5));
        float detail = n.tiledFbm(u, v, 16, 16, 2);
        glm::vec3 metal(0.12f, 0.12f, 0.11f);
        glm::vec3 rust = glm::vec3(0.25f, 0.12f, 0.05f) * (0.8f + 0.4f * detail);
        return glm::mix(metal, rust, mask);
    }
    case Materials::Ceiling: {
        float panel = fract1(u * 2.0f);
        float seam = (panel < 0.05f) ? 0.4f : 1.0f;
        float water = smoothRange(0.5f, 0.9f, n.tiledFbm(u, v, 2, 2, 4));
        glm::vec3 c = glm::vec3(0.15f, 0.14f, 0.12f) * (0.8f + 0.2f * n.tiledFbm(u, v, 8, 8, 2));
        return glm::mix(c * seam, glm::vec3(0.05f, 0.04f, 0.03f), water * 0.8f);
    }
    case Materials::Glass: {
        float dirt = n.tiledFbm(u * 3.0f, v * 3.0f, 5, 5, 4);
        float streak = smoothRange(0.72f, 0.96f,
                                   n.tiledFbm(u * 18.0f, v * 1.0f, 3, 2, 3));
        return glm::mix(glm::vec3(0.09f, 0.12f, 0.12f),
                        glm::vec3(0.025f, 0.035f, 0.035f),
                        dirt * 0.55f + streak * 0.25f);
    }
    case Materials::ChromeRail: {
        return glm::vec3(0.45f, 0.46f, 0.48f) * (0.9f + 0.1f * n.tiledFbm(u, v, 4, 4, 2));
    }
    case Materials::Rubber: {
        return glm::vec3(0.05f) * (0.8f + 0.4f * n.tiledFbm(u, v, 16, 16, 1));
    }
    default:
        return glm::vec3(1.0f);
    }
}
} // namespace

// Produz texturas procedurais organizadas em um atlas RGBA compartilhado.
TextureImage createMaterialAtlas(unsigned int seed) {
    constexpr int Rows = (Materials::TileCount + Columns - 1) / Columns;

    TextureImage image;
    image.width = Columns * TileSize;
    image.height = Rows * TileSize;
    image.pixels.assign(static_cast<std::size_t>(image.width) * image.height * 4, 255);

    for (int id = 0; id < Materials::TileCount; ++id) {
        const NoiseGenerator noise(seed + static_cast<unsigned int>(id) * 977u);
        const int originX = (id % Columns) * TileSize;
        const int originY = (id / Columns) * TileSize;

        for (int py = 0; py < TileSize; ++py) {
            for (int px = 0; px < TileSize; ++px) {
                const float u = (static_cast<float>(px) + 0.5f) / TileSize;
                const float v = (static_cast<float>(py) + 0.5f) / TileSize;
                const glm::vec3 c = shade(id, u, v, noise);

                const std::size_t index =
                    (static_cast<std::size_t>(originY + py) * image.width +
                     static_cast<std::size_t>(originX + px)) * 4;
                image.pixels[index + 0] = toByte(c.r);
                image.pixels[index + 1] = toByte(c.g);
                image.pixels[index + 2] = toByte(c.b);
            }
        }
    }

    return image;
}

} // namespace TextureGenerator