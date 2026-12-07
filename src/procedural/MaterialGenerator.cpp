#include "procedural/MaterialGenerator.hpp"

#include <cstddef>

namespace Materials {
namespace {
// Define regiões UV e parâmetros de luz usados por cada material.
const std::array<glm::vec4, TileCount> kParams = {{
    glm::vec4(0.10f,  8.0f, 1.00f, 0.0f), // WallPaint
    glm::vec4(0.55f, 28.0f, 1.00f, 0.0f), // Metal
    glm::vec4(0.12f,  6.0f, 1.00f, 0.0f), // Rust
    glm::vec4(0.60f, 32.0f, 0.95f, 0.0f), // Fabric 
    glm::vec4(0.18f, 16.0f, 0.95f, 0.0f), // Floor
    glm::vec4(0.05f,  4.0f, 0.80f, 0.0f), // Grime
    glm::vec4(0.06f,  6.0f, 1.00f, 0.0f), // Concrete
    glm::vec4(0.08f,  6.0f, 1.00f, 0.0f), // Ceiling
    glm::vec4(0.90f, 48.0f, 1.00f, 0.0f), // Glass
    glm::vec4(0.00f,  1.0f, 1.00f, 0.0f), // Emissive
    glm::vec4(0.90f, 64.0f, 1.00f, 0.0f), // ChromeRail
    glm::vec4(0.15f, 10.0f, 1.00f, 0.0f)  // Rubber
}};
}

glm::vec4 tileRect(int id) {
    const int column = id % 4;
    const int row = id / 4;
    return glm::vec4(column * 0.25f, row / 3.0f, 0.25f, 1.0f / 3.0f);
}

glm::vec4 params(int id) {
    return kParams[static_cast<std::size_t>(id)];
}

std::array<glm::vec4, TileCount> tileRects() {
    std::array<glm::vec4, TileCount> rects{};
    for (int i = 0; i < TileCount; ++i) {
        rects[static_cast<std::size_t>(i)] = tileRect(i);
    }
    return rects;
}

std::array<glm::vec4, TileCount> allParams() {
    return kParams;
}

}