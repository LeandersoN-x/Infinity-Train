#pragma once

#include <array>

#include <glm/vec4.hpp>

namespace Materials {

enum Id : int {
    WallPaint = 0,
    Metal,
    Rust,
    Fabric,
    Floor,
    Grime,
    Concrete,
    Ceiling,
    Glass,
    Emissive,
    ChromeRail,
    Rubber,
    Count
};

constexpr int TileCount = Count;

// Retângulo (x, y, largura, altura) do tile no atlas em coordenadas UV.
glm::vec4 tileRect(int id);

// x = especularidade, y = brilho, z = ganho de albedo, w reservado.
glm::vec4 params(int id);

std::array<glm::vec4, TileCount> tileRects();
std::array<glm::vec4, TileCount> allParams();

}