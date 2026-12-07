#include "procedural/PrimitiveGenerator.hpp"

#include <cmath>

#include <glm/geometric.hpp>

namespace Primitives {

// Gera cilindros, tiras curvas e elipsoides como malhas indexadas.

void appendCylinder(MeshData& mesh,
                    const glm::vec3& start,
                    const glm::vec3& end,
                    float radius,
                    int segments,
                    const glm::vec3& color,
                    int material) {
    const glm::vec3 axis = end - start;
    const float length = glm::length(axis);
    if (length < 1e-5f || segments < 3) {
        return;
    }

    const glm::vec3 dir = axis / length;
    const glm::vec3 helper = std::abs(dir.y) < 0.9f
                                 ? glm::vec3(0.0f, 1.0f, 0.0f)
                                 : glm::vec3(1.0f, 0.0f, 0.0f);
    const glm::vec3 u = glm::normalize(glm::cross(dir, helper));
    const glm::vec3 v = glm::cross(dir, u);

    const float materialId = static_cast<float>(material);
    const unsigned int base = static_cast<unsigned int>(mesh.vertices.size());
    constexpr float kTwoPi = 6.28318530718f;

    for (int i = 0; i <= segments; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(segments);
        const float angle = t * kTwoPi;
        const glm::vec3 normal = std::cos(angle) * u + std::sin(angle) * v;
        const float uvU = t * 4.0f;

        mesh.vertices.push_back({start + normal * radius, normal, color,
                                 glm::vec2(uvU, 0.0f), materialId});
        mesh.vertices.push_back({end + normal * radius, normal, color,
                                 glm::vec2(uvU, length * 0.5f), materialId});
    }

    for (int i = 0; i < segments; ++i) {
        const unsigned int a = base + static_cast<unsigned int>(i * 2);
        const unsigned int b = a + 1;
        const unsigned int c = a + 2;
        const unsigned int d = a + 3;
        mesh.indices.insert(mesh.indices.end(), {a, c, b, b, c, d});
    }
}

void appendCurvedStrap(MeshData& mesh,
                       const std::vector<glm::vec3>& points,
                       float width,
                       float thickness,
                       const glm::vec3& color,
                       int material) {
    if (points.size() < 2 || width <= 0.0f || thickness <= 0.0f) {
        return;
    }

    const float materialId = static_cast<float>(material);
    const float halfWidth = width * 0.5f;
    const float halfThickness = thickness * 0.5f;

    const unsigned int base = static_cast<unsigned int>(mesh.vertices.size());

    // Quatro vértices por ponto formam uma seção de fita retangular.
    // A largura acompanha o plano da curva e a espessura fica fora do plano.
    for (std::size_t i = 0; i < points.size(); ++i) {
        glm::vec3 tangent;
        if (i == 0) {
            tangent = points[1] - points[0];
        } else if (i + 1 == points.size()) {
            tangent = points[i] - points[i - 1];
        } else {
            tangent = points[i + 1] - points[i - 1];
        }

        const float tangentLength = glm::length(tangent);
        if (tangentLength < 1e-5f) {
            continue;
        }
        tangent /= tangentLength;

        const glm::vec3 helper = std::abs(tangent.x) < 0.9f
                                     ? glm::vec3(1.0f, 0.0f, 0.0f)
                                     : glm::vec3(0.0f, 1.0f, 0.0f);

        glm::vec3 widthDir = glm::cross(tangent, helper);
        if (glm::length(widthDir) < 1e-5f) {
            widthDir = glm::vec3(0.0f, 0.0f, 1.0f);
        } else {
            widthDir = glm::normalize(widthDir);
        }

        glm::vec3 normal = glm::normalize(glm::cross(widthDir, tangent));
        if (glm::dot(normal, helper) < 0.0f) {
            normal = -normal;
        }

        const glm::vec3 p = points[i];
        const glm::vec3 c1 = p + widthDir * halfWidth + normal * halfThickness;
        const glm::vec3 c2 = p - widthDir * halfWidth + normal * halfThickness;
        const glm::vec3 c3 = p - widthDir * halfWidth - normal * halfThickness;
        const glm::vec3 c4 = p + widthDir * halfWidth - normal * halfThickness;

        const float uvV = static_cast<float>(i) / static_cast<float>(points.size() - 1);
        mesh.vertices.push_back({c1, normal, color, glm::vec2(0.0f, uvV), materialId});
        mesh.vertices.push_back({c2, normal, color, glm::vec2(width, uvV), materialId});
        mesh.vertices.push_back({c3, -normal, color, glm::vec2(width, uvV), materialId});
        mesh.vertices.push_back({c4, -normal, color, glm::vec2(0.0f, uvV), materialId});
    }

    for (std::size_t i = 0; i + 1 < points.size(); ++i) {
        const unsigned int a = base + static_cast<unsigned int>(i * 4);
        const unsigned int b = a + 1;
        const unsigned int c = a + 2;
        const unsigned int d = a + 3;
        const unsigned int e = a + 4;
        const unsigned int f = a + 5;
        const unsigned int g = a + 6;
        const unsigned int h = a + 7;

        // Faces front/back da fita.
        mesh.indices.insert(mesh.indices.end(), {a, b, f, a, f, e});
        mesh.indices.insert(mesh.indices.end(), {c, d, h, c, h, g});

        // Bordas lateral e espessura, dando volume à fita.
        mesh.indices.insert(mesh.indices.end(), {a, e, h, a, h, d});
        mesh.indices.insert(mesh.indices.end(), {b, c, g, b, g, f});
    }
}

void appendEllipsoid(MeshData& mesh,
                     const glm::vec3& center,
                     const glm::vec3& radii,
                     int segments,
                     int rings,
                     const glm::vec3& color,
                     int material) {
    if (segments < 3 || rings < 2 || radii.x <= 0.0f || radii.y <= 0.0f || radii.z <= 0.0f) {
        return;
    }

    const float materialId = static_cast<float>(material);
    const unsigned int base = static_cast<unsigned int>(mesh.vertices.size());
    constexpr float kPi = 3.14159265359f;
    constexpr float kTwoPi = 6.28318530718f;

    for (int ring = 0; ring <= rings; ++ring) {
        const float v = static_cast<float>(ring) / static_cast<float>(rings);
        const float phi = -kPi * 0.5f + v * kPi;
        const float cp = std::cos(phi);
        const float sp = std::sin(phi);

        for (int segment = 0; segment <= segments; ++segment) {
            const float u = static_cast<float>(segment) / static_cast<float>(segments);
            const float theta = u * kTwoPi;
            const glm::vec3 unitNormal(cp * std::cos(theta), sp, cp * std::sin(theta));
            const glm::vec3 position = center + glm::vec3(radii.x * unitNormal.x,
                                                           radii.y * unitNormal.y,
                                                           radii.z * unitNormal.z);
            const glm::vec3 normal = glm::normalize(glm::vec3(unitNormal.x / radii.x,
                                                               unitNormal.y / radii.y,
                                                               unitNormal.z / radii.z));

            mesh.vertices.push_back({position, normal, color,
                                     glm::vec2(u * 2.0f, v), materialId});
        }
    }

    const unsigned int row = static_cast<unsigned int>(segments + 1);
    for (int ring = 0; ring < rings; ++ring) {
        for (int segment = 0; segment < segments; ++segment) {
            const unsigned int a = base + static_cast<unsigned int>(ring) * row + static_cast<unsigned int>(segment);
            const unsigned int b = a + row;
            mesh.indices.insert(mesh.indices.end(), {a, b, a + 1,
                                                      b, b + 1, a + 1});
        }
    }
}

}