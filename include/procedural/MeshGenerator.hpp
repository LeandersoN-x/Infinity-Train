#pragma once

#include <vector>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 color;
    glm::vec2 uv;
    float material;
};

struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // material: id de Materials::Id (MaterialGenerator.hpp).
    void appendBox(const glm::vec3& center,
                   const glm::vec3& size,
                   const glm::vec3& color,
                   int material = 0);
};

// Estrutura CPU da malha e criação de caixas indexadas.