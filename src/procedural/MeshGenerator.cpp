#include "procedural/MeshGenerator.hpp"

#include <cmath>

namespace {

constexpr float UvScale = 1.0f;

glm::vec2 faceUv(const glm::vec3& normal, const glm::vec3& p) {
    if (std::abs(normal.x) > 0.5f) return glm::vec2(p.z, p.y);
    if (std::abs(normal.y) > 0.5f) return glm::vec2(p.x, p.z);
    return glm::vec2(p.x, p.y);
}
}

void MeshData::appendBox(const glm::vec3& center,
                         const glm::vec3& size,
                         const glm::vec3& color,
                         int material) {
    const glm::vec3 h = size * 0.5f;
    const unsigned int base = static_cast<unsigned int>(vertices.size());
    const float materialId = static_cast<float>(material);

    // Deslocamento por caixa para que peças iguais não repitam o mesmo padrão.
    const glm::vec2 seed(center.x * 0.37f + center.z * 0.11f, center.y * 0.41f);

    struct Face {
        glm::vec3 normal;
        glm::vec3 corners[4];
    };

    const Face faces[] = {
        {{ 0, 0, 1}, {{-h.x,-h.y,h.z}, {h.x,-h.y,h.z}, {h.x,h.y,h.z}, {-h.x,h.y,h.z}}},
        {{ 0, 0,-1}, {{h.x,-h.y,-h.z}, {-h.x,-h.y,-h.z}, {-h.x,h.y,-h.z}, {h.x,h.y,-h.z}}},
        {{ 1, 0, 0}, {{h.x,-h.y,h.z}, {h.x,-h.y,-h.z}, {h.x,h.y,-h.z}, {h.x,h.y,h.z}}},
        {{-1, 0, 0}, {{-h.x,-h.y,-h.z}, {-h.x,-h.y,h.z}, {-h.x,h.y,h.z}, {-h.x,h.y,-h.z}}},
        {{ 0, 1, 0}, {{-h.x,h.y,h.z}, {h.x,h.y,h.z}, {h.x,h.y,-h.z}, {-h.x,h.y,-h.z}}},
        {{ 0,-1, 0}, {{-h.x,-h.y,-h.z}, {h.x,-h.y,-h.z}, {h.x,-h.y,h.z}, {-h.x,-h.y,h.z}}}
    };

    for (const Face& face : faces) {
        for (const glm::vec3& corner : face.corners) {
            const glm::vec2 uv = faceUv(face.normal, corner) * UvScale + seed;
            vertices.push_back({center + corner, face.normal, color, uv, materialId});
        }

        const unsigned int faceBase =
            base + static_cast<unsigned int>(&face - faces) * 4U;

        indices.insert(indices.end(), {
            faceBase, faceBase + 1, faceBase + 2,
            faceBase, faceBase + 2, faceBase + 3
        });
    }
}